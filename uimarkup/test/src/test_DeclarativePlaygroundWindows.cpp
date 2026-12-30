// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundWindows.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's windows page: it fits its window, every dialog the
 *              bar shows completes into the event log, the defined dialog is shown once, and the workspaces hold what
 *              the page declares.
 */

#include "com/example/ui/declarative/WindowsController.hpp"
#include "com/example/ui/declarative/WindowsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/ColorDialog.hpp"
#include "com/srishticpp/ui/control/Dialog.hpp"
#include "com/srishticpp/ui/control/DockWorkspace.hpp"
#include "com/srishticpp/ui/control/InputDialog.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/MdiArea.hpp"
#include "com/srishticpp/ui/control/MessageDialog.hpp"
#include "com/srishticpp/ui/control/Popover.hpp"
#include "com/srishticpp/ui/control/ProgressDialog.hpp"
#include "com/srishticpp/ui/control/Wizard.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::WindowsController;
using com::example::ui::declarative::WindowsPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::ColorDialog;
using com::srishticpp::ui::control::Dialog;
using com::srishticpp::ui::control::DockWorkspace;
using com::srishticpp::ui::control::InputDialog;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::MdiArea;
using com::srishticpp::ui::control::MessageDialog;
using com::srishticpp::ui::control::Popover;
using com::srishticpp::ui::control::ProgressDialog;
using com::srishticpp::ui::control::Wizard;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded windows page.
class WindowsCheck final {
public:
   WindowsCheck() = delete;

   /// Runs @p test on the UI thread of a headless application, and leaves the theme and style sheets as it found them.
   static void onUiThread(Function<void(UiRobot)> test) {
      UiTest::run(Function<SafePointer<Component>()>([]() {
            return(SafePointer<Component>(SafePointer<Column>::create()));
         }), Function<void(UiRobot)>([test](UiRobot robot) mutable {
            test.apply(robot);
            for (const StyleSheet& sheet : Application::styleSheets()) {
               (void)Application::removeStyleSheet(sheet);
            }
            ThemeManager::clearOverride();
         }));
   }

   static LoadedUi load() {
      return(MarkupLoader().loadDocument(WindowsPage::document(), "views/windows.xml"_s, MarkupLoadOptions()));
   }

   /// The event log's lines, oldest first.
   static Array<String> log(const SafePointer<WindowsController>& controller) {
      DynamicArray<String> lines;

      for (const SafePointer<Component>& child : controller->log()->children()) {
         const SafePointer<Label> label = Class::tryCast<Label>(child);

         if (!label.isNull()) {
            lines.add(label->text());
         }
      }
      return(lines.releaseAsArray());
   }

   static sbool logged(const SafePointer<WindowsController>& controller, const String& line) {
      for (const String& each : log(controller)) {
         if (each.contains(line)) {
            return(true);
         }
      }
      return(false);
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Rectangle local  = component->bounds();
      const Point     origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), local.width(), local.height()));
   }

   /// Every visible component under @p component that reaches outside @p area, named with where it is.
   static void outside(const SafePointer<Component>& component, const Rectangle& area, DynamicArray<String>& found) {
      if (!component->isVisible()) {
         return;
      }
      const Rectangle   at    = inWindow(component);
      constexpr sdouble slack = 0.5_sd;

      if (at.x() < area.x() - slack || at.y() < area.y() - slack || at.right() > area.right() + slack ||
          at.bottom() > area.bottom() + slack) {
         found.add(String::format("{} at {}"_s, component->getClass().getSimpleName(), at));
      }
      // A document window may be dragged past its area's edge, which clips it: the area is the page's, not its
      // windows'.
      if (!Class::tryCast<MdiArea>(component).isNull()) {
         return;
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }
};
} // namespace

TEST(DeclarativePlaygroundWindowsTest, ThePageFitsItsWindowAndHoldsWhatItDeclares) {
   WindowsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = WindowsCheck::load();

      WindowsPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      WindowsCheck::outside(loaded.component(), WindowsCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(loaded.lookup<MdiArea>("area"_s)->windowCount(), 2_si);
      EXPECT_EQ(loaded.lookup<DockWorkspace>("dock"_s)->panelCount(), 2_si);
      EXPECT_GT(loaded.lookup<MdiArea>("area"_s)->bounds().height(), 150.0_sd);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundWindowsTest, EveryDialogTheBarShowsCompletesIntoTheLog) {
   WindowsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = WindowsCheck::load();
      SafePointer<WindowsController> controller = Class::tryCast<WindowsController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      WindowsPage::open(loaded);
      robot.settle();
      controller->showMessage();
      robot.settle();
      LoadedUi shown = controller->lastShown();

      shown.root<SafePointer<MessageDialog> >()->cancel();   // as Escape in its window does
      robot.settle();
      EXPECT_TRUE(WindowsCheck::logged(controller, "Completed: cancel"_s));
      controller->showInput();
      robot.settle();
      shown = controller->lastShown();
      shown.root<SafePointer<InputDialog> >()->accept();
      robot.settle();
      EXPECT_TRUE(WindowsCheck::logged(controller, "Input: Dark"_s));
      controller->showDialog();
      robot.settle();
      shown = controller->lastShown();
      shown.root<SafePointer<Dialog> >()->complete("export"_s);
      robot.settle();
      EXPECT_TRUE(WindowsCheck::logged(controller, "Completed: export"_s));
      controller->showWizard();
      robot.settle();
      shown = controller->lastShown();
      EXPECT_TRUE(shown.root<SafePointer<Wizard> >()->next());
      robot.settle();
      EXPECT_TRUE(WindowsCheck::logged(controller, "Wizard page: 1"_s));
      shown.root<SafePointer<Wizard> >()->cancel();
      controller->showColor();
      robot.settle();
      shown = controller->lastShown();
      shown.root<SafePointer<ColorDialog> >()->cancel();
      robot.settle();
      EXPECT_TRUE(WindowsCheck::logged(controller, "Colour: cancelled"_s));
      controller->showProgress();
      robot.settle();
      shown = controller->lastShown();
      shown.root<SafePointer<ProgressDialog> >()->finish();
      robot.settle();
      controller->showDefined();
      robot.settle();
      EXPECT_TRUE(controller->confirm()->isShowing());
      controller->confirm()->cancel();
      robot.settle();
      controller->showDefined();   // a dialog is shown once
      EXPECT_TRUE(WindowsCheck::logged(controller, "Refused:"_s));
      controller->closing();
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundWindowsTest, ThePopUpShowsAtItsButtonAndResetHidesIt) {
   WindowsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = WindowsCheck::load();
      SafePointer<WindowsController> controller = Class::tryCast<WindowsController>(loaded.controller());

      WindowsPage::open(loaded);
      robot.settle();
      controller->showPopover();
      robot.settle();
      EXPECT_TRUE(controller->help()->isShowing());
      controller->help()->hide();   // as Escape in the window does
      robot.settle();
      EXPECT_FALSE(controller->help()->isShowing());
      EXPECT_TRUE(WindowsCheck::logged(controller, "Pop-up hidden"_s));
      controller->showPopover();
      robot.settle();
      controller->reset();   // which clears the log
      robot.settle();
      EXPECT_FALSE(controller->help()->isShowing());
      controller->closing();
      loaded.window().close();
   }));
}
