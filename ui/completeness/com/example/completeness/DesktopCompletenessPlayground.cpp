// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for the desktop completeness round -- chart types and axes, merged table cells, block
// selection in a tree, rubber-band selection, Miller columns, window kinds, an MDI area, the small controls,
// context help, drawing recorded and exported as SVG, a state machine, and a page that messages the application.
//
// Each tab exercises one group, and the log at the bottom names every event, so what a click, a drag or a key did
// is always visible. Nothing here needs a file or the network; "Export as SVG" writes one file to the temp folder.
#include "com/example/completeness/BrowserPane.hpp"
#include "com/example/completeness/ChartsPane.hpp"
#include "com/example/completeness/ColumnsPane.hpp"
#include "com/example/completeness/ControlsPane.hpp"
#include "com/example/completeness/PaneSupport.hpp"
#include "com/example/completeness/StatePane.hpp"
#include "com/example/completeness/TablesPane.hpp"
#include "com/example/completeness/WindowsPane.hpp"
#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::completeness {

/// The playground's entry point: builds the tabs and the log, and opens the window.
class DesktopCompletenessPlayground {
public:
   static void main(const Array<String>& args) {
      PlaygroundLog log;

      log.label()->setLayoutParameters(LayoutParameters().withMargin(Insets(8.0_sd, 16.0_sd, 8.0_sd, 16.0_sd)));
      SafePointer<Component> charts   = ChartsPane::make(log);
      const Array<Tab>       sections = Array<Tab>::of(
         Tab("charts"_s, "Charts"_s, charts),
         Tab("tables"_s, "Tables & trees"_s, TablesPane::make(log)),
         Tab("columns"_s, "Columns"_s, ColumnsPane::make(log)),
         Tab("windows"_s, "Windows"_s, WindowsPane::make(log)),
         Tab("controls"_s, "Controls"_s, ControlsPane::make(log, charts)),
         Tab("state"_s, "State machine"_s, StatePane::make(log)),
         Tab("browser"_s, "Browser"_s, BrowserPane::make(log)));
      SafePointer<TabView> tabs  = SafePointer<TabView>::create(sections);
      const Array<String>  named = Array<String>::of("charts"_s, "tables"_s, "columns"_s, "windows"_s, "controls"_s,
                                                     "state"_s, "browser"_s);

      const String first = args.length() > 0_si ? args[0_si] : String::EMPTY;

      for (sint i = 0_si; i < named.length(); ++i) {
         const sbool asked = first.equals(named[i]);

         if (asked) {
            tabs->selectTab(i);
         }
      }
      SafePointer<Switch> dark   = SafePointer<Switch>::create("Dark theme"_s);
      SafePointer<Row>    bottom = SafePointer<Row>::create(12.0_sd);

      (void)dark->addEventListener(EventType::VALUE_CHANGED, PaneSupport::onEvent(Function<void()>([dark]() mutable {
            theme::ThemeManager::setMode(dark->isSelected() ? theme::ThemeMode::DARK : theme::ThemeMode::LIGHT);
         })));
      bottom->addChild(PaneSupport::grown(SafePointer<Component>(log.label())));
      dark->setLayoutParameters(LayoutParameters().withMargin(Insets(4.0_sd, 16.0_sd, 4.0_sd, 8.0_sd)));
      bottom->addChild(SafePointer<Component>(dark));
      // Every pane read right to left: the column view's chevrons, a dialog's title strip, the tables' columns.
      SafePointer<Switch> mirrored = SafePointer<Switch>::create("Right to left"_s);

      auto onMirrored = Function<void()>([mirrored, log]() mutable {
            Application::setLayoutDirection(mirrored->isSelected() ? LayoutDirection::RIGHT_TO_LEFT :
                                            LayoutDirection::LEFT_TO_RIGHT);
            log.note(mirrored->isSelected() ? "Reading right to left"_s : "Reading left to right"_s);
         });

      (void)mirrored->addEventListener(EventType::VALUE_CHANGED, PaneSupport::onEvent(onMirrored));
      mirrored->setLayoutParameters(LayoutParameters().withMargin(Insets(4.0_sd, 8.0_sd, 4.0_sd, 8.0_sd)));
      bottom->addChild(SafePointer<Component>(mirrored));
      SafePointer<Column> frame = SafePointer<Column>::create(0.0_sd);

      tabs->setLayoutParameters(LayoutParameters().withGrow(1.0_sd).withMargin(Insets(12.0_sd)));
      frame->addChild(SafePointer<Component>(tabs));
      frame->addChild(SafePointer<Component>(bottom));
      // A session end hook where the platform has them: it lets the session end, and says so in the log first.
      if (Application::supportsSessionEndHooks()) {
         Application::setSessionEndReason("Saving the playground's notes"_s);
         (void)Application::addSessionEndHook(Function<sbool()>([log]() mutable {
               log.note("The session is ending"_s);
               return(true);
            }));
      }
      Rectangle           area    = Rectangle(0.0_sd, 0.0_sd, 1280.0_sd, 800.0_sd);
      const Array<Screen> screens = Application::screens();

      for (sint i = 0_si; i < screens.length(); ++i) {
         if (screens[i].isPrimary() || i == 0_si) {
            area = screens[i].workArea();
         }
      }
      const sdouble width  = Math::min(1240.0_sd, area.width() - 40.0_sd);
      const sdouble height = Math::min(820.0_sd, area.height() - 60.0_sd);

      Window::builder().title("Desktop completeness playground"_s)
      .bounds(Rectangle(area.x() + (area.width() - width) / 2.0_sd, area.y() + (area.height() - height) / 2.0_sd,
                        width, height))
      .content(SafePointer<Component>(frame)).build().show();
   }
};
} // namespace com::example::completeness

// SRISHTI_UI_MAIN written out, for the one call that has to come before Application::run(): the browser pane is said
// to be there before Linux chooses its window backend, where a page can be shown only on X11. The class's main runs
// inside run() and is too late for it.
int main(int argc, char *argv[]) {
   // The browser pane keeps its pages' data for the application, under its own identifier.
   Application::setId("com.srishticpp.examples.desktopcompleteness"_s);
   Application::setBrowserViewExpected(true);
   return(UiMain::launch(argc, argv, &com::example::completeness::DesktopCompletenessPlayground::main));
}
