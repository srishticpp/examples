// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the theme, and what changes when it does.
//
// A theme is applied for the whole application: every control reads its
// colours, metrics and fonts from tokens, so switching mode or accent restyles
// the window without a single control being touched.
//
// The four modes are here, the seven accents are here, and under them the same
// handful of controls and a wall of the tokens themselves -- so what a mode
// actually changes is visible rather than described.
#include "com/example/ui/theming/DarkThemeParts.hpp"
#include "com/example/ui/theming/Swatch.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::theming {

/** @brief Switches theme mode and accent and shows what each changes. */
class DarkThemeDemo {
public:
   static void main(sunused const Array<String>& args) {
      DarkThemeParts parts;

      // Asked for before the first window is made, since that is where the
      // stored appearance is read. Without it the framework writes nothing,
      // and an application stores the choice itself through the appearance
      // listener. It is kept in this application's own configuration
      // directory, named by its identifier, so the identifier comes first.
      Application::setId("com.srishticpp.examples.darktheme"_s);
      Application::setAppearancePersistenceEnabled(true);
      parts.setShell(SafePointer<SrishtiWindow>::create("Theming"_s));
      parts.setSaid(note("The window opened in the appearance it was last left in, because "
                         "this demo calls Application::setAppearancePersistenceEnabled(true)"_s));
      parts.getShell()->setSubtitle("Modes, accents, and the tokens every control "
                                    "reads"_s);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(heading("Mode"_s)));
      body->addChild(modes(parts));
      body->addChild(SafePointer<Component>(heading("Accent"_s)));
      body->addChild(accents(parts));
      body->addChild(SafePointer<Component>(heading("What reads the theme"_s)));
      body->addChild(controls());
      body->addChild(SafePointer<Component>(heading("The tokens themselves"_s)));
      body->addChild(tokens());
      body->addChild(SafePointer<Component>(parts.getSaid()));
      parts.getShell()->setContent(SafePointer<Component>(body));
      parts.getShell()->setStatusText("The control in the strip does the same thing: "
                                      "one appearance for the whole application"_s);
      parts.getShell()->setCentredBounds(920.0_sd, 700.0_sd);
      parts.getShell()->open();
   }

private:
   /** @brief The four modes, each applied through the window's appearance. */
   static SafePointer<Component> modes(DarkThemeParts parts) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      row->addChild(mode(parts, "System"_s, ThemeMode::SYSTEM,
                         "follows the desktop"_s));
      row->addChild(mode(parts, "Light"_s, ThemeMode::LIGHT, "always light"_s));
      row->addChild(mode(parts, "Dark"_s, ThemeMode::DARK, "always dark"_s));
      row->addChild(mode(parts, "High contrast"_s, ThemeMode::HIGH_CONTRAST,
                         "for readers who need it"_s));
      return(SafePointer<Component>(row));
   }

   static SafePointer<Component> mode(DarkThemeParts parts, const String& caption,
                                      ThemeMode value, const String& says) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      (void)button->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([parts, value, caption, says](
                                                                           SafePointer<Event>) mutable {
            // Through the window rather than the manager: a Srishti window owns
            // the appearance, writes it down when asked to remember it, and
            // tells the manager itself.
            parts.getShell()->setAppearance(parts.getShell()->appearance().withMode(value));
            describe(parts, caption + " -- "_s + says);
         }));
      return(SafePointer<Component>(button));
   }

   /** @brief Every accent the palette carries, as the colour it is. */
   static SafePointer<Component> accents(DarkThemeParts parts) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      for (sint i = 0_si; i < AccentPalette::count(); ++i) {
         const Color         colour = AccentPalette::colorAt(i);
         const String        name   = AccentPalette::nameAt(i);
         SafePointer<Button> button = SafePointer<Button>::create(name);

         (void)button->addEventListener(EventType::ACTION,
                                        Function<void(SafePointer<Event>)>([parts, colour, name](
                                                                              SafePointer<Event>) mutable {
               parts.getShell()->setAppearance(parts.getShell()->appearance().withAccentColor(colour));
               describe(parts, "Accent: "_s + name);
            }));
         row->addChild(SafePointer<Component>(button));
      }
      return(SafePointer<Component>(row));
   }

   /** @brief A handful of controls, restyled by every press above. */
   static SafePointer<Component> controls() {
      SafePointer<Row>    row     = SafePointer<Row>::create(10.0_sd);
      SafePointer<Button> primary = SafePointer<Button>::create("Primary"_s);

      primary->setPrimary(true);
      row->addChild(SafePointer<Component>(primary));
      row->addChild(SafePointer<Component>(SafePointer<Button>::create("Ordinary"_s)));

      SafePointer<Switch> live = SafePointer<Switch>::create("Switch"_s);

      live->setSelected(true);
      row->addChild(SafePointer<Component>(live));

      SafePointer<CheckBox> check = SafePointer<CheckBox>::create("Check box"_s);

      check->setSelected(true);
      row->addChild(SafePointer<Component>(check));

      SafePointer<Chip> chip = SafePointer<Chip>::create("chip"_s);

      chip->setSelected(true);
      row->addChild(SafePointer<Component>(chip));
      row->addChild(SafePointer<Component>(SafePointer<TextField>::create("A field"_s)));
      row->addChild(SafePointer<Component>(SafePointer<ProgressBar>::create(0.0_sd, 100.0_sd,
                                                                            60.0_sd)));
      row->addChild(SafePointer<Component>(SafePointer<Spinner>::create()));
      return(SafePointer<Component>(row));
   }

   /** @brief The colour tokens a control actually reads. */
   static SafePointer<Component> tokens() {
      SafePointer<WrapLayout> wrap = SafePointer<WrapLayout>::create(12.0_sd, 6.0_sd);

      wrap->addChild(swatch(ThemeColorToken::SURFACE, "SURFACE"_s));
      wrap->addChild(swatch(ThemeColorToken::RAISED_SURFACE, "RAISED_SURFACE"_s));
      wrap->addChild(swatch(ThemeColorToken::HEADER_BACKGROUND, "HEADER_BACKGROUND"_s));
      wrap->addChild(swatch(ThemeColorToken::CONTROL_BACKGROUND, "CONTROL_BACKGROUND"_s));
      wrap->addChild(swatch(ThemeColorToken::MENU_BACKGROUND, "MENU_BACKGROUND"_s));
      wrap->addChild(swatch(ThemeColorToken::BORDER, "BORDER"_s));
      wrap->addChild(swatch(ThemeColorToken::SEPARATOR, "SEPARATOR"_s));
      wrap->addChild(swatch(ThemeColorToken::TEXT, "TEXT"_s));
      wrap->addChild(swatch(ThemeColorToken::SECONDARY_TEXT, "SECONDARY_TEXT"_s));
      wrap->addChild(swatch(ThemeColorToken::DISABLED_TEXT, "DISABLED_TEXT"_s));
      wrap->addChild(swatch(ThemeColorToken::ACCENT, "ACCENT"_s));
      wrap->addChild(swatch(ThemeColorToken::ON_ACCENT, "ON_ACCENT"_s));
      wrap->addChild(swatch(ThemeColorToken::INFO, "INFO"_s));
      wrap->addChild(swatch(ThemeColorToken::SUCCESS, "SUCCESS"_s));
      wrap->addChild(swatch(ThemeColorToken::WARNING, "WARNING"_s));
      wrap->addChild(swatch(ThemeColorToken::ERROR, "ERROR"_s));
      wrap->addChild(swatch(ThemeColorToken::FOCUS_BORDER, "FOCUS_BORDER"_s));
      wrap->addChild(swatch(ThemeColorToken::FIELD_FOCUS_BORDER, "FIELD_FOCUS_BORDER"_s));
      wrap->addChild(swatch(ThemeColorToken::TEXT_INPUT_BACKGROUND, "TEXT_INPUT_BACKGROUND"_s));
      wrap->addChild(swatch(ThemeColorToken::TEXT_SELECTION, "TEXT_SELECTION"_s));
      return(SafePointer<Component>(wrap));
   }

   static SafePointer<Component> swatch(ThemeColorToken token, const String& name) {
      return(SafePointer<Component>(SafePointer<Swatch>::create(token, name)));
   }

   static SafePointer<Label> heading(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setHeading(true);
      return(label);
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   static void describe(DarkThemeParts parts, const String& what) {
      parts.getSaid()->setText(what);
   }
};
} // namespace com::example::ui::theming

SRISHTI_UI_MAIN(com::example::ui::theming::DarkThemeDemo)
