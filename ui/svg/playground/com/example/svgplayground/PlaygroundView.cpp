// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/PlaygroundView.hpp"

#include "com/example/svgplayground/DocumentPanel.hpp"
#include "com/example/svgplayground/GalleryTile.hpp"
#include "com/example/svgplayground/PaintClock.hpp"
#include "com/example/svgplayground/Picture.hpp"
#include "com/example/svgplayground/RenderPane.hpp"
#include "com/example/svgplayground/RenderingControls.hpp"
#include "com/example/svgplayground/SampleLibrary.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/image/ColorSpace.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/IndexOutOfBoundsException.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::svgplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::svg;

namespace {
/// The zoom the view opens at: three times the document's own size.
const sdouble FIRST_ZOOM = 3.0_sd;
} // namespace

struct PlaygroundView::Data {
   /// The built-in samples, then the one opened from a file, if any.
   DynamicArray<Sample>           dSamples;
   /// Each sample's document, read once: a tab change parses nothing.
   DynamicArray<SvgDocument>      dDocuments;
   /// Where the opened document sits among the samples; -1 before one is.
   sint                           dOpened   = -1_si;
   sint                           dCurrent  = 0_si;
   sbool                          dGallery  = false;
   Sizing                         dSizing   = Sizing::FIT;
   sdouble                        dZoom     = FIRST_ZOOM;
   sdouble                        dMultiple = 1.0_sd;

   SafePointer<Column>            dColumn;
   SafePointer<TabView>           dTabs;
   /// Holds the comparison, or the gallery in its place.
   SafePointer<Stack>             dMain;
   SafePointer<Row>               dComparison;
   SafePointer<ScrollView>        dGalleryView;
   SafePointer<SvgView>           dVectors;
   SafePointer<ImageView>         dBitmap;
   SafePointer<RenderPane>        dVectorPane;
   SafePointer<RenderPane>        dBitmapPane;
   SafePointer<RenderingControls> dControls;
   SafePointer<DocumentPanel>     dPanel;
   /// Each pane's picture, timed as it paints.
   SafePointer<PaintClock>        dVectorClock;
   SafePointer<PaintClock>        dBitmapClock;
   /// What opening or saving last came to: a file read, a file written, a refusal.
   SafePointer<Label>             dNotice;
   /// The window the dialogs open over: held until it asks to close, then let go,
   /// so that the window and the view it holds do not keep each other alive.
   Window                         dOwner{ null };
};

namespace {
SvgView::ScaleMode vectorMode(Sizing sizing) {
   switch (sizing) {
   case Sizing::FILL:
      return(SvgView::ScaleMode::FILL);

   case Sizing::STRETCH:
   case Sizing::ZOOM:   // the stage has the document's own proportions
      return(SvgView::ScaleMode::STRETCH);

   default:
      return(SvgView::ScaleMode::FIT);
   }
}

ImageView::ScaleMode bitmapMode(Sizing sizing) {
   switch (sizing) {
   case Sizing::FILL:
      return(ImageView::ScaleMode::FILL);

   case Sizing::STRETCH:
   case Sizing::ZOOM:
      return(ImageView::ScaleMode::STRETCH);

   default:
      return(ImageView::ScaleMode::FIT);
   }
}

/// The bitmap's pixel size at @p multiple times the document's own size.
String pixels(Size content, sdouble multiple) {
   // Rounded up, as the rasterizer rounds a fractional size to whole pixels.
   // Formatted as the floating-point values they are: a document refused for
   // its size may be far past any integer, and narrowing it would be undefined.
   return(String::format("{:.0f} \u00d7 {:.0f} px"_s, Math::ceil(content.width() * multiple),
                         Math::ceil(content.height() * multiple)));
}

String bitmapCaption(Size content, sdouble multiple) {
   return(String::format("Rasterized bitmap — SvgRenderer::rasterize, {}"_s, pixels(content, multiple)));
}

/// Keeps @p follower scrolled where @p leader is, without echoing back.
void follow(SafePointer<ScrollView> leader, SafePointer<ScrollView> follower, SafePointer<sbool> echoing) {
   const WeakPointer<ScrollView> weak(follower);

   leader->setScrollListener(Function<void(sdouble, sdouble)>([weak, echoing](sdouble x, sdouble y) mutable {
            SafePointer<ScrollView> other = weak.lock();

            if (!other || echoing.get()) {
               return;
            }
            echoing.get() = true;
            other->scrollTo(x, y);
            echoing.get() = false;
         }));
}

/// A tab that only names: the view below it is shared by every sample.
Tab nameTab(const String& id, const String& title) {
   return(Tab(id, title, SafePointer<Component>(SafePointer<Column>::create())));
}
} // namespace

PlaygroundView::PlaygroundView() : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);

   const Array<Sample> samples = SampleLibrary::all();

   for (sint i = 0_si; i < samples.length(); ++i) {
      mData->dSamples.add(samples[i]);
      mData->dDocuments.add(SvgDocument::parse(samples[i].source()));
   }

   const Sample      first    = mData->dSamples[0_si];
   const SvgDocument document = mData->dDocuments[0_si];
   const Size        content  = document.size();

   // The vector view draws the document afresh on every paint, at any size;
   // the bitmap is drawn once, at a resolution the controls choose.
   mData->dVectors     = SafePointer<SvgView>::create(document);
   mData->dBitmap      = SafePointer<ImageView>::create(SvgRenderer::rasterize(document, content));
   mData->dVectorClock = SafePointer<PaintClock>::create(SafePointer<Component>(mData->dVectors));
   mData->dBitmapClock = SafePointer<PaintClock>::create(SafePointer<Component>(mData->dBitmap));
   mData->dVectorPane  = SafePointer<RenderPane>::create(
      "Vector rendering — SvgView, drawn afresh on every paint"_s, SafePointer<Component>(mData->dVectorClock),
      content, Function<void(Sizing)>([weak](Sizing sizing) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dVectors->setScaleMode(vectorMode(sizing));
         }
      }));
   mData->dBitmapPane = SafePointer<RenderPane>::create(
      bitmapCaption(content, 1.0_sd), SafePointer<Component>(mData->dBitmapClock), content,
      Function<void(Sizing)>([weak](Sizing sizing) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dBitmap->setScaleMode(bitmapMode(sizing));
         }
      }));
   mData->dVectorPane->setZoom(FIRST_ZOOM);
   mData->dBitmapPane->setZoom(FIRST_ZOOM);
   // Under zoom the two panes are one view of the document: they pan together.
   SafePointer<sbool> echoing = SafePointer<sbool>::create(false);

   follow(mData->dVectorPane->scrollView(), mData->dBitmapPane->scrollView(), echoing);
   follow(mData->dBitmapPane->scrollView(), mData->dVectorPane->scrollView(), echoing);

   mData->dComparison = SafePointer<Row>::create(28.0_sd);
   mData->dComparison->addChild(SafePointer<Component>(mData->dVectorPane));
   mData->dComparison->addChild(SafePointer<Component>(mData->dBitmapPane));

   // The gallery: every sample as a tile, a click opening it.
   SafePointer<WrapLayout> tiles = SafePointer<WrapLayout>::create(16.0_sd, 16.0_sd);

   for (sint i = 0_si; i < mData->dSamples.size(); ++i) {
      tiles->addChild(SafePointer<Component>(SafePointer<GalleryTile>::create(
                                                mData->dSamples[i], mData->dDocuments[i],
                                                Function<void()>([weak, i]() {
            if (SafePointer<Data> data = weak.lock()) {
               data->dTabs->selectTab(i);
               showOrSay(data, i);
            }
         }))));
   }
   mData->dGalleryView = SafePointer<ScrollView>::create(SafePointer<Component>(tiles));
   // Down only: the tiles wrap to the pane's width rather than running off it.
   mData->dGalleryView->setHorizontalPolicy(ScrollBarPolicy::NEVER);

   mData->dMain = SafePointer<Stack>::create();
   mData->dMain->addChild(SafePointer<Component>(mData->dComparison));
   mData->dMain->setLayoutParameters(mData->dMain->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

   // A tab per sample, and the gallery last.
   DynamicArray<Tab> tabs(mData->dSamples.size() + 1_si);

   for (sint i = 0_si; i < mData->dSamples.size(); ++i) {
      tabs.add(nameTab(String::format("sample{}"_s, i), mData->dSamples[i].name()));
   }
   tabs.add(nameTab("gallery"_s, "Gallery"_s));
   mData->dTabs = SafePointer<TabView>::create(tabs.releaseAsArray());
   // Each tab as wide as its name: nine of them fit a narrow window.
   mData->dTabs->setTabFitted(true);
   (void)mData->dTabs->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                           [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data) {
            return;
         }
         const sint chosen = data->dTabs->selectedIndex();

         if (chosen >= data->dSamples.size()) {
            gallery(data);
         } else if (chosen >= 0_si) {
            showOrSay(data, chosen);
         }
      }));

   // The controls beside the panel that says what the document is.
   mData->dControls = SafePointer<RenderingControls>::create(content, FIRST_ZOOM);
   mData->dPanel    = SafePointer<DocumentPanel>::create(first, document);
   mData->dPanel->setMeasureAction(Function<void()>([weak]() {
         if (SafePointer<Data> data = weak.lock()) {
            measure(data);
         }
      }));
   mData->dControls->onSizing(Function<void(Sizing)>([weak](Sizing sizing) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dSizing = sizing;
            data->dVectorPane->setSizing(sizing);
            data->dBitmapPane->setSizing(sizing);
            describe(data);
         }
      }));
   mData->dControls->onZoom(Function<void(sdouble)>([weak](sdouble zoom) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dZoom = zoom;
            data->dVectorPane->setZoom(zoom);
            data->dBitmapPane->setZoom(zoom);
            describe(data);
         }
      }));
   mData->dControls->onResolution(Function<void(sdouble)>([weak](sdouble multiple) {
         SafePointer<Data> data = weak.lock();

         if (!data || multiple == data->dMultiple) {
            return;
         }
         const SvgDocument shown = data->dDocuments[data->dCurrent];
         const Size content      = shown.size();
         Image picture(null);

         // Rasterised again, with its alpha, before anything changes: a size
         // past the rasterizer's limits leaves the bitmap, and the choice, as
         // they were.
         try {
            picture = SvgRenderer::rasterize(shown, content, multiple);
         } catch (const IllegalArgumentException&) {
            data->dNotice->setText(String::format("{}\u00d7 is past the rasterizer's limits for this document ({})"_s,
                                                  static_cast<sint>(multiple), pixels(content, multiple)));
            data->dControls->selectResolution(data->dMultiple);
            return;
         }
         data->dMultiple = multiple;
         data->dBitmap->setImage(picture);
         data->dBitmapPane->setCaption(bitmapCaption(content, multiple));
         describe(data);
      }));
   mData->dControls->onShowBounds(Function<void(sbool)>([weak](sbool showing) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dVectorPane->setShowBounds(showing);
            data->dBitmapPane->setShowBounds(showing);
         }
      }));
   SafePointer<Row> lower = SafePointer<Row>::create(28.0_sd);

   lower->addChild(SafePointer<Component>(mData->dControls));
   lower->addChild(SafePointer<Component>(mData->dPanel));

   // The header: the name, and what the playground covers.
   SafePointer<Label> title = SafePointer<Label>::create("Srishti SVG Playground"_s);

   title->setHeading(true);
   // The name keeps its width; the notice beside it takes what is left, and clips.
   title->setLayoutParameters(title->layoutParameters().withShrink(0.0_sd));
   SafePointer<Row> header = SafePointer<Row>::create(10.0_sd);

   SafePointer<Button> openButton   = SafePointer<Button>::create("Open SVG\u2026"_s);
   SafePointer<Button> exportButton = SafePointer<Button>::create("Export PNG\u2026"_s);

   (void)openButton->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            openFile(data);
         }
      }));
   (void)exportButton->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                           [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            exportFile(data);
         }
      }));
   mData->dNotice = SafePointer<Label>::create(String::EMPTY);
   mData->dNotice->setSecondary(true);
   mData->dNotice->setLayoutParameters(mData->dNotice->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                                       .withAlignment(LayoutParameters::Alignment::END,
                                                      LayoutParameters::Alignment::CENTER));
   header->addChild(SafePointer<Component>(title));
   header->addChild(SafePointer<Component>(mData->dNotice));
   header->addChild(SafePointer<Component>(openButton));
   header->addChild(SafePointer<Component>(exportButton));
   header->addChild(SafePointer<Component>(SafePointer<Chip>::create("Static SVG"_s)));

   mData->dColumn = SafePointer<Column>::create(12.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(header));
   mData->dColumn->addChild(SafePointer<Component>(mData->dTabs));
   mData->dColumn->addChild(SafePointer<Component>(mData->dMain));
   mData->dColumn->addChild(SafePointer<Component>(lower));
   describe(mData);
}

PlaygroundView::PlaygroundView(snull) : Container(null), mData(null) {
}

PlaygroundView::~PlaygroundView() = default;

void PlaygroundView::showSample(sint index) {
   mData->dTabs->selectTab(index);
   show(mData, index);
}

void PlaygroundView::setOwner(Window owner) {
   mData->dOwner = owner;
}

void PlaygroundView::open(File file) {
   load(mData, file);
}

void PlaygroundView::showGallery() {
   mData->dTabs->selectTab(mData->dSamples.size());
   gallery(mData);
}

sbool PlaygroundView::isNull() const {
   return(!mData || Container::isNull());
}

Size PlaygroundView::onMeasure(Constraints constraints) {
   attach();
   return(mData->dColumn->measure(constraints));
}

void PlaygroundView::onArrange(Rectangle localBounds) {
   attach();
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void PlaygroundView::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}

void PlaygroundView::describe(SafePointer<Data> data) {
   const Size content = data->dDocuments[data->dCurrent].size();
   const sint factor  = static_cast<sint>(data->dMultiple);

   if (data->dSizing != Sizing::ZOOM) {
      data->dPanel->setBitmapNote(String::format("Bitmap {} ({}×), scaled to the pane"_s,
                                                 pixels(content, data->dMultiple), factor));
      return;
   }
   data->dPanel->setBitmapNote(String::format("Bitmap {} ({}×): 1 px drawn {:.2f} screen px"_s,
                                              pixels(content, data->dMultiple), factor,
                                              data->dZoom / data->dMultiple));
}

void PlaygroundView::show(SafePointer<Data> data, sint index) {
   if (index < 0_si || index >= data->dSamples.size()) {
      throw IndexOutOfBoundsException(String::format(
                                         "Index out of range: playground sample [index={}, samples={}]"_s, index,
                                         data->dSamples.size()));
   }
   if (data->dGallery) {
      // The panes back in place of the gallery.
      data->dMain->clearChildren();
      data->dMain->addChild(SafePointer<Component>(data->dComparison));
      data->dGallery = false;
   }
   if (index == data->dCurrent && !data->dVectors->document().isNull() &&
       data->dVectors->document().equals(data->dDocuments[index])) {
      return;
   }
   const SvgDocument document = data->dDocuments[index];
   const Size        content  = document.size();
   // Rasterised before anything changes, at the chosen multiple or the
   // largest below it the rasterizer will take.
   const Picture picture = Picture::of(document, data->dMultiple);

   if (picture.image().isNull()) {
      throw IllegalArgumentException(String::format(
                                        "Invalid document: too large to rasterize even at 1x [width={}, height={}]"_s,
                                        content.width(), content.height()));
   }
   if (picture.multiple() != data->dMultiple) {
      data->dNotice->setText(String::format("Shown at {}\u00d7: {}\u00d7 is past the rasterizer's limits for it"_s,
                                            static_cast<sint>(picture.multiple()),
                                            static_cast<sint>(data->dMultiple)));
      data->dMultiple = picture.multiple();
      data->dControls->selectResolution(picture.multiple());
   }
   data->dCurrent = index;
   data->dVectors->setDocument(document);
   data->dBitmap->setImage(picture.image());
   data->dVectorPane->setContentSize(content);
   data->dBitmapPane->setContentSize(content);
   data->dBitmapPane->setCaption(bitmapCaption(content, data->dMultiple));
   data->dControls->setContentSize(content);
   data->dPanel->setDocument(data->dSamples[index], document);
   describe(data);
}

void PlaygroundView::showOrSay(SafePointer<Data> data, sint index) {
   try {
      show(data, index);
   } catch (const IllegalArgumentException& failure) {
      // A document that cannot be shown leaves the one that is, and says why.
      data->dNotice->setText(failure.getMessage());
      if (data->dCurrent >= 0_si) {
         data->dTabs->selectTab(data->dCurrent);
      }
   }
}

void PlaygroundView::gallery(SafePointer<Data> data) {
   if (data->dGallery) {
      return;
   }
   data->dMain->clearChildren();
   data->dMain->addChild(SafePointer<Component>(data->dGalleryView));
   data->dGallery = true;
}
} // namespace com::example::svgplayground

namespace com::example::svgplayground {
namespace {
/// Waits off the UI thread for a dialog's answer, and hands an accepted file
/// back to it -- or, when the dialog could not be shown, why not.
void whenChosen(CompletableFuture<FileDialogResult> chosen, Function<void(File)> then,
                Function<void(String)> failed) {
   EventQueue          owner   = EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([chosen, then, failed, owner]() mutable {
            FileDialogResult result(null);

            try {
               result = chosen.get();
            } catch (const Throwable& failure) {
               // A dialog that could not be shown chose nothing, and says why.
               const String why = failure.getMessage();

               owner.invokeLater(Function<void()>([failed, why]() mutable {
                  failed.apply(why);
               }));
               return;
            }
            if (!result.isAccepted() || result.files().length() == 0_si) {
               return;
            }
            const File file = result.files()[0_si];

            owner.invokeLater(Function<void()>([then, file]() mutable {
               then.apply(file);
            }));
         });

   waiting->start();
   waiting->detach();
}

String milliseconds(slong nanos) {
   return(String::format("{:.3f} ms"_s, static_cast<sdouble>(nanos) / 1000000.0_sd));
}
} // namespace

void PlaygroundView::measure(SafePointer<Data> data) {
   const sint        parses   = 20_si;
   const sint        rasters  = 5_si;
   const Sample      sample   = data->dSamples[data->dCurrent];
   const SvgDocument document = data->dDocuments[data->dCurrent];
   const Size        content  = document.size();
   slong             start    = System::nanoTime();

   for (sint i = 0_si; i < parses; ++i) {
      (void)SvgDocument::parse(sample.source());
   }
   const slong parse = (System::nanoTime() - start) / parses;

   start = System::nanoTime();
   for (sint i = 0_si; i < rasters; ++i) {
      (void)SvgRenderer::rasterize(document, content, data->dMultiple);
   }
   const slong  raster = (System::nanoTime() - start) / rasters;
   const slong  vector = data->dVectorClock->lastPaintNanos();
   const slong  bitmap = data->dBitmapClock->lastPaintNanos();
   const String unpainted("not painted yet"_s);

   data->dPanel->setTimings(Array<String>::of(
                               String::format("Parse: {} (mean of {})"_s, milliseconds(parse), parses),
                               String::format("Rasterize at {}×, {}: {} (mean of {})"_s,
                                              static_cast<sint>(data->dMultiple), pixels(content, data->dMultiple),
                                              milliseconds(raster), rasters),
                               String::format("Last vector repaint: {}"_s,
                                              vector == 0_sl ? unpainted : milliseconds(vector)),
                               String::format("Last bitmap repaint: {}"_s,
                                              bitmap == 0_sl ? unpainted : milliseconds(bitmap))));
}

void PlaygroundView::openFile(SafePointer<Data> data) {
   if (data->dOwner.isNull()) {
      data->dNotice->setText("No window to open a file dialog over"_s);
      return;
   }
   const WeakPointer<Data> weak(data);
   const FileDialogRequest request(FileDialogMode::OPEN_FILE, "Open an SVG document"_s, File(null), String::EMPTY,
                                   Array<FileDialogFilter>::of(FileDialogFilter("SVG documents"_s,
                                                                                Array<String>::of("svg"_s))));

   whenChosen(FileDialog::show(data->dOwner, request), Function<void(File)>([weak](File file) {
         if (SafePointer<Data> held = weak.lock()) {
            load(held, file);
         }
      }), Function<void(String)>([weak](String why) {
         if (SafePointer<Data> held = weak.lock()) {
            held->dNotice->setText(String::format("The file dialog could not open: {}"_s, why));
         }
      }));
}

void PlaygroundView::load(SafePointer<Data> data, File file) {
   const String name = file.getName();

   try {
      const String      source   = Files::readString(file);
      const SvgDocument document = SvgDocument::parse(source);

      // Refused before anything changes: no tab, no sample, nothing shown.
      if (Picture::of(document, data->dMultiple).image().isNull()) {
         data->dNotice->setText(String::format("Could not open {}: too large to rasterize even at 1\u00d7 ({})"_s, name,
                                               pixels(document.size(), 1.0_sd)));
         return;
      }
      // The tab is named for the file, short enough to sit among the others.
      const String title = name.length() > 18_si ? name.substring(0_si, 17_si) + "…"_s : name;
      const Sample sample(title, String::format("Opened from {}"_s, name), source);
      const Tab    tab("opened"_s, title, SafePointer<Component>(SafePointer<Column>::create()));

      if (data->dOpened < 0_si) {
         // Placed after the built-in samples, before the gallery.
         data->dOpened = data->dSamples.size();
         data->dSamples.add(sample);
         data->dDocuments.add(document);
         (void)data->dTabs->addTab(data->dOpened, tab);
      } else {
         (void)data->dSamples.set(data->dOpened, sample);
         (void)data->dDocuments.set(data->dOpened, document);
         (void)data->dTabs->removeTab(data->dOpened);
         (void)data->dTabs->addTab(data->dOpened, tab);
      }
      data->dCurrent = -1_si;   // whatever was shown, this one is new
      data->dTabs->selectTab(data->dOpened);
      show(data, data->dOpened);
      data->dNotice->setText(String::format("Opened {}: {} elements; the Inspector shows what was skipped"_s, name,
                                            document.elementCount()));
   } catch (const Throwable& failure) {
      // Not an SVG, past the limits, or unreadable: said, and the view stays as it was.
      data->dNotice->setText(String::format("Could not open {}: {}"_s, name, failure.getMessage()));
   }
}

void PlaygroundView::exportFile(SafePointer<Data> data) {
   if (data->dOwner.isNull()) {
      data->dNotice->setText("No window to open a file dialog over"_s);
      return;
   }
   const WeakPointer<Data> weak(data);
   // Named for the sample, an opened file's own extension dropped.
   String base = data->dSamples[data->dCurrent].name();

   if (base.toLowerCase().endsWith(".svg"_s)) {
      base = base.substring(0_si, base.length() - 4_si);
   }
   const String            suggested = String::format("{}.png"_s, base);
   const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Export the bitmap as PNG"_s, File(null), suggested,
                                   Array<FileDialogFilter>::of(FileDialogFilter("PNG images"_s,
                                                                                Array<String>::of("png"_s))));

   whenChosen(FileDialog::show(data->dOwner, request), Function<void(File)>([weak](File file) {
         if (SafePointer<Data> held = weak.lock()) {
            save(held, file);
         }
      }), Function<void(String)>([weak](String why) {
         if (SafePointer<Data> held = weak.lock()) {
            held->dNotice->setText(String::format("The file dialog could not open: {}"_s, why));
         }
      }));
}

void PlaygroundView::save(SafePointer<Data> data, File file) {
   namespace pixels = com::srishticpp::image;

   try {
      // The bitmap the right pane shows: this document at the chosen multiple,
      // with its alpha, and none of the checkered ground behind it.
      const SvgDocument         document = data->dDocuments[data->dCurrent];
      const Bitmap              bitmap   = SvgRenderer::rasterize(document, document.size(), data->dMultiple).bitmap();
      const pixels::PixelFormat format   = bitmap.format() == Bitmap::PixelFormat::BGRA8 ?
                                           pixels::PixelFormat::BGRA8 : pixels::PixelFormat::RGBA8;
      const pixels::Image written = pixels::Image::of(bitmap.width(), bitmap.height(), format,
                                                      pixels::ColorSpace::sRGB(), pixels::AlphaType::Straight,
                                                      bitmap.pixels());

      pixels::ImageIO::write(written, file, pixels::ImageFormat::Png);
      data->dNotice->setText(String::format("Saved {}: {} × {} px"_s, file.getName(), bitmap.width(),
                                            bitmap.height()));
   } catch (const Throwable& failure) {
      data->dNotice->setText(String::format("Could not save {}: {}"_s, file.getName(), failure.getMessage()));
   }
}
} // namespace com::example::svgplayground
