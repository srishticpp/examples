// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/pdfplayground/PlaygroundView.hpp"

#include "com/srishticpp/pdf/navigation/outline/PdfOutline.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/example/pdfplayground/DocumentReport.hpp"
#include "com/example/pdfplayground/Navigator.hpp"
#include "com/srishticpp/ui/pdf/PdfEditor.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/PdfPosition.hpp"
#include "com/srishticpp/pdf/PdfRectangle.hpp"
#include "com/srishticpp/pdf/PdfRotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotationType.hpp"
#include "com/srishticpp/pdf/navigation/destination/PdfDestination.hpp"
#include "com/srishticpp/pdf/object/PdfObjectId.hpp"
#include "com/srishticpp/pdf/text/PdfDocumentTextExtractor.hpp"
#include "com/srishticpp/pdf/text/PdfTextExtractionOptions.hpp"
#include "com/srishticpp/pdf/text/PdfTextPage.hpp"
#include "com/srishticpp/pdf/rendering/PdfPageRenderer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::pdf;
using namespace com::srishticpp::pdf::annotation;
using namespace com::srishticpp::pdf::navigation::destination;
using namespace com::srishticpp::pdf::text;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

const String PlaygroundView::PAGE_TAB("page");
const String PlaygroundView::TEXT_TAB("text");
const String PlaygroundView::CONTENT_TAB("content");
const String PlaygroundView::OBJECTS_TAB("objects");
const String PlaygroundView::ANNOTATIONS_TAB("annotations");
const String PlaygroundView::DOCUMENT_TAB("document");

namespace {
/// The tabs, in the strip's order; the index is what the strip reports.
const sint PAGE        = 0_si;
const sint TEXT        = 1_si;
const sint CONTENT     = 2_si;
const sint OBJECTS     = 3_si;
const sint ANNOTATIONS = 4_si;
const sint DOCUMENT    = 5_si;
/// How much Zoom In and Zoom Out change the zoom by.
const sdouble ZOOM_STEP = 1.25_sd;
/// The scroll bar's room, left out when fitting the page to the width.

/// Where a note goes on a page the reader has not clicked: this far in from the top left corner, in points.
const sdouble NOTE_INSET = 36.0_sd;
} // namespace

struct PlaygroundView::Data {
   PdfDocument                                      dDocument{ null };
   String                                           dOrigin;
   slong                                            dBytes    = 0_sl;
   sint                                             dPage     = -1_si;
   sint                                             dTab      = PAGE;
   sbool                                            dModified = false;
   /// Set while dDocument is behind the viewer's edits: the tabs and navigator read it again when they need it.
   sbool                                            dStale = false;
   /// Set while the viewer's parse of a file on its way here has yet to report.
   sbool                                            dLoadingPages = false;
   /// What to do when it does.
   Function<void()>                                 dPagesLoaded{ null };
   /// Counts the re-reads asked for; an older one finishing is dropped.
   sint                                             dReadGeneration = 0_si;
   WeakPointer<Data>                                dSelf;
   /// Each page's text, extracted when first wanted; null-state until then.
   DynamicArray<PdfTextPage>                        dTexts;

   SafePointer<Column>                              dColumn;
   SafePointer<TabView>                             dTabs;
   SafePointer<SplitView>                           dSplit;
   SafePointer<Navigator>                           dNavigator;
   /// The working area: the page's scroll view or the report, whichever the tab wants.
   SafePointer<Stack>                               dMain;
   SafePointer<Component>                           dShown{ null };
   SafePointer<com::srishticpp::ui::pdf::PdfEditor> dViewer;
   sbool                                            dSyncing      = false;
   sbool                                            dUpdatingZoom = false;
   SafePointer<CodeView>                            dReport;
   SafePointer<Slider>                              dZoom;
   SafePointer<Label>                               dZoomLabel;
   SafePointer<CheckBox>                            dAnnotationsShown;
   SafePointer<CheckBox>                            dWordBoxesShown;
   SafePointer<Label>                               dPageStatus;
   SafePointer<Label>                               dNotice;
   Window                                           dOwner{ null };
};

namespace {
template<typename T>
SafePointer<T> growing(SafePointer<T> component) {
   component->setLayoutParameters(component->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   return(component);
}

/// A tab's panel: @p content on one row, with room around it.
SafePointer<Component> panel(SafePointer<Component> content) {
   SafePointer<Row> row = SafePointer<Row>::create(12.0_sd);

   row->setLayoutParameters(row->layoutParameters().withMargin(Insets(6.0_sd)));
   row->addChild(content);
   return(SafePointer<Component>(row));
}

/// A tab's panel saying what the tab shows.
SafePointer<Component> note(const String& text) {
   SafePointer<Label> made = SafePointer<Label>::create(text);

   made->setSecondary(true);
   return(panel(SafePointer<Component>(made)));
}

/// A check box that is on, running @p changed when it changes.
SafePointer<CheckBox> toggle(const String& text, sbool on, Function<void(sbool)> changed) {
   SafePointer<CheckBox> made = SafePointer<CheckBox>::create(text);

   made->setSelected(on);
   (void)made->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                   [made, changed](SafePointer<Event>) mutable {
            changed.apply(made->isSelected());
         }));
   return(made);
}
} // namespace

PdfTextPage PlaygroundView::textOf(Data& data, sint index) {
   if (data.dTexts[index].isNull()) {
      try {
         data.dTexts[index] = PdfDocumentTextExtractor::extractPage(
            data.dDocument, index, PdfTextExtractionOptions::defaults().withSortedByPosition(false));
      } catch (const Throwable& refused) {
         data.dTexts[index] = PdfTextPage::empty(index);
         data.dNotice->setText(String::format("Page {}: text not read ({})"_s, index + 1_si,
                                              refused.getMessage()));
      }
   }
   return(data.dTexts[index]);
}

PlaygroundView::PlaygroundView() : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);

   mData->dSelf = weak;

   // The working area and what fills it: the page drawn, or a report as text.
   mData->dViewer = growing(SafePointer<com::srishticpp::ui::pdf::PdfEditor>::create());
   mData->dViewer->setNavigationVisible(false);
   mData->dReport = growing(SafePointer<CodeView>::create(String::EMPTY));
   mData->dReport->setEditable(false);
   mData->dReport->setLineNumbered(true);
   mData->dMain = growing(SafePointer<Stack>::create());
   // Beside it, the pages and bookmarks to choose from.
   mData->dNavigator = growing(SafePointer<Navigator>::create());
   mData->dNavigator->setPageChosen(Function<void(sint)>([weak](sint index) {
         if (SafePointer<Data> data = weak.lock()) {
            if (index != data->dPage && !data->dDocument.isNull()) {
               data->dPage = index;
               data->dViewer->showPage(index);
               refresh(data.get());
            }
         }
      }));
   mData->dSplit = growing(SafePointer<SplitView>::create(Orientation::HORIZONTAL));
   mData->dSplit->addPane(SafePointer<Component>(mData->dNavigator), 0.22_sd);
   mData->dSplit->addPane(SafePointer<Component>(mData->dMain), 0.78_sd);
   mData->dPageStatus = SafePointer<Label>::create(String::EMPTY);
   mData->dNotice     = SafePointer<Label>::create(String::EMPTY);
   mData->dNotice->setSecondary(true);

   // The Page tab's controls: the zoom, and what the pane draws.
   SafePointer<Row>   pageRow   = SafePointer<Row>::create(12.0_sd);
   SafePointer<Label> zoomTitle = SafePointer<Label>::create("Zoom"_s);

   zoomTitle->setSecondary(true);
   mData->dZoom      = SafePointer<Slider>::create(0.25_sd, 4.0_sd, 1.0_sd);
   mData->dZoomLabel = SafePointer<Label>::create("100%"_s);
   mData->dZoom->setStep(0.05_sd);
   (void)mData->dZoom->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                           [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            applyZoom(data.get());
         }
      }));
   SafePointer<Button> fit = SafePointer<Button>::create("Fit width"_s);

   (void)fit->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            fitWidth(data.get());
         }
      }));
   (void)mData->dViewer->addEventListener(EventType::SELECTION_CHANGED,
                                          Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (auto data = weak.lock()) {
            if (data->dSyncing) {
               return;
            }
            data->dPage = data->dViewer->pageIndex();
            data->dNavigator->selectPage(data->dPage);
            data->dPageStatus->setText(data->dViewer->statusText());
            data->dUpdatingZoom = true;
            data->dZoom->setValue(data->dViewer->zoom());
            data->dZoomLabel->setText(String::format("{:.0f}%"_s, data->dViewer->zoom() * 100.0_sd));
            data->dUpdatingZoom = false;
         }
      }));
   (void)mData->dViewer->addEventListener(EventType::ACTION,
                                          Function<void(SafePointer<Event>)>([weak](SafePointer<Event> value) {
         const auto action = Class::tryCast<ActionEvent>(value.getPointer());
         if (action != null && action->commandId().equals("pdf.documentFailed"_s)) {
            if (auto data = weak.lock()) {
               data->dLoadingPages = false;
               if (!data->dPagesLoaded.isNull()) {
                  data->dPagesLoaded.apply();   // the file's own read says why, or asks for the password
               }
            }
            return;
         }
         if (action == null || (!action->commandId().equals("pdf.documentChanged"_s) &&
                                !action->commandId().equals("pdf.documentLoaded"_s))) {
            return;
         }
         if (auto data = weak.lock()) {
            if (data->dSyncing) {
               return;
            }
            data->dPage = data->dViewer->pageIndex();
            data->dPageStatus->setText(data->dViewer->statusText());
            if (data->dLoadingPages) {
               data->dLoadingPages = false;
               // The pages are ready before what the tabs describe, and the reader need not wait for that.
               if (data->dTab == PAGE) {
                  show(data.get(), SafePointer<Component>(data->dViewer));
               }
               if (!data->dPagesLoaded.isNull()) {
                  data->dPagesLoaded.apply();
               }
               return;   // the file's own read arrives through setDocument()
            }
            // An edit is on the viewer's document; this one is what the tabs and navigator describe. It is read
            // again only when something looks at it, and off the UI thread: on a large file a parse takes a second.
            data->dStale = true;
            if (data->dTab != PAGE || data->dViewer->pageCount() != data->dDocument.pages().size()) {
               readAgain(weak);
            }
         }
      }));
   mData->dNavigator->setBookmarkChosen(Function<void(PdfOutlineItem)>([weak](PdfOutlineItem bookmark) {
         if (SafePointer<Data> data = weak.lock()) {
            goTo(data.get(), bookmark);
         }
      }));
   auto continuous = toggle("Continuous"_s, true, Function<void(sbool)>([weak](sbool on) {
         if (auto data = weak.lock()) {
            data->dViewer->setContinuous(on);
         }
      }));
   auto fitPage = SafePointer<Button>::create("Fit page"_s);
   (void)fitPage->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (auto data = weak.lock()) {
            data->dViewer->fitPage();
         }
      }));
   auto find = SafePointer<Button>::create("Find"_s);
   (void)find->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (auto data = weak.lock()) {
            data->dViewer->showFindBar();
         }
      }));
   mData->dAnnotationsShown = toggle("Annotation boxes"_s, false, Function<void(sbool)>([weak](sbool on) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dViewer->setDiagnosticOverlays(on, data->dWordBoxesShown->isSelected());
         }
      }));
   mData->dWordBoxesShown = toggle("Word boxes"_s, false, Function<void(sbool)>([weak](sbool on) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dViewer->setDiagnosticOverlays(data->dAnnotationsShown->isSelected(), on);
         }
      }));
   pageRow->addChild(SafePointer<Component>(zoomTitle));
   pageRow->addChild(SafePointer<Component>(mData->dZoom));
   pageRow->addChild(SafePointer<Component>(mData->dZoomLabel));
   pageRow->addChild(SafePointer<Component>(fit));
   pageRow->addChild(fitPage);
   pageRow->addChild(continuous);
   pageRow->addChild(find);
   pageRow->addChild(SafePointer<Component>(mData->dAnnotationsShown));
   pageRow->addChild(SafePointer<Component>(mData->dWordBoxesShown));

   mData->dTabs = SafePointer<TabView>::create(Array<Tab>::of(
                                                  Tab(PAGE_TAB, "Page"_s, panel(SafePointer<Component>(pageRow))),
                                                  Tab(TEXT_TAB, "Text"_s, note(
                                                         "The page's text as PdfDocumentTextExtractor recovers it: "
                                                         "glyphs grouped into words and lines by the gaps "
                                                         "between them."_s)),
                                                  Tab(CONTENT_TAB, "Content Stream"_s, note(
                                                         "The page's instructions, one operation to a line, indented "
                                                         "within text objects and saved graphics states."_s)),
                                                  Tab(OBJECTS_TAB, "Objects"_s, note(
                                                         "The dictionaries behind the page, written as the file writes "
                                                         "them: references are named, not followed."_s)),
                                                  Tab(ANNOTATIONS_TAB, "Annotations"_s, note(
                                                         "The page's annotations with their type, rectangle, contents "
                                                         "and flags, then the document's form fields."_s)),
                                                  Tab(DOCUMENT_TAB, "Document"_s, note(
                                                         "The file's facts: version, information dictionary, metadata, "
                                                         "bookmarks, form, parser issues; then the page's."_s))));
   (void)mData->dTabs->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                           [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            const sint chosen = data->dTabs->selectedIndex();

            if (chosen >= 0_si && chosen != data->dTab) {
               data->dTab = chosen;
               refresh(data.get());
            }
         }
      }));
   mData->dColumn = SafePointer<Column>::create(10.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(mData->dTabs));
   mData->dColumn->addChild(SafePointer<Component>(mData->dSplit));
   refresh(mData.get());
}

PlaygroundView::PlaygroundView(snull) : Container(null), mData(null) {
}

PlaygroundView::~PlaygroundView() = default;

void PlaygroundView::loadPages(Array<subyte> bytes, String password, Function<void()> finished) {
   mData->dLoadingPages = true;
   mData->dPagesLoaded  = finished;
   mData->dViewer->setDocumentAsync(bytes, password);
}

slong PlaygroundView::saveTo(File file) {
   const slong written = mData->dViewer->documentBytes().length();

   mData->dViewer->save(file);
   mData->dModified = false;
   return(written);
}

void PlaygroundView::readAgain(const WeakPointer<Data>& weak) {
   auto data = weak.lock();

   if (!data) {
      return;
   }
   const sint          generation = ++data->dReadGeneration;
   const Array<subyte> bytes      = data->dViewer->workingBytes();
   const EventQueue    queue      = EventQueue::current();
   SafePointer<Thread> reading    = Thread::of([weak, bytes, generation, queue]() {
         PdfDocument document(null);

         try {
            document = PdfDocument::load(bytes);
         } catch (const Throwable&) {
            return;   // the viewer read these same bytes: nothing the tabs can add by saying so
         }
         queue.invokeLater(Function<void()>([weak, document, generation]() {
            auto current = weak.lock();

            if (!current || current->dReadGeneration != generation) {
               return;
            }
            current->dDocument = document;
            current->dStale    = false;
            reload(current.get());
            current->dNavigator->selectPage(current->dPage);
            refresh(current.get());
         }));
      });

   reading->start();
   reading->detach();
}

void PlaygroundView::setDocument(PdfDocument document, String origin, slong byteCount, Array<subyte> source) {
   mData->dDocument = document;
   mData->dOrigin   = origin;
   mData->dBytes    = byteCount;
   mData->dModified = false;
   mData->dStale    = false;
   ++mData->dReadGeneration;
   mData->dSyncing = true;
   if (document.isNull()) {
      mData->dViewer->clear();
   } else if (!source.isNull()) {
      mData->dLoadingPages = false;
      mData->dViewer->setDocument(source);
   }
   mData->dSyncing = false;
   mData->dNotice->setText(String::EMPTY);
   reload(mData.get());
   mData->dPage = document.isNull() || document.pages().isEmpty() ? -1_si : 0_si;
   mData->dNavigator->selectPage(mData->dPage);
   refresh(mData.get());
}

void PlaygroundView::reload(Data& data) {
   data.dTexts = DynamicArray<PdfTextPage>();
   String title = data.dOrigin;

   if (!data.dDocument.isNull()) {
      const sint count = data.dDocument.pages().size();

      for (sint i = 0_si; i < count; ++i) {
         data.dTexts.add(PdfTextPage(null));
      }
      try {
         const Optional<PdfDocumentInfo> info = data.dDocument.findInfo();

         if (info.isPresent() && info.get().title().isPresent() && !info.get().title().get().isEmpty()) {
            title = info.get().title().get();
         }
      } catch (const Throwable&) {
         // No readable title: the root is named for the origin.
      }
   }
   if (com::srishticpp::io::File(title).isAbsolute()) {
      title = com::srishticpp::io::File(title).getName();
   }
   data.dNavigator->setDocument(data.dDocument, title);
}

sbool PlaygroundView::isModified() const {
   return(mData->dModified || mData->dViewer->isModified());
}

void PlaygroundView::markSaved() {
   mData->dModified = false;
   mData->dViewer->markSaved();
}

void PlaygroundView::rotatePage(sint quarterTurns) {
   if (mData->dDocument.isNull() || mData->dPage < 0_si) {
      return;
   }
   mData->dViewer->rotatePage(quarterTurns);
}

void PlaygroundView::removePage() {
   if (mData->dDocument.isNull() || mData->dPage < 0_si) {
      return;
   }
   mData->dViewer->removePage();
}

void PlaygroundView::addNote(const String& text) {
   if (mData->dDocument.isNull() || mData->dPage < 0_si) {
      return;
   }
   const Point clicked = mData->dViewer->lastClick();
   PdfPosition at      = clicked.isNull() ? PdfPosition(null) : PdfPosition::of(clicked.x(), clicked.y());

   if (at.isNull()) {
      // Page sizes do not change under an edit that keeps the page, and a removal re-reads before this can run.
      const PdfRectangle box = mData->dDocument.pages().get(Math::min(mData->dPage, pageCount() - 1_si)).mediaBox();

      at = PdfPosition::of(box.lowerLeftX() + NOTE_INSET, box.upperRightY() - NOTE_INSET);
   }
   mData->dViewer->addNote(Point(at.x(), at.y()), text);
}

sint PlaygroundView::selectedAnnotation() const {
   return(mData->dViewer->selectedAnnotation());
}

void PlaygroundView::removeSelectedAnnotation() {
   const sint selected = mData->dViewer->selectedAnnotation();

   if (mData->dDocument.isNull() || mData->dPage < 0_si || selected < 0_si) {
      return;
   }
   mData->dViewer->removeAnnotation(selected);
}

void PlaygroundView::setInformation(const String& title, const String& author, const String& subject,
                                    const String& keywords) {
   if (mData->dDocument.isNull()) {
      return;
   }
   mData->dViewer->setInformation(title, author, subject, keywords);
}

PdfDocument PlaygroundView::document() const {
   return(mData->dDocument);
}

PdfDocument PlaygroundView::currentDocument() {
   if (mData->dStale) {
      ++mData->dReadGeneration;   // this read answers whatever a background one was reading for
      mData->dDocument = PdfDocument::load(mData->dViewer->workingBytes());
      mData->dStale    = false;
   }
   return(mData->dDocument);
}

void PlaygroundView::commitFormFields() {
   mData->dViewer->commitFormFields();
}

sint PlaygroundView::pageIndex() const {
   return(mData->dPage);
}

sint PlaygroundView::pageCount() const {
   return(mData->dViewer->pageCount());
}

void PlaygroundView::showPage(sint index) {
   showPage(mData.get(), index);
}

void PlaygroundView::showPage(Data& data, sint index) {
   const sint count = data.dViewer->pageCount();

   if (index < 0_si || index >= count) {
      return;
   }
   data.dPage = index;
   data.dNavigator->selectPage(index);
   data.dViewer->showPage(index);
   refresh(data);
}

void PlaygroundView::nextPage() {
   showPage(mData->dPage + 1_si);
}

void PlaygroundView::previousPage() {
   showPage(mData->dPage - 1_si);
}

void PlaygroundView::goTo(const PdfOutlineItem& bookmark) {
   goTo(mData.get(), bookmark);
}

void PlaygroundView::goTo(Data& data, const PdfOutlineItem& bookmark) {
   if (bookmark.isNull() || data.dDocument.isNull()) {
      return;
   }
   const auto outline = com::srishticpp::pdf::navigation::outline::PdfOutline::read(data.dDocument);
   if (!outline.isPresent()) {
      return;
   }
   DynamicArray<PdfOutlineItem> pending;
   const auto roots = outline.get().items();
   for (sint i = roots.length() - 1_si; i >= 0_si; --i) {
      pending.add(roots[i]);
   }
   sint index = 0_si;
   while (!pending.isEmpty()) {
      const auto item = pending[pending.size() - 1_si];
      (void)pending.removeAt(pending.size() - 1_si);
      if (item.equals(bookmark)) {
         (void)data.dViewer->goToBookmark(index);
         data.dPage = data.dViewer->pageIndex();
         data.dTabs->selectTab(PAGE);
         data.dTab = PAGE;
         refresh(data);
         return;
      }
      ++index;
      const auto children = item.children();
      for (sint i = children.length() - 1_si; i >= 0_si; --i) {
         pending.add(children[i]);
      }
   }
}

void PlaygroundView::showTab(const String& id) {
   const Array<String> ids = Array<String>::of(PAGE_TAB, TEXT_TAB, CONTENT_TAB, OBJECTS_TAB, ANNOTATIONS_TAB,
                                               DOCUMENT_TAB);

   for (sint i = 0_si; i < ids.length(); ++i) {
      if (ids[i].equals(id)) {
         mData->dTabs->selectTab(i);
         if (mData->dTab != i) {   // whether or not the strip tells of a tab already chosen
            mData->dTab = i;
            refresh(mData.get());
         }
         return;
      }
   }
}

void PlaygroundView::zoomIn() {
   mData->dZoom->setValue(mData->dZoom->value() * ZOOM_STEP);
   applyZoom(mData.get());
}

void PlaygroundView::zoomOut() {
   mData->dZoom->setValue(mData->dZoom->value() / ZOOM_STEP);
   applyZoom(mData.get());
}

void PlaygroundView::fitWidth() {
   fitWidth(mData.get());
}

void PlaygroundView::fitWidth(Data& data) {
   data.dViewer->fitWidth();
}

SafePointer<Label> PlaygroundView::pageStatus() const {
   return(mData->dPageStatus);
}

SafePointer<Label> PlaygroundView::notice() const {
   return(mData->dNotice);
}

void PlaygroundView::setOwner(Window owner) {
   mData->dOwner = owner;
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
   // Added at the first layout rather than in the constructor: a container takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}

void PlaygroundView::applyZoom(Data& data) {
   if (data.dUpdatingZoom) {
      return;
   }
   data.dViewer->setZoom(data.dZoom->value());
   data.dZoomLabel->setText(String::format("{:.0f}%"_s, data.dViewer->zoom() * 100.0_sd));
}

void PlaygroundView::show(Data& data, SafePointer<Component> component) {
   if (data.dShown.getPointer() == component.getPointer()) {
      return;
   }
   if (data.dShown) {
      (void)data.dMain->removeChild(data.dShown);
   }
   data.dShown = component;
   data.dMain->addChild(component);
}

void PlaygroundView::refresh(Data& data) {
   if (data.dDocument.isNull() || data.dPage < 0_si) {

      data.dReport->setLineWrapped(true);
      data.dReport->setText("No document is open.\n\nFile > Open PDF... reads one, and File > Sample Document makes "
                            "the three-page guide the playground describes itself with."_s);
      data.dPageStatus->setText(String::EMPTY);
      show(data, SafePointer<Component>(data.dReport));
      return;
   }
   const sint index = data.dPage;

   // Behind an edit, the viewer alone knows the page; the tabs say so until the re-read arrives.
   if (data.dStale) {
      data.dPageStatus->setText(data.dViewer->statusText());
      if (data.dTab == PAGE) {
         show(data, SafePointer<Component>(data.dViewer));
      } else {
         data.dReport->setLineWrapped(true);
         data.dReport->setText("Reading the edited document..."_s);
         show(data, SafePointer<Component>(data.dReport));
         readAgain(data.dSelf);
      }
      return;
   }
   try {
      const PdfPage      page = data.dDocument.pages().get(index);
      const PdfRectangle box  = page.mediaBox();

      const sint turned = page.rotation().degrees();

      // The pane draws the sheet as the file lays it out; the status says how a viewer would turn it.
      data.dPageStatus->setText(String::format("Page {} of {}   {:.0f} × {:.0f} pt{}"_s, index + 1_si,
                                               data.dDocument.pages().size(), box.width(), box.height(),
                                               turned == 0_si ? String::EMPTY
                                                              : String::format("   rotated {}°"_s, turned)));
      if (data.dTab == PAGE) {
         show(data, SafePointer<Component>(data.dViewer));
         return;
      }
      // The pane is not showing, so it keeps nothing of this page: a selection it kept from the page it
      // last drew would otherwise name an annotation of that page while dPage says another, and Remove
      // Selected Annotation would act on whichever annotation holds that index here.

      String written;

      switch (data.dTab) {
      case TEXT:
         written = textOf(data, index).text();
         break;

      case CONTENT:
         written = DocumentReport::content(data.dDocument, index);
         break;

      case OBJECTS:
         written = DocumentReport::objects(data.dDocument, index);
         break;

      case ANNOTATIONS:
         written = DocumentReport::annotations(data.dDocument, index);
         break;

      default:
         written = DocumentReport::document(data.dDocument, data.dOrigin, data.dBytes) + "\n"_s +
                   DocumentReport::page(data.dDocument, index);
         break;
      }
      data.dReport->setLineWrapped(data.dTab == TEXT);
      data.dReport->setText(written);
   } catch (const Throwable& refused) {
      data.dReport->setLineWrapped(true);
      data.dReport->setText(String::format("Page {} could not be read: {}"_s, index + 1_si, refused.getMessage()));
   }
   show(data, SafePointer<Component>(data.dReport));
}
} // namespace com::example::pdfplayground
