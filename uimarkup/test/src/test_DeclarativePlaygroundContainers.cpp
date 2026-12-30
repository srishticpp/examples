// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundContainers.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's containers and surfaces pages hold together: every container inside the
 *              window, the bound containers following the controller's values, and Reset.
 */

#include "com/example/ui/declarative/ContainersController.hpp"
#include "com/example/ui/declarative/ContainersPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Accordion.hpp"
#include "com/srishticpp/ui/control/Card.hpp"
#include "com/srishticpp/ui/control/Drawer.hpp"
#include "com/srishticpp/ui/control/ExpansionPanel.hpp"
#include "com/srishticpp/ui/control/GroupBox.hpp"
#include "com/srishticpp/ui/control/ResizeHandle.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/control/SelectionScope.hpp"
#include "com/srishticpp/ui/control/SplitView.hpp"
#include "com/srishticpp/ui/control/StatusBar.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::ContainersController;
using com::example::ui::declarative::ContainersPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Accordion;
using com::srishticpp::ui::control::Card;
using com::srishticpp::ui::control::Drawer;
using com::srishticpp::ui::control::ExpansionPanel;
using com::srishticpp::ui::control::GroupBox;
using com::srishticpp::ui::control::ResizeHandle;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::control::SelectionScope;
using com::srishticpp::ui::control::SplitView;
using com::srishticpp::ui::control::StatusBar;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded containers pages.
class ContainersCheck final {
public:
   ContainersCheck() = delete;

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

   static LoadedUi load(const String& document = ContainersPage::document()) {
      return(MarkupLoader().loadDocument(document, "views/containers.xml"_s, MarkupLoadOptions()));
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
         return;   // a container's own parts are not the page's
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

TEST(DeclarativePlaygroundContainersTest, EveryContainerOfTheFirstPageIsShownInsideTheWindow) {
   ContainersCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ContainersCheck::load();

      ContainersPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      // The headless screen is a laptop's, 1280 by 700 to work in: the window is fitted to it, and so is the page.
      ContainersCheck::outside(loaded.component(), ContainersCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(ContainersCheck::all<SplitView>(loaded.component()).length(), 6_si);
      EXPECT_EQ(ContainersCheck::all<Accordion>(loaded.component()).length(), 6_si);
      EXPECT_EQ(ContainersCheck::all<GroupBox>(loaded.component()).length(), 6_si);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundContainersTest, EveryContainerOfTheSurfacesPageIsShownInsideTheWindow) {
   ContainersCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ContainersCheck::load(ContainersPage::surfacesDocument());

      ContainersPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      ContainersCheck::outside(loaded.component(), ContainersCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      for (const sint count : Array<sint>::of(ContainersCheck::all<Card>(loaded.component()).length(),
                                              ContainersCheck::all<Drawer>(loaded.component()).length(),
                                              ContainersCheck::all<ScrollView>(loaded.component()).length(),
                                              ContainersCheck::all<SelectionScope>(loaded.component()).length(),
                                              ContainersCheck::all<StatusBar>(loaded.component()).length(),
                                              ContainersCheck::all<ResizeHandle>(loaded.component()).length())) {
         EXPECT_EQ(count, 6_si);
      }
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundContainersTest, EveryLabelOfBothPagesReadsInFull) {
   // A grid over its width shrinks every column in proportion, and a label given less than it asks for ends in an
   // ellipsis: the first column's heading read "Contai..." at the headless screen's 1280 by 700.
   ContainersCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      for (const String& document : Array<String>::of(ContainersPage::document(),
                                                      ContainersPage::surfacesDocument())) {
         const LoadedUi loaded = ContainersCheck::load(document);

         ContainersPage::open(loaded);
         robot.settle();
         DynamicArray<String> cut;

         for (const SafePointer<Label>& label : ContainersCheck::all<Label>(loaded.component())) {
            if (label->isVisible() && label->bounds().width() + 0.5_sd < label->desiredSize().width()) {
               cut.add(String::format("\"{}\" given {} of {}"_s, label->text(), label->bounds().width(),
                                      label->desiredSize().width()));
            }
         }
         EXPECT_EQ(String::join(", "_s, cut.releaseAsArray()), String::EMPTY);
         loaded.window().close();
      }
   }));
}

TEST(DeclarativePlaygroundContainersTest, TheBoundContainersFollowTheControllerAndResetPutsThemBack) {
   ContainersCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ContainersCheck::load();
      SafePointer<ContainersController> controller = Class::tryCast<ContainersController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      ContainersPage::open(loaded);
      robot.settle();
      const Array<SafePointer<SplitView> > splits      = ContainersCheck::all<SplitView>(loaded.component());
      const Array<SafePointer<Accordion> > accordions  = ContainersCheck::all<Accordion>(loaded.component());
      const Array<SafePointer<GroupBox> >  groups      = ContainersCheck::all<GroupBox>(loaded.component());
      const Array<SafePointer<ExpansionPanel> > panels = ContainersCheck::all<ExpansionPanel>(loaded.component());

      EXPECT_TRUE(splits[3_si]->isReadOnly());
      EXPECT_EQ(panels[3_si]->title(), "Details"_s);   // the one-way column's titles are the controller's
      EXPECT_EQ(groups[3_si]->title(), "Proxy"_s);
      EXPECT_EQ(accordions[1_si]->expandedIndex(), 1_si);
      EXPECT_EQ(accordions[3_si]->expandedIndex(), 1_si);
      EXPECT_FALSE(groups[1_si]->isChecked());
      controller->changeValues();
      EXPECT_EQ(splits[1_si]->paneWeight(0_si), 3.0_sd);
      EXPECT_EQ(splits[3_si]->paneWeight(0_si), 3.0_sd);
      EXPECT_EQ(accordions[1_si]->expandedIndex(), 0_si);
      EXPECT_EQ(accordions[3_si]->expandedIndex(), 0_si);
      EXPECT_TRUE(groups[1_si]->isChecked());
      EXPECT_TRUE(groups[3_si]->isChecked());
      EXPECT_EQ(panels[3_si]->title(), "Summary"_s);
      EXPECT_EQ(groups[3_si]->title(), "Gateway"_s);
      EXPECT_EQ(panels[2_si]->title(), "Details"_s);   // an unbound title stays as the document gave it
      controller->reset();
      robot.settle();
      EXPECT_EQ(panels[3_si]->title(), "Details"_s);
      EXPECT_EQ(groups[3_si]->title(), "Proxy"_s);
      EXPECT_EQ(splits[1_si]->paneWeight(0_si), splits[1_si]->paneWeight(1_si));
      EXPECT_EQ(accordions[1_si]->expandedIndex(), 1_si);
      EXPECT_FALSE(groups[1_si]->isChecked());
      controller->closing();
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundContainersTest, TheBoundCardTitleFollowsTheControllerAndResetPutsItBack) {
   ContainersCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ContainersCheck::load(ContainersPage::surfacesDocument());
      SafePointer<ContainersController> controller = Class::tryCast<ContainersController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      ContainersPage::open(loaded);
      robot.settle();
      Array<SafePointer<Card> > cards = ContainersCheck::all<Card>(loaded.component());   // not const: one is set

      EXPECT_EQ(cards[3_si]->title(), "Clipped"_s);
      EXPECT_THROW((void)cards[3_si]->setTitle("Mine"_s), IllegalStateException);
      controller->changeValues();
      EXPECT_EQ(cards[3_si]->title(), "Trimmed"_s);
      EXPECT_EQ(cards[0_si]->title(), "Source"_s);
      controller->reset();
      robot.settle();
      EXPECT_EQ(cards[3_si]->title(), "Clipped"_s);
      controller->closing();
      loaded.window().close();
   }));
}
