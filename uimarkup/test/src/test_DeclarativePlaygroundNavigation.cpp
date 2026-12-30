// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundNavigation.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's navigation and tabs pages hold together: every control inside the
 *              window, the bound controls following the controller's values both ways, and Reset.
 */

#include "com/example/ui/declarative/NavigationController.hpp"
#include "com/example/ui/declarative/NavigationPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/accessibility/AccessibleAction.hpp"
#include "com/srishticpp/ui/control/Breadcrumb.hpp"
#include "com/srishticpp/ui/control/NavigationRail.hpp"
#include "com/srishticpp/ui/control/PageIndicator.hpp"
#include "com/srishticpp/ui/control/Pagination.hpp"
#include "com/srishticpp/ui/control/SwipeView.hpp"
#include "com/srishticpp/ui/control/TabView.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::NavigationController;
using com::example::ui::declarative::NavigationPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::accessibility::AccessibleAction;
using com::srishticpp::ui::control::Breadcrumb;
using com::srishticpp::ui::control::NavigationRail;
using com::srishticpp::ui::control::PageIndicator;
using com::srishticpp::ui::control::Pagination;
using com::srishticpp::ui::control::SwipeView;
using com::srishticpp::ui::control::TabView;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;
namespace {
/// Checks over the loaded navigation pages.
class NavigationCheck final {
public:
   NavigationCheck() = delete;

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

   static LoadedUi load(const String& document = NavigationPage::document()) {
      return(MarkupLoader().loadDocument(document, "views/navigation.xml"_s, MarkupLoadOptions()));
   }

   /// Every component of type T under @p root, in document order.
   template<typename T>
   static Array<SafePointer<T> > all(const SafePointer<Component>& root) {
      DynamicArray<SafePointer<T> > found;

      collect<T>(root, found);
      return(found.releaseAsArray());
   }

   /// Where @p component is in its window.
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
      const Rectangle at = inWindow(component);
      // Half a pixel: a layout that rounds to the pixel grid may land a hair past an edge it fits.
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

private:
   template<typename T>
   static void collect(const SafePointer<Component>& component, DynamicArray<SafePointer<T> >& found) {
      const SafePointer<T> match = Class::tryCast<T>(component);

      if (!match.isNull()) {
         found.add(match);
         return;   // a control's own parts are not the page's
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            collect<T>(child, found);
         }
      }
   }
};
} // namespace

TEST(DeclarativePlaygroundNavigationTest, EveryControlOfTheNavigationPageIsShownInsideTheWindow) {
   NavigationCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = NavigationCheck::load();

      NavigationPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      // The headless screen is a laptop's, 1280 by 700 to work in: the window is fitted to it, and so is the page.
      NavigationCheck::outside(loaded.component(), NavigationCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(NavigationCheck::all<Breadcrumb>(loaded.component()).length(), 6_si);
      EXPECT_EQ(NavigationCheck::all<Pagination>(loaded.component()).length(), 6_si);
      EXPECT_EQ(NavigationCheck::all<PageIndicator>(loaded.component()).length(), 6_si);
      EXPECT_EQ(NavigationCheck::all<NavigationRail>(loaded.component()).length(), 6_si);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundNavigationTest, EveryControlOfTheTabsPageIsShownInsideTheWindow) {
   NavigationCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = NavigationCheck::load(NavigationPage::tabsDocument());

      NavigationPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      NavigationCheck::outside(loaded.component(), NavigationCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(NavigationCheck::all<TabView>(loaded.component()).length(), 6_si);
      EXPECT_EQ(NavigationCheck::all<SwipeView>(loaded.component()).length(), 6_si);
      EXPECT_EQ(NavigationCheck::all<PageIndicator>(loaded.component()).length(), 6_si);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundNavigationTest, TheBoundControlsFollowTheControllerBothWaysAndResetPutsThemBack) {
   NavigationCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = NavigationCheck::load();
      SafePointer<NavigationController> controller = Class::tryCast<NavigationController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      NavigationPage::open(loaded);
      robot.settle();
      Array<SafePointer<Pagination> >     pagers = NavigationCheck::all<Pagination>(loaded.component());
      Array<SafePointer<PageIndicator> >  dots   = NavigationCheck::all<PageIndicator>(loaded.component());
      Array<SafePointer<NavigationRail> > rails  = NavigationCheck::all<NavigationRail>(loaded.component());

      EXPECT_EQ(pagers[1_si]->currentPage(), 1_si);
      EXPECT_EQ(pagers[2_si]->currentPage(), 1_si);
      EXPECT_EQ(dots[2_si]->currentIndex(), 1_si);
      EXPECT_EQ(rails[2_si]->selectedIndex(), 1_si);
      pagers[0_si]->setCurrentPage(2_si);
      controller->changeValues();
      EXPECT_EQ(pagers[2_si]->currentPage(), 2_si);
      EXPECT_EQ(dots[2_si]->currentIndex(), 2_si);
      EXPECT_EQ(rails[2_si]->selectedIndex(), 0_si);
      EXPECT_TRUE(rails[1_si]->isExpanded());
      pagers[1_si]->setCurrentPage(0_si);   // both ways: the source follows, and the one-way pager with it
      EXPECT_EQ(controller->pageProperty().get(), 0_si);
      EXPECT_EQ(pagers[2_si]->currentPage(), 0_si);
      controller->reset();
      robot.settle();
      EXPECT_EQ(pagers[0_si]->currentPage(), 0_si);
      EXPECT_EQ(pagers[2_si]->currentPage(), 1_si);
      EXPECT_FALSE(rails[1_si]->isExpanded());
      controller->closing();
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundNavigationTest, TheTabsAndPagesFollowTheControllerAndTheirIndicators) {
   NavigationCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = NavigationCheck::load(NavigationPage::tabsDocument());
      SafePointer<NavigationController> controller = Class::tryCast<NavigationController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      NavigationPage::open(loaded);
      robot.settle();
      Array<SafePointer<TabView> >       tabs  = NavigationCheck::all<TabView>(loaded.component());
      Array<SafePointer<SwipeView> >     pages = NavigationCheck::all<SwipeView>(loaded.component());
      Array<SafePointer<PageIndicator> > dots  = NavigationCheck::all<PageIndicator>(loaded.component());

      EXPECT_EQ(tabs[3_si]->selectedIndex(), 1_si);
      EXPECT_EQ(pages[3_si]->currentIndex(), 1_si);
      EXPECT_EQ(dots[3_si]->currentIndex(), 1_si);   // each follows its own view
      controller->changeValues();
      EXPECT_EQ(tabs[2_si]->selectedIndex(), 1_si);
      EXPECT_EQ(pages[2_si]->currentIndex(), 1_si);
      EXPECT_EQ(dots[2_si]->currentIndex(), 1_si);
      // The robot drives the test's own window, not the page's: the tab is picked as assistive technology picks it.
      (void)tabs[1_si]->tabHeaderAt(0_si)->performAccessibleAction(AccessibleAction::SELECT);
      EXPECT_EQ(controller->tabProperty().get(), 0_si);
      EXPECT_EQ(tabs[2_si]->selectedIndex(), 0_si);
      (void)tabs[2_si]->tabHeaderAt(1_si)->performAccessibleAction(AccessibleAction::SELECT);   // bound one way
      EXPECT_EQ(tabs[2_si]->selectedIndex(), 0_si);
      pages[0_si]->setCurrentIndexImmediately(2_si);
      controller->reset();
      robot.settle();
      EXPECT_EQ(pages[0_si]->currentIndex(), 0_si);
      EXPECT_EQ(tabs[2_si]->selectedIndex(), 0_si);
      controller->closing();
      loaded.window().close();
   }));
}
