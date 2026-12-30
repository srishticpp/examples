// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/RegistryPanel.hpp"

#include "com/example/iconplayground/IconSwatch.hpp"
#include "com/example/iconplayground/PanelParts.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::svg;
using namespace com::srishticpp::ui::theme;

struct RegistryPanel::Data {
   SafePointer<ScrollView> dScroll;
   SafePointer<TabView>    dTabs;
   /// One switch and one status line per glyph the panel can replace.
   SafePointer<Switch>     dCloseSwitch;
   SafePointer<Switch>     dChevronSwitch;
   SafePointer<Label>      dCloseNow;
   SafePointer<Label>      dChevronNow;
   SafePointer<Label>      dLogoNow;
   Function<void()>        dChanged;
   sint                    dAdded = 0_si;
};

namespace {
// The application's replacements: a ring with a cross in it, and a solid
// triangle for the chevron. Both in currentColor, so they follow the theme.
const String RINGED_CLOSE_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
   "stroke-width='2' stroke-linecap='round'><circle cx='12' cy='12' r='9'/><path d='M9 9l6 6M15 9l-6 6'/></svg>"_s;
const String TRIANGLE_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'>"
   "<path d='M6 9h12l-6 7z' fill='currentColor'/></svg>"_s;

/// The built-in name of the glyph @p which (0 the close cross, 1 the chevron).
String builtInName(sint which) {
   return(IconRegistry::builtIn(which == 0_si ? StandardIcon::CLOSE : StandardIcon::CHEVRON_DOWN).name());
}

/// Whether the application's registration stands in for @p name's glyph now.
sbool overridden(const String& name) {
   return(!IconRegistry::resolve(name).isStandard());
}

/// What @p name resolves to, said for a reader.
String nowFor(const String& name) {
   return(String::format("{}: {}"_s, name,
                         overridden(name) ? "overridden by the application"_s : "the built-in glyph"_s));
}

/// A status row: the icon @p name resolves to, drawn as the toolkit draws it, beside @p text.
SafePointer<Component> statusRow(const String& name, SafePointer<Label> text) {
   SafePointer<IconSwatch> now = SafePointer<IconSwatch>::create(name, 20.0_sd);
   SafePointer<Row>        row = SafePointer<Row>::create(10.0_sd);

   now->setLeastRoom(32.0_sd);
   now->setFramed(true);
   text->setLayoutParameters(text->layoutParameters().withAlignment(
                                LayoutParameters::Alignment::START, LayoutParameters::Alignment::CENTER));
   row->addChild(SafePointer<Component>(now));
   row->addChild(SafePointer<Component>(text));
   return(SafePointer<Component>(row));
}

SafePointer<Component> page(const String& text) {
   SafePointer<Label> label = PanelParts::note(text);

   label->setLayoutParameters(label->layoutParameters().withMargin(Insets(12.0_sd)));
   return(SafePointer<Component>(label));
}
} // namespace

RegistryPanel::RegistryPanel(Function<void()> changed) : mData(SafePointer<Data>::create()) {
   changed.requireNonNull("changed");
   mData->dChanged = changed;
   const WeakPointer<Data> weak(mData);

   // The logo: one name, a plain registration, and art of its own for "dark".
   SafePointer<IconSwatch> logo = SafePointer<IconSwatch>::create("demo.logo"_s, 48.0_sd);

   logo->setLeastRoom(80.0_sd);
   logo->setFramed(true);
   SafePointer<Button> logoButton = SafePointer<Button>::create("Logo"_s);

   logoButton->setIcon(Icon::named("demo.logo"_s));
   mData->dLogoNow = PanelParts::note(String::EMPTY);
   SafePointer<Column> logoText = SafePointer<Column>::create(6.0_sd);

   logoText->addChild(PanelParts::lines(Array<String>::of(
                                           "demo.logo is registered once for every theme, and again for the "
                                           "dark theme alone."_s,
                                           "Switch the theme above: the swatch and the button both draw the art "
                                           "for the theme in force."_s)));
   logoText->addChild(SafePointer<Component>(mData->dLogoNow));
   logoText->addChild(PanelParts::natural(SafePointer<Component>(logoButton)));
   logoText->setLayoutParameters(logoText->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   SafePointer<Row> variants = SafePointer<Row>::create(18.0_sd);

   variants->addChild(SafePointer<Component>(logo));
   variants->addChild(SafePointer<Component>(logoText));

   // The toolkit's own glyphs, replaced by registering their built-in names.
   mData->dCloseSwitch   = SafePointer<Switch>::create("Use custom close icon"_s);
   mData->dChevronSwitch = SafePointer<Switch>::create("Use custom dropdown arrow"_s);
   (void)mData->dCloseSwitch->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                                  [weak](SafePointer<Event>) {
         toggle(weak, 0_si);
      }));
   (void)mData->dChevronSwitch->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                                    [weak](SafePointer<Event>) {
         toggle(weak, 1_si);
      }));
   mData->dCloseNow   = PanelParts::note(String::EMPTY);
   mData->dChevronNow = PanelParts::note(String::EMPTY);
   SafePointer<Column> switches = SafePointer<Column>::create(8.0_sd);

   switches->addChild(PanelParts::natural(SafePointer<Component>(mData->dCloseSwitch)));
   switches->addChild(statusRow(builtInName(0_si), mData->dCloseNow));
   switches->addChild(PanelParts::natural(SafePointer<Component>(mData->dChevronSwitch)));
   switches->addChild(statusRow(builtInName(1_si), mData->dChevronNow));

   // Closable tabs, open before any replacement, and more added after one.
   mData->dTabs = SafePointer<TabView>::create(Array<Tab>::of(
                                                  Tab("first"_s, "First"_s, page("Opened with the panel"_s), true),
                                                  Tab("second"_s, "Second"_s, page("Opened with the panel"_s), true)));
   mData->dTabs->setTabFitted(true);
   SafePointer<Button> add = SafePointer<Button>::create("Add a tab"_s);

   add->setIcon(IconRegistry::builtIn(StandardIcon::ADD));
   (void)add->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([weak](SafePointer<Event>) {
         if (SafePointer<Data> data = weak.lock()) {
            data->dAdded   += 1_si;
            const String id = String::format("added{}"_s, data->dAdded);

            data->dTabs->selectTab(data->dTabs->addTab(Tab(id, String::format("Added {}"_s, data->dAdded),
                                                           page("Added after the panel opened"_s), true)));
         }
      }));

   SafePointer<Column> column = SafePointer<Column>::create(14.0_sd);

   column->addChild(SafePointer<Component>(PanelParts::heading("Theme variants"_s)));
   column->addChild(SafePointer<Component>(variants));
   column->addChild(SafePointer<Component>(PanelParts::heading("Replacing a built-in glyph"_s)));
   column->addChild(PanelParts::lines(Array<String>::of(
                                         "Registering a built-in name replaces that glyph wherever the toolkit "
                                         "draws it:"_s,
                                         "in the tabs below, open or added later, in the gallery, and in the "
                                         "size chooser's arrow above."_s,
                                         "Removing the registration restores the toolkit's own."_s)));
   column->addChild(SafePointer<Component>(switches));
   column->addChild(SafePointer<Component>(mData->dTabs));
   column->addChild(PanelParts::natural(SafePointer<Component>(add)));
   column->setLayoutParameters(column->layoutParameters().withMargin(Insets(4.0_sd, 4.0_sd, 16.0_sd, 4.0_sd)));
   mData->dScroll = SafePointer<ScrollView>::create(SafePointer<Component>(column));
   mData->dScroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   describe(mData);
}

RegistryPanel::RegistryPanel(snull) : Container(null), mData(null) {
}

RegistryPanel::~RegistryPanel() = default;

void RegistryPanel::refresh() {
   describe(mData);
}

sbool RegistryPanel::isNull() const {
   return(!mData || Container::isNull());
}

Size RegistryPanel::onMeasure(Constraints constraints) {
   attach();
   return(mData->dScroll->measure(constraints));
}

void RegistryPanel::onArrange(Rectangle localBounds) {
   attach();
   mData->dScroll->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void RegistryPanel::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dScroll));
   }
}

void RegistryPanel::toggle(WeakPointer<Data> weak, sint which) {
   SafePointer<Data> data = weak.lock();

   if (!data) {
      return;
   }
   const String name   = builtInName(which);
   const sbool  wanted = (which == 0_si ? data->dCloseSwitch : data->dChevronSwitch)->isSelected();

   // Registering a built-in name replaces its glyph; removing the registration
   // falls back to the toolkit's own. Either repaints every open window. Done
   // only when the switch and the registry disagree, so setting a switch to
   // what the registry already holds changes nothing.
   if (wanted && !overridden(name)) {
      IconRegistry::put(name, Icon::of(SvgDocument::parse(which == 0_si ? RINGED_CLOSE_SVG : TRIANGLE_SVG)));
   } else if (!wanted && overridden(name)) {
      (void)IconRegistry::remove(name);
   }
   describe(data);
   data->dChanged.apply();
}

void RegistryPanel::describe(SafePointer<Data> data) {
   // The switches say what the registry holds, whoever changed it.
   data->dCloseSwitch->setSelected(overridden(builtInName(0_si)));
   data->dChevronSwitch->setSelected(overridden(builtInName(1_si)));
   data->dCloseNow->setText(nowFor(builtInName(0_si)));
   data->dChevronNow->setText(nowFor(builtInName(1_si)));
   data->dLogoNow->setText(String::format("Under the {} theme, demo.logo draws the {} art"_s,
                                          ThemeManager::theme().name(),
                                          ThemeManager::theme().name().equals("dark"_s) ? "dark"_s : "plain"_s));
}
} // namespace com::example::iconplayground
