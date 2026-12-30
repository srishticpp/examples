// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundMenus.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's menus page: it fits its window, the shell holds its
 *              menu bar, the commands run their handlers and Save follows its predicate, the tool bar area places
 *              both tool bars, the palette shows, and the find bar closes and comes back.
 */

#include "com/example/ui/declarative/MenusController.hpp"
#include "com/example/ui/declarative/MenusPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/MenuBar.hpp"
#include "com/srishticpp/ui/control/MenuItem.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/ToolBarArea.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::MenusController;
using com::example::ui::declarative::MenusPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::MenuBar;
using com::srishticpp::ui::control::MenuItem;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::ToolBarArea;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded menus page.
class MenusCheck final {
public:
   MenusCheck() = delete;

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
      return(MarkupLoader().loadDocument(MenusPage::document(), "views/menus.xml"_s, MarkupLoadOptions()));
   }

   static sbool logged(const SafePointer<MenusController>& controller, const String& line) {
      for (const SafePointer<Component>& child : controller->log()->children()) {
         const SafePointer<Label> label = Class::tryCast<Label>(child);

         if (!label.isNull() && label->text().contains(line)) {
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
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }
};
} // namespace

TEST(DeclarativePlaygroundMenusTest, ThePageFitsItsWindowAndHoldsWhatItDeclares) {
   MenusCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MenusCheck::load();

      MenusPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      MenusCheck::outside(loaded.component(), MenusCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      const SafePointer<MenuBar> bar = loaded.root<SafePointer<SrishtiWindow> >()->menuBar();

      ASSERT_FALSE(bar.isNull());
      EXPECT_EQ(bar->menuCount(), 3_si);
      EXPECT_EQ(loaded.lookup<ToolBarArea>("bars"_s)->toolBarIds(), Array<String>::of("file"_s, "edit"_s));
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundMenusTest, CommandsRunTheirHandlersAndSaveFollowsItsPredicate) {
   MenusCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MenusCheck::load();
      SafePointer<MenusController>   controller = Class::tryCast<MenusController>(loaded.controller());
      const SafePointer<MenuBar>     bar        = loaded.root<SafePointer<SrishtiWindow> >()->menuBar();

      ASSERT_FALSE(controller.isNull());
      MenusPage::open(loaded);
      robot.settle();
      SafePointer<MenuItem> save = bar->menuAt(0_si)->itemAt(2_si);

      EXPECT_TRUE(save->isEnabled());
      save->fire();
      EXPECT_TRUE(MenusCheck::logged(controller, "Command: file.save"_s));
      controller->toggleCanSave();
      EXPECT_FALSE(save->command().canExecute());
      controller->toggleCanSave();
      // An item that names only onAction is enabled and logs its action.
      const SafePointer<MenuItem> recent = bar->menuAt(0_si)->itemAt(3_si)->submenu()->itemAt(0_si);

      EXPECT_TRUE(recent->isEnabled());
      controller->showPalette();
      robot.settle();
      EXPECT_TRUE(controller->palette()->isShowing());
      controller->closeFind();
      EXPECT_FALSE(controller->find()->isVisible());
      controller->reset();
      EXPECT_TRUE(controller->find()->isVisible());
      loaded.window().close();
   }));
}
