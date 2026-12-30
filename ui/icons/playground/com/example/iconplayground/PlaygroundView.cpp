// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/PlaygroundView.hpp"

#include "com/example/iconplayground/ComponentsPanel.hpp"
#include "com/example/iconplayground/DiagnosticsPanel.hpp"
#include "com/example/iconplayground/IconGallery.hpp"
#include "com/example/iconplayground/IconLibrary.hpp"
#include "com/example/iconplayground/IconSizes.hpp"
#include "com/example/iconplayground/InspectorPanel.hpp"
#include "com/example/iconplayground/RegistryPanel.hpp"
#include "com/example/iconplayground/SelectionPreview.hpp"
#include "com/example/iconplayground/StatesPanel.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;

struct PlaygroundView::Data {
   SafePointer<Column>            dColumn;
   SafePointer<IconGallery>       dGallery;
   SafePointer<SelectionPreview>  dPreview;
   SafePointer<StatesPanel>       dStates;
   SafePointer<RegistryPanel>     dRegistry;
   SafePointer<InspectorPanel>    dInspector;
   SafePointer<DiagnosticsPanel>  dDiagnostics;
   SafePointer<TextField>         dFilter;
   SafePointer<Label>             dMatches;
   SafePointer<ComboBox<String> > dSizes;
   SafePointer<Button>            dTheme;
   String                         dSelected;
   sdouble                        dSize = 24.0_sd;
};

namespace {
SafePointer<Label> secondary(const String& text) {
   SafePointer<Label> label = SafePointer<Label>::create(text);

   label->setSecondary(true);
   return(label);
}

sbool darkInForce() {
   return(ThemeManager::theme().name().equals("dark"_s));
}

/// What the theme button offers: the theme not in force.
String themeOffer() {
   return(darkInForce() ? "Light theme"_s : "Dark theme"_s);
}
} // namespace

PlaygroundView::PlaygroundView() : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);
   const Array<sdouble>    sizes = IconSizes::all();

   mData->dSize = sizes[IconSizes::DEFAULT_INDEX];

   // The title, then what the icons are seen under: a size and a theme.
   SafePointer<Label> title = SafePointer<Label>::create("Srishti Icon Playground"_s);

   title->setHeading(true);
   SafePointer<Column> heading = SafePointer<Column>::create(2.0_sd);

   heading->addChild(SafePointer<Component>(title));
   heading->addChild(SafePointer<Component>(secondary("Icons, resources, themes and the controls that show them"_s)));
   heading->setLayoutParameters(heading->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

   mData->dSizes = SafePointer<ComboBox<String> >::create(
      SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(IconSizes::labels())));
   mData->dSizes->selectIndex(IconSizes::DEFAULT_INDEX);
   // A pick reports through VALUE_CHANGED, as a combo's always does.
   (void)mData->dSizes->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                            [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data) {
            return;
         }
         const Array<sdouble> all = IconSizes::all();
         const sint chosen        = Math::max(0_si, data->dSizes->selectedIndex());

         if (all[chosen] != data->dSize) {
            data->dSize = all[chosen];
            data->dGallery->setIconSize(data->dSize);
            refresh(data);
         }
      }));
   mData->dTheme = SafePointer<Button>::create(themeOffer());
   (void)mData->dTheme->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                            [weak](SafePointer<Event>) {
         SafePointer<Data> data = weak.lock();

         if (!data) {
            return;
         }
         // Every window repaints in the new theme; what the selected name
         // resolves to is said again, since a theme variant may now be in force.
         ThemeManager::setMode(darkInForce() ? ThemeMode::LIGHT : ThemeMode::DARK);
         data->dTheme->setText(themeOffer());
         data->dRegistry->refresh();
         refresh(data);
      }));
   // Changes the playground makes to the registry, wherever they are made.
   const Function<void()> registryChanged([weak]() {
                                          if (SafePointer<Data> data = weak.lock()) {
                                             changed(data);
                                          }
         });
   SafePointer<Row> header = SafePointer<Row>::create(12.0_sd);

   header->addChild(SafePointer<Component>(heading));
   header->addChild(SafePointer<Component>(secondary("Size"_s)));
   header->addChild(SafePointer<Component>(mData->dSizes));
   header->addChild(SafePointer<Component>(mData->dTheme));

   // The gallery, its tiles wrapping to the pane's width.
   mData->dGallery = SafePointer<IconGallery>::create(mData->dSize, Function<void(String)>([weak](String name) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dSelected = name;
            refresh(data);
         }
      }));

   // The selected icon, in a card that follows the gallery.
   mData->dPreview = SafePointer<SelectionPreview>::create();
   SafePointer<Card> selected = SafePointer<Card>::create("Selected icon"_s);

   selected->body()->addChild(SafePointer<Component>(mData->dPreview));
   // A filter over the names, case aside; it hides tiles and changes nothing registered.
   mData->dFilter = SafePointer<TextField>::create();
   mData->dFilter->setPlaceholder("Filter by name"_s);
   mData->dFilter->setLayoutParameters(mData->dFilter->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   mData->dMatches = secondary(String::EMPTY);
   (void)mData->dFilter->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                             [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dGallery->setFilter(data->dFilter->text());
            count(data);
         }
      }));
   SafePointer<Row> search = SafePointer<Row>::create(12.0_sd);

   search->addChild(SafePointer<Component>(mData->dFilter));
   search->addChild(SafePointer<Component>(mData->dMatches));
   SafePointer<Column> page = SafePointer<Column>::create(18.0_sd);

   page->addChild(SafePointer<Component>(search));
   page->addChild(SafePointer<Component>(mData->dGallery));
   page->addChild(SafePointer<Component>(selected));
   // One scroll for both, down only: the card sits under the last row of tiles
   // whatever the window's height, and the tiles wrap rather than run off.
   SafePointer<ScrollView> gallery = SafePointer<ScrollView>::create(SafePointer<Component>(page));

   gallery->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   // The selected icon on real buttons in each state, the commands that
   // carry icons into every kind of control, and what registration does.
   mData->dStates   = SafePointer<StatesPanel>::create(IconLibrary::builtInNames()[0_si]);
   mData->dRegistry = SafePointer<RegistryPanel>::create(registryChanged);
   // What the registry holds, and what it does when things go wrong.
   mData->dInspector   = SafePointer<InspectorPanel>::create();
   mData->dDiagnostics = SafePointer<DiagnosticsPanel>::create(registryChanged);
   SafePointer<TabView> tabs = SafePointer<TabView>::create(Array<Tab>::of(
                                                               Tab("gallery"_s, "Gallery"_s,
                                                                   SafePointer<Component>(gallery)),
                                                               Tab("states"_s, "States"_s,
                                                                   SafePointer<Component>(mData->dStates)),
                                                               Tab("components"_s, "Components"_s,
                                                                   SafePointer<Component>(
                                                                      SafePointer<ComponentsPanel>::create())),
                                                               Tab("registry"_s, "Registry"_s,
                                                                   SafePointer<Component>(mData->dRegistry)),
                                                               Tab("inspector"_s, "Inspector"_s,
                                                                   SafePointer<Component>(mData->dInspector)),
                                                               Tab("diagnostics"_s, "Diagnostics"_s,
                                                                   SafePointer<Component>(mData->dDiagnostics))));

   tabs->setTabFitted(true);
   // Shown again, a tab reads the registry again: the gallery may have drawn,
   // and so read, a resource since the tab was last shown.
   (void)tabs->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                   [weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dInspector->refresh();
            data->dDiagnostics->refresh();
         }
      }));
   tabs->setLayoutParameters(tabs->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

   mData->dColumn = SafePointer<Column>::create(14.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(header));
   mData->dColumn->addChild(SafePointer<Component>(tabs));

   const Array<String> names = IconLibrary::applicationNames();

   mData->dSelected = names.length() > 0_si ? names[0_si] : IconLibrary::builtInNames()[0_si];
   count(mData);
   refresh(mData);
}

PlaygroundView::PlaygroundView(snull) : Container(null), mData(null) {
}

PlaygroundView::~PlaygroundView() = default;

void PlaygroundView::setOwner(Window owner) {
   mData->dDiagnostics->setOwner(owner);
}

void PlaygroundView::select(const String& name) {
   mData->dSelected = name;
   refresh(mData);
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

void PlaygroundView::refresh(SafePointer<Data> data) {
   data->dGallery->select(data->dSelected);
   data->dPreview->show(data->dSelected, data->dSize);
   data->dStates->showIcon(data->dSelected);
   data->dInspector->show(data->dSelected);
}

void PlaygroundView::changed(SafePointer<Data> data) {
   // A name registered or taken back: the gallery is built again from the
   // registry, and a selection whose name is gone falls back to the first.
   data->dGallery->reload();
   const IconRegistration about = IconRegistry::describe(data->dSelected);

   if (about.source() == IconRegistration::Source::NONE && about.themeVariants().length() == 0_si) {
      const Array<String> names = IconLibrary::applicationNames();

      data->dSelected = names.length() > 0_si ? names[0_si] : IconLibrary::builtInNames()[0_si];
   }
   count(data);
   data->dRegistry->refresh();
   data->dDiagnostics->refresh();
   refresh(data);
}

void PlaygroundView::count(SafePointer<Data> data) {
   const sint shown = data->dGallery->matchCount();
   const sint all   = data->dGallery->iconCount();

   data->dMatches->setText(shown == all ? String::format("{} icons"_s, all) :
                           String::format("{} of {} icons"_s, shown, all));
}
} // namespace com::example::iconplayground
