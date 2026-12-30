// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: icons as a resource. The application names its icons once --
// reading SVG files through an opener of its own, as a packaged application
// reads the files it ships -- and every control made from a command shows
// the command's icon: a toolbar button, a menu item, a tab. Monochrome icons
// are written in currentColor and follow the theme; the logo has a variant
// for the dark theme; and one button registers the toolkit's own close
// cross under its built-in name, which restyles every tab's cross at once.
#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::svg;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::icons {

/** @brief Registers application icons through an opener and shows them in controls and themes. */
class IconDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Registered once, by name. The files are read the first time an icon is drawn.
      IconRegistry::setOpener(Function<SafePointer<InputStream>(String)>(openResource));
      IconRegistry::putResource("demo.save"_s, "icons/save.svg"_s);
      IconRegistry::putResource("demo.open"_s, "icons/open.svg"_s);
      IconRegistry::putResource("demo.code"_s, "icons/code.svg"_s);
      IconRegistry::put("demo.logo"_s, Icon::of(SvgDocument::parse(LOGO_LIGHT_SVG)));
      IconRegistry::put("demo.logo"_s, "dark"_s, Icon::of(SvgDocument::parse(LOGO_DARK_SVG)));

      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Icons"_s);

      shell->setSubtitle("one icon per command, shown wherever the command is"_s);
      SafePointer<Label> status = SafePointer<Label>::create("Ready"_s);

      status->setSecondary(true);
      // The icon is defined with the action, once.
      auto said = [status](const String& what) mutable {
                     return(Function<void()>([status, what]() mutable {
               status->setText(what);
            }));
                  };
      const Command save = Command("demo.save"_s, said("Saved"_s)).withIcon(Icon::named("demo.save"_s));
      const Command open = Command("demo.open"_s, said("Opened"_s)).withIcon(Icon::named("demo.open"_s));

      // A toolbar of icon buttons, each named for a reader by its label.
      SafePointer<ToolBar> tools = SafePointer<ToolBar>::create();

      (void)tools->addCommand(open, "Open"_s);
      (void)tools->addCommand(save, "Save"_s);
      tools->addSeparator();
      // And the same commands in a menu: the icon comes with them.
      SafePointer<Menu> file = SafePointer<Menu>::create("File"_s);

      file->addItem(SafePointer<MenuItem>::create("Open"_s, open, KeyGesture("Primary+O"_s)));
      file->addItem(SafePointer<MenuItem>::create("Save"_s, save, KeyGesture("Primary+S"_s)));
      SafePointer<MenuBar> menus = SafePointer<MenuBar>::create();

      menus->addMenu(file);
      shell->setMenuBar(menus);

      // Tabs with an icon in each header, closable to show the toolkit's cross.
      SafePointer<TabView> tabs = SafePointer<TabView>::create();

      (void)tabs->addTab(Tab("main"_s, "main.cpp"_s, page("int main() { return 0; }"_s), true)
                         .withIcon(Icon::named("demo.code"_s)));
      (void)tabs->addTab(Tab("about"_s, "About"_s, page("The logo has art for each theme."_s), true)
                         .withIcon(Icon::named("demo.logo"_s)));
      tabs->setLayoutParameters(tabs->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      // The theme: monochrome icons follow it, and the logo changes its art.
      SafePointer<Button> theme = SafePointer<Button>::create("Dark theme"_s);
      (void)theme->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                       [theme](SafePointer<Event>) mutable {
            const sbool dark = ThemeManager::theme().name().equals("dark"_s);

            ThemeManager::setMode(dark ? ThemeMode::LIGHT : ThemeMode::DARK);
            theme->setText(dark ? "Dark theme"_s : "Light theme"_s);
         }));
      // The toolkit's own cross, replaced everywhere by registering its name.
      SafePointer<Button> restyle = SafePointer<Button>::create("Ringed close cross"_s);
      (void)restyle->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                         [restyle](SafePointer<Event>) mutable {
            const String close = IconRegistry::builtIn(StandardIcon::CLOSE).name();

            if (IconRegistry::remove(close)) {
               restyle->setText("Ringed close cross"_s);
            } else {
               IconRegistry::put(close, Icon::of(SvgDocument::parse(CLOSE_SVG)));
               restyle->setText("Standard close cross"_s);
            }
         }));
      tools->addItem(SafePointer<Component>(theme));
      tools->addItem(SafePointer<Component>(restyle));

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);
      body->addChild(SafePointer<Component>(tools));
      body->addChild(SafePointer<Component>(tabs));
      body->addChild(SafePointer<Component>(status));
      body->setLayoutParameters(body->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                                .withMargin(Insets(14.0_sd)));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(720.0_sd, 420.0_sd);
      shell->open();
   }

private:
   // The files an application would ship beside its executable. Monochrome
   // icons draw in currentColor, so one file serves every theme and every state.
   static inline const String SAVE_SVG = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
      "stroke-width='2' stroke-linecap='round' stroke-linejoin='round'>"
      "<path d='M5 3h11l3 3v13a2 2 0 0 1-2 2H7a2 2 0 0 1-2-2z'/><path d='M8 3v6h8V3'/>"
      "<rect x='8' y='14' width='8' height='5'/></svg>");
   static inline const String OPEN_SVG = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
      "stroke-width='2' stroke-linecap='round' stroke-linejoin='round'>"
      "<path d='M3 7a2 2 0 0 1 2-2h4l2 2h8a2 2 0 0 1 2 2v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z'/></svg>");
   static inline const String CODE_SVG = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
      "stroke-width='2' stroke-linecap='round' stroke-linejoin='round'>"
      "<path d='M9 7l-5 5 5 5'/><path d='M15 7l5 5-5 5'/></svg>");
   // The logo is in colour, with art for each theme.
   static inline const String LOGO_LIGHT_SVG = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'>"
      "<circle cx='12' cy='12' r='10' fill='#2a6fdb'/><circle cx='12' cy='12' r='4' fill='#ffffff'/></svg>");
   static inline const String LOGO_DARK_SVG = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'>"
      "<circle cx='12' cy='12' r='10' fill='#9fd0ff'/><circle cx='12' cy='12' r='4' fill='#1b1f2a'/></svg>");
   // A replacement for the toolkit's close cross: a ring with a cross in it.
   static inline const String CLOSE_SVG = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
      "stroke-width='2' stroke-linecap='round'><circle cx='12' cy='12' r='9'/><path d='M9 9l6 6M15 9l-6 6'/></svg>");

   /** The application's opener: a packaged application opens its files here; this one has them in memory. */
   static SafePointer<InputStream> openResource(String name) {
      const String text = name.equals("icons/save.svg"_s) ? SAVE_SVG :
                          name.equals("icons/open.svg"_s) ? OPEN_SVG :
                          name.equals("icons/code.svg"_s) ? CODE_SVG : String(null);

      if (text.isNull()) {
         return(SafePointer<InputStream>(null));   // not one of ours: drawn as nothing
      }
      return(SafePointer<InputStream>(SafePointer<ByteArrayInputStream>::create(text.getBytes())));
   }

   static SafePointer<Component> page(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setLayoutParameters(label->layoutParameters().withMargin(Insets(12.0_sd)));
      return(SafePointer<Component>(label));
   }
};
} // namespace com::example::ui::icons

SRISHTI_UI_MAIN(com::example::ui::icons::IconDemo)
