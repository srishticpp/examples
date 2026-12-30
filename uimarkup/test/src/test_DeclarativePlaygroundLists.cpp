// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundLists.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's lists page: it fits its window, its rows show
 *              and follow their people, the list and the combo box share a choice, and Reset puts it all back.
 */

#include "com/example/ui/declarative/ListsController.hpp"
#include "com/example/ui/declarative/ListsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/CheckTreeView.hpp"
#include "com/srishticpp/ui/control/ComboBox.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/ListView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::Contact;
using com::example::ui::declarative::ListsController;
using com::example::ui::declarative::ListsPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::control::CheckTreeView;
using com::srishticpp::ui::control::ComboBox;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::ListView;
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
/// Checks over the loaded lists page.
class ListsCheck final {
public:
   ListsCheck() = delete;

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
      ListsPage::registerTypes();
      return(MarkupLoader().loadDocument(ListsPage::document(), "views/lists.xml"_s, MarkupLoadOptions()));
   }

   static sbool logged(const SafePointer<ListsController>& controller, const String& line) {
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

// Every event is a line of the log: one line or fifty, the lists above it keep the room they had.
TEST(DeclarativePlaygroundListsTest, TheListsKeepTheirRoomAsTheLogFills) {
   ListsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ListsCheck::load();
      SafePointer<ListsController> controller = Class::tryCast<ListsController>(loaded.controller());

      ListsPage::open(loaded);
      robot.settle();
      const SafePointer<Component> people = SafePointer<Component>(loaded.lookup<ListView<Contact> >("people"_s));
      const Rectangle before = ListsCheck::inWindow(people);
      const Rectangle room   = ListsCheck::inWindow(controller->log()->parent());

      EXPECT_GT(before.height(), 100.0_sd);
      for (sint i = 0_si; i < 50_si; ++i) {
         controller->toggleReducedMotion();
         robot.settle();
         ASSERT_EQ(ListsCheck::inWindow(people), before);
      }
      // As many lines as it has room for, the newest last and in view.
      EXPECT_GT(controller->log()->childCount(), 3_si);
      EXPECT_EQ(ListsCheck::inWindow(controller->log()->parent()), room);
      const SafePointer<Component> newest = controller->log()->childAt(controller->log()->childCount() - 1_si);

      EXPECT_TRUE(Class::tryCast<Label>(newest)->text().startsWith("51."_s));
      EXPECT_LE(ListsCheck::inWindow(newest).bottom(), ListsCheck::inWindow(loaded.component()).bottom());
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundListsTest, ThePageFitsItsWindow) {
   ListsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ListsCheck::load();

      ListsPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      ListsCheck::outside(loaded.component(), ListsCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundListsTest, TheListsFollowTheirModelAndShareAChoice) {
   ListsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ListsCheck::load();
      SafePointer<ListsController>    controller = Class::tryCast<ListsController>(loaded.controller());
      SafePointer<ListView<Contact> > people     = loaded.lookup<ListView<Contact> >("people"_s);
      SafePointer<ComboBox<Contact> > person     = loaded.lookup<ComboBox<Contact> >("person"_s);
      SafePointer<CheckTreeView>      parts      = loaded.lookup<CheckTreeView>("parts"_s);

      ASSERT_FALSE(controller.isNull());
      ListsPage::open(loaded);
      robot.settle();
      EXPECT_EQ(people->selectedIndex(), 1_si);
      people->setSelectedIndex(2_si);
      EXPECT_EQ(person->selectedItem().get().toString(), "Meera Iyer"_s);
      controller->remove();
      robot.settle();
      EXPECT_EQ(people->model()->size(), 3_si);
      controller->fill();
      robot.settle();
      people->scrollToIndex(400_si);
      robot.settle();
      parts->toggle("csv"_s);
      EXPECT_TRUE(ListsCheck::logged(controller, "Checked: json, csv, xml"_s));
      controller->reset();
      robot.settle();
      EXPECT_EQ(people->model()->size(), 4_si);
      EXPECT_EQ(people->selectedIndex(), 1_si);
      EXPECT_FALSE(parts->isChecked("csv"_s));
      loaded.window().close();
   }));
}
