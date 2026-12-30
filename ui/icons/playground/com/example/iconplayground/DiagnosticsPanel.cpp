// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/DiagnosticsPanel.hpp"

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/example/iconplayground/IconLibrary.hpp"
#include "com/example/iconplayground/IconSwatch.hpp"
#include "com/example/iconplayground/PanelParts.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::io;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::svg;

struct DiagnosticsPanel::Data {
   SafePointer<ScrollView> dScroll;
   SafePointer<Switch>     dMissing;
   SafePointer<Switch>     dBroken;
   SafePointer<Label>      dMissingNow;
   SafePointer<Label>      dBrokenNow;
   SafePointer<Label>      dLazyNow;
   /// Holds demo.lazy's swatch once "Draw it" is asked for; empty until then.
   SafePointer<Row>        dLazyDrawn;
   SafePointer<Label>      dLoadedNow;
   /// The loaded file's icon, drawn as the toolkit draws it.
   SafePointer<Row>        dLoadedDrawn;
   SafePointer<Label>      dStatus;
   Function<void()>        dChanged;
   Window                  dOwner{ null };
};

namespace {
/// What the registry says about @p name now, read without loading it.
String stateOf(const String& name) {
   const IconRegistration about = IconRegistry::describe(name);

   if (about.source() == IconRegistration::Source::NONE) {
      return(String::format("{}: not registered"_s, name));
   }
   return(String::format("{}: resource {}, {}"_s, name, about.resourceName(),
                         about.hasFailed() ? "could not be read -- it draws nothing"_s :
                         about.isLoaded() ? "read"_s : "not read yet"_s));
}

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
} // namespace

DiagnosticsPanel::DiagnosticsPanel(Function<void()> changed) : mData(SafePointer<Data>::create()) {
   changed.requireNonNull("changed");
   mData->dChanged = changed;
   const WeakPointer<Data> weak(mData);

   // Failures: a resource the opener does not have, and one that is not SVG.
   mData->dMissing    = SafePointer<Switch>::create("Register demo.missing, a file the opener does not have"_s);
   mData->dBroken     = SafePointer<Switch>::create("Register demo.broken, a file that is not an SVG document"_s);
   mData->dMissingNow = PanelParts::note(String::EMPTY);
   mData->dBrokenNow  = PanelParts::note(String::EMPTY);
   const auto failures = Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            IconLibrary::registerFailures(data->dMissing->isSelected(), data->dBroken->isSelected());
            data->dChanged.apply();
            describe(data);
         }
      });

   (void)mData->dMissing->addEventListener(EventType::VALUE_CHANGED, failures);
   (void)mData->dBroken->addEventListener(EventType::VALUE_CHANGED, failures);

   // Lazy reading: registered, described as not read, read once something draws it.
   mData->dLazyNow   = PanelParts::note(String::EMPTY);
   mData->dLazyDrawn = SafePointer<Row>::create(10.0_sd);
   SafePointer<Button> lazy = SafePointer<Button>::create("Register demo.lazy without drawing it"_s);
   SafePointer<Button> draw = SafePointer<Button>::create("Draw it here"_s);

   (void)lazy->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            IconLibrary::registerLazily();
            data->dLazyDrawn->clearChildren();
            data->dChanged.apply();
            describe(data);
         }
      }));
   (void)draw->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data) {
            return;
         }
         // Drawn through the registry like any control's icon, which reads the
         // resource now; resolved here too, so the line below can say so at once.
         SafePointer<IconSwatch> swatch = SafePointer<IconSwatch>::create("demo.lazy"_s, 24.0_sd);

         swatch->setLeastRoom(36.0_sd);
         swatch->setFramed(true);
         data->dLazyDrawn->clearChildren();
         data->dLazyDrawn->addChild(SafePointer<Component>(swatch));
         (void)IconRegistry::resolve("demo.lazy"_s);
         describe(data);
      }));
   SafePointer<Row> lazyButtons = SafePointer<Row>::create(10.0_sd);

   lazyButtons->addChild(SafePointer<Component>(lazy));
   lazyButtons->addChild(SafePointer<Component>(draw));
   lazyButtons->addChild(SafePointer<Component>(mData->dLazyDrawn));

   // A file of the reader's own.
   mData->dLoadedNow   = PanelParts::note("Nothing loaded"_s);
   mData->dLoadedDrawn = SafePointer<Row>::create(10.0_sd);
   SafePointer<Button> open   = SafePointer<Button>::create("Load an SVG file..."_s);
   SafePointer<Button> remove = SafePointer<Button>::create("Remove loaded icons"_s);

   (void)open->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            choose(data);
         }
      }));
   (void)remove->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            const sint removed = IconLibrary::removeLoaded();

            data->dLoadedDrawn->clearChildren();
            data->dLoadedNow->setText("Nothing loaded"_s);
            data->dStatus->setText(String::format("Removed {} loaded {}"_s, removed,
                                                  removed == 1_si ? "icon"_s : "icons"_s));
            data->dChanged.apply();
         }
      }));
   SafePointer<Row> fileButtons = SafePointer<Row>::create(10.0_sd);

   fileButtons->addChild(SafePointer<Component>(open));
   fileButtons->addChild(SafePointer<Component>(remove));
   mData->dStatus = PanelParts::note(String::EMPTY);

   SafePointer<Column> column = SafePointer<Column>::create(12.0_sd);

   column->addChild(SafePointer<Component>(PanelParts::heading("Failures"_s)));
   column->addChild(PanelParts::lines(Array<String>::of(
                                         "A resource that cannot be read draws nothing, and every other icon draws as "
                                         "before."_s,
                                         "Register one, then open the Gallery: its tile carries a warning, and the "
                                         "Inspector says why."_s)));
   column->addChild(PanelParts::natural(SafePointer<Component>(mData->dMissing)));
   column->addChild(SafePointer<Component>(mData->dMissingNow));
   column->addChild(PanelParts::natural(SafePointer<Component>(mData->dBroken)));
   column->addChild(SafePointer<Component>(mData->dBrokenNow));
   column->addChild(SafePointer<Component>(PanelParts::heading("Read when first drawn"_s)));
   column->addChild(PanelParts::lines(Array<String>::of(
                                         "Registering a resource reads nothing; describing it reads nothing."_s,
                                         "It is read the first time something draws it, and then kept."_s)));
   column->addChild(SafePointer<Component>(lazyButtons));
   column->addChild(SafePointer<Component>(mData->dLazyNow));
   column->addChild(SafePointer<Component>(PanelParts::heading("An SVG file of your own"_s)));
   column->addChild(PanelParts::lines(Array<String>::of(
                                         "Read, never written, and parsed by the same SvgDocument::parse() every icon "
                                         "goes through."_s,
                                         "Registered as demo.loaded.<file name>, and taken back when the window "
                                         "closes."_s)));
   column->addChild(SafePointer<Component>(fileButtons));
   column->addChild(SafePointer<Component>(mData->dLoadedDrawn));
   column->addChild(SafePointer<Component>(mData->dLoadedNow));
   column->addChild(SafePointer<Component>(mData->dStatus));
   column->setLayoutParameters(column->layoutParameters().withMargin(Insets(4.0_sd, 4.0_sd, 16.0_sd, 4.0_sd)));
   mData->dScroll = SafePointer<ScrollView>::create(SafePointer<Component>(column));
   mData->dScroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   describe(mData);
}

DiagnosticsPanel::DiagnosticsPanel(snull) : Container(null), mData(null) {
}

DiagnosticsPanel::~DiagnosticsPanel() = default;

void DiagnosticsPanel::setOwner(Window owner) {
   mData->dOwner = owner;
}

void DiagnosticsPanel::load(File file) {
   loadInto(mData, file);
}

void DiagnosticsPanel::refresh() {
   describe(mData);
}

sbool DiagnosticsPanel::isNull() const {
   return(!mData || Container::isNull());
}

Size DiagnosticsPanel::onMeasure(Constraints constraints) {
   attach();
   return(mData->dScroll->measure(constraints));
}

void DiagnosticsPanel::onArrange(Rectangle localBounds) {
   attach();
   mData->dScroll->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void DiagnosticsPanel::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dScroll));
   }
}

void DiagnosticsPanel::describe(SafePointer<Data> data) {
   data->dMissingNow->setText(stateOf("demo.missing"_s));
   data->dBrokenNow->setText(stateOf("demo.broken"_s));
   data->dLazyNow->setText(stateOf("demo.lazy"_s));
   // The switches say what the registry holds, whoever changed it.
   data->dMissing->setSelected(IconRegistry::describe("demo.missing"_s).source() !=
                               IconRegistration::Source::NONE);
   data->dBroken->setSelected(IconRegistry::describe("demo.broken"_s).source() != IconRegistration::Source::NONE);
}

void DiagnosticsPanel::choose(SafePointer<Data> data) {
   if (data->dOwner.isNull()) {
      data->dStatus->setText("No window to open a file dialog over"_s);
      return;
   }
   const WeakPointer<Data> weak(data);
   const FileDialogRequest request(FileDialogMode::OPEN_FILE, "Load an SVG icon"_s, File(null), String::EMPTY,
                                   Array<FileDialogFilter>::of(FileDialogFilter("SVG documents"_s,
                                                                                Array<String>::of("svg"_s))));

   whenChosen(FileDialog::show(data->dOwner, request), Function<void(File)>([weak](File file) {
         if (SafePointer<Data> held = weak.lock()) {
            loadInto(held, file);
         }
      }), Function<void(String)>([weak](String why) {
         if (SafePointer<Data> held = weak.lock()) {
            held->dStatus->setText(String::format("The file dialog could not open: {}"_s, why));
         }
      }));
}

void DiagnosticsPanel::loadInto(SafePointer<Data> data, File file) {
   const String fileName = file.getName();

   try {
      // Read, never written; parsed by the parser every SVG icon goes through.
      const SvgDocument       document = SvgDocument::parse(Files::readString(file));
      const String            name     = IconLibrary::registerLoaded(fileName, document);
      SafePointer<IconSwatch> swatch   = SafePointer<IconSwatch>::create(name, 48.0_sd);

      swatch->setLeastRoom(72.0_sd);
      swatch->setFramed(true);
      data->dLoadedDrawn->clearChildren();
      data->dLoadedDrawn->addChild(SafePointer<Component>(swatch));
      data->dLoadedNow->setText(String::format("{} is registered as {}: it is in the gallery too"_s, fileName,
                                               name));
      data->dStatus->setText(String::format("Loaded {}: {} {}"_s, fileName, document.elementCount(),
                                            document.elementCount() == 1_si ? "element"_s : "elements"_s));
      data->dChanged.apply();
   } catch (const Throwable& failure) {
      // Not an SVG, past the limits, or unreadable: said, and nothing registered.
      data->dStatus->setText(String::format("Could not load {}: {}"_s, fileName, failure.getMessage()));
   }
}
} // namespace com::example::iconplayground
