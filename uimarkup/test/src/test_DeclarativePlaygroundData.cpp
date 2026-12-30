// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundData.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's data views page: it fits its window, the log
 *              keeps its room, the table and the tree follow their models, and Reset puts it all back.
 */

#include "com/example/ui/declarative/DataController.hpp"
#include "com/example/ui/declarative/DataPage.hpp"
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
#include "com/srishticpp/ui/control/TableView.hpp"
#include "com/srishticpp/ui/control/TreeView.hpp"
#include "com/srishticpp/ui/control/UndoView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::DataController;
using com::example::ui::declarative::DataPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::TableView;
using com::srishticpp::ui::control::TreeView;
using com::srishticpp::ui::control::UndoView;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded data views page.
class DataCheck final {
public:
   DataCheck() = delete;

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
      return(MarkupLoader().loadDocument(DataPage::document(), "views/data.xml"_s, MarkupLoadOptions()));
   }

   static sbool logged(const SafePointer<DataController>& controller, const String& line) {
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

// Every event is a line of the log: one line or fifty, the views above it keep the room they had.
TEST(DeclarativePlaygroundDataTest, TheViewsKeepTheirRoomAsTheLogFills) {
   DataCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DataCheck::load();
      SafePointer<DataController> controller = Class::tryCast<DataController>(loaded.controller());

      DataPage::open(loaded);
      robot.settle();
      const SafePointer<Component> orders = SafePointer<Component>(loaded.lookup<TableView<String> >("orders"_s));
      const Rectangle before = DataCheck::inWindow(orders);
      const Rectangle room   = DataCheck::inWindow(controller->log()->parent());

      EXPECT_GT(before.height(), 100.0_sd);
      for (sint i = 0_si; i < 50_si; ++i) {
         controller->toggleReducedMotion();
         robot.settle();
         ASSERT_EQ(DataCheck::inWindow(orders), before);
      }
      EXPECT_GT(controller->log()->childCount(), 3_si);
      EXPECT_EQ(DataCheck::inWindow(controller->log()->parent()), room);
      const SafePointer<Component> newest = controller->log()->childAt(controller->log()->childCount() - 1_si);

      EXPECT_TRUE(Class::tryCast<Label>(newest)->text().startsWith("51."_s));
      EXPECT_LE(DataCheck::inWindow(newest).bottom(), DataCheck::inWindow(loaded.component()).bottom());
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundDataTest, ThePageFitsItsWindow) {
   DataCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DataCheck::load();

      DataPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      DataCheck::outside(loaded.component(), DataCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      loaded.window().close();
   }));
}

// Each change the history records is one more row in it: forty of them, the column view above keeps its room.
TEST(DeclarativePlaygroundDataTest, TheColumnViewKeepsItsRoomAsTheHistoryFills) {
   DataCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DataCheck::load();
      SafePointer<DataController> controller = Class::tryCast<DataController>(loaded.controller());
      const SafePointer<Component> browser   = loaded.lookup<Component>("browser"_s);
      const SafePointer<Component> history   = loaded.lookup<Component>("history"_s);

      ASSERT_FALSE(controller.isNull());
      DataPage::open(loaded);
      robot.settle();
      const Rectangle before = DataCheck::inWindow(browser);
      const Rectangle kept   = DataCheck::inWindow(history);

      EXPECT_GT(before.height(), 80.0_sd);
      for (sint i = 0_si; i < 40_si; ++i) {
         controller->edit();
         robot.settle();
         ASSERT_EQ(DataCheck::inWindow(browser), before);
         ASSERT_EQ(DataCheck::inWindow(history), kept);
      }
      loaded.window().close();
   }));
}

// Five hundred orders are five hundred more rows the orders table would like: the empty table below keeps its room.
TEST(DeclarativePlaygroundDataTest, TheEmptyTableKeepsItsRoomAsOrdersAreAdded) {
   DataCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DataCheck::load();
      SafePointer<DataController> controller = Class::tryCast<DataController>(loaded.controller());
      const SafePointer<Component> empty     = loaded.lookup<Component>("empty"_s);
      const SafePointer<Component> orders    = loaded.lookup<Component>("orders"_s);

      ASSERT_FALSE(controller.isNull());
      DataPage::open(loaded);
      robot.settle();
      const Rectangle before = DataCheck::inWindow(empty);
      const Rectangle held   = DataCheck::inWindow(orders);

      EXPECT_GT(before.height(), 40.0_sd);
      controller->fill();
      robot.settle();
      EXPECT_EQ(DataCheck::inWindow(empty), before);
      EXPECT_EQ(DataCheck::inWindow(orders), held);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundDataTest, TheViewsFollowTheirModelsAndResetPutsThemBack) {
   DataCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DataCheck::load();
      SafePointer<DataController>     controller = Class::tryCast<DataController>(loaded.controller());
      SafePointer<TableView<String> > orders     = loaded.lookup<TableView<String> >("orders"_s);
      SafePointer<TreeView<String> >  tree       = loaded.lookup<TreeView<String> >("tree"_s);
      SafePointer<UndoView>           history    = loaded.lookup<UndoView>("history"_s);

      ASSERT_FALSE(controller.isNull());
      DataPage::open(loaded);
      robot.settle();
      EXPECT_EQ(orders->model()->rowCount(), 4_si);
      controller->fill();
      robot.settle();
      EXPECT_EQ(orders->model()->rowCount(), 504_si);
      orders->scrollToCell(500_si, 0_si);
      robot.settle();
      controller->advance();
      robot.settle();
      EXPECT_EQ(orders->model()->get(0_si, 3_si), "Packed"_s);
      const sint folders = tree->model()->childCount(tree->model()->root());

      controller->addFolder();
      robot.settle();
      EXPECT_EQ(tree->model()->childCount(tree->model()->root()), folders + 1_si);
      controller->edit();
      robot.settle();
      EXPECT_TRUE(DataCheck::logged(controller, "History: a change recorded"_s));
      EXPECT_EQ(history->stack()->count(), 1_si);
      controller->reset();
      robot.settle();
      EXPECT_EQ(orders->model()->rowCount(), 4_si);
      EXPECT_EQ(orders->model()->get(0_si, 3_si), "New"_s);
      EXPECT_EQ(tree->model()->childCount(tree->model()->root()), folders);
      loaded.window().close();
   }));
}
