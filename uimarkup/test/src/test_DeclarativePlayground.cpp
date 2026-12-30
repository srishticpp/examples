// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlayground.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests for the declarative playground's button-family page, opened on the headless backend:
 *              its whole matrix shows at its minimum size, its bar's switches act on the matrix, its bound controls
 *              follow one property, the copy button asks its controller, and Reset puts everything back.
 */
#include "com/example/ui/declarative/ButtonFamilyController.hpp"
#include "com/example/ui/declarative/ButtonFamilyPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/CheckBox.hpp"
#include "com/srishticpp/ui/control/Chip.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/CopyButton.hpp"
#include "com/srishticpp/ui/control/Switch.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/PseudoState.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::ButtonFamilyController;
using com::example::ui::declarative::ButtonFamilyPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::CheckBox;
using com::srishticpp::ui::control::Chip;
using com::srishticpp::ui::control::CopyButton;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::Switch;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::PseudoState;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded page, in window coordinates.
class FamilyPage final {
public:
   FamilyPage() = delete;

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
      return(MarkupLoader().loadDocument(ButtonFamilyPage::document(), "views/button-family.xml"_s,
                                         MarkupLoadOptions()));
   }

   static SafePointer<ButtonFamilyController> controllerOf(const LoadedUi& loaded) {
      return(Class::tryCast<ButtonFamilyController>(loaded.controller()));
   }

   /// Where @p component is in its window.
   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Rectangle local  = component->bounds();
      const Point     origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), local.width(), local.height()));
   }

   /// Every visible component under @p root that does not lie inside @p area, one line each.
   static Array<String> outside(const SafePointer<Component>& root, const Rectangle& area) {
      DynamicArray<String> found;

      collect(root, area, found);
      return(found.releaseAsArray());
   }

   /// The text of the event log's newest line.
   static String lastLogLine(const SafePointer<ButtonFamilyController>& controller) {
      const Array<SafePointer<Component> > lines = controller->log()->children();

      return(lines.length() == 0_si ? String::EMPTY : Class::tryCast<Label>(lines[lines.length() - 1_si])->text());
   }

   /// Every chip in the matrix, in tree order.
   static Array<SafePointer<Chip> > chips(const SafePointer<Component>& root) {
      DynamicArray<SafePointer<Chip> > found;

      chipsUnder(root, found);
      return(found.releaseAsArray());
   }

private:
   static void collect(const SafePointer<Component>& component, const Rectangle& area, DynamicArray<String>& found) {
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
            collect(child, area, found);
         }
      }
   }

   static void chipsUnder(const SafePointer<Component>& component, DynamicArray<SafePointer<Chip> >& found) {
      const SafePointer<Chip> chip = Class::tryCast<Chip>(component);

      if (!chip.isNull()) {
         found.add(chip);
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            chipsUnder(child, found);
         }
      }
   }
};
} // namespace

TEST(DeclarativePlaygroundTest, ItStopsAtItsMinimumWithItsWholeMatrixShown) {
   FamilyPage::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FamilyPage::load();

      ButtonFamilyPage::open(loaded);
      robot.settle();
      Window window       = loaded.window();
      const Size minimum  = ButtonFamilyPage::minimumSize();
      const Size expected = Size(Math::min(minimum.width(), window.bounds().width()),
                                 Math::min(minimum.height(), window.bounds().height()));

      EXPECT_EQ(window.minimumSize(), expected);
      window.setBounds(Rectangle(window.bounds().x(), window.bounds().y(), 300.0_sd, 300.0_sd));
      robot.settle();
      EXPECT_EQ(FamilyPage::outside(loaded.component(), FamilyPage::inWindow(loaded.component())), Array<String>());
      window.close();
   }));
}

TEST(DeclarativePlaygroundTest, TheBarActsOnTheMatrixAndResetPutsEverythingBack) {
   FamilyPage::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FamilyPage::load();
      SafePointer<ButtonFamilyController> controller = FamilyPage::controllerOf(loaded);

      ASSERT_FALSE(controller.isNull());
      ButtonFamilyPage::open(loaded);
      robot.settle();
      // The page installs its sheet at load, so the Styled column is styled from the first paint.
      EXPECT_EQ(Application::styleSheets().length(), 1_si);
      Array<SafePointer<Chip> > chips = FamilyPage::chips(SafePointer<Component>(controller->matrix()));

      ASSERT_GE(chips.length(), 2_si);
      const sbool firstWasOn = chips[0_si]->isSelected();

      chips[0_si]->setSelected(!firstWasOn);
      controller->toggleDirection();
      EXPECT_TRUE(controller->matrix()->isRightToLeft());
      controller->toggleEnabled();
      EXPECT_FALSE(chips[1_si]->isEnabledInTree());
      controller->toggleStyleSheet();
      EXPECT_EQ(Application::styleSheets().length(), 0_si);
      controller->nextTheme();
      EXPECT_TRUE(ThemeManager::hasOverride());
      robot.settle();

      controller->reset();
      robot.settle();
      EXPECT_EQ(chips[0_si]->isSelected(), firstWasOn);
      EXPECT_FALSE(controller->matrix()->isRightToLeft());
      EXPECT_TRUE(chips[1_si]->isEnabledInTree());
      EXPECT_EQ(Application::styleSheets().length(), 1_si);
      EXPECT_FALSE(ThemeManager::hasOverride());
      EXPECT_EQ(FamilyPage::lastLogLine(controller), "1. Reset"_s);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundTest, ThreeControlsFollowOneProperty) {
   FamilyPage::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FamilyPage::load();
      SafePointer<ButtonFamilyController> controller = FamilyPage::controllerOf(loaded);
      SafePointer<Switch>                 two        = loaded.lookup<Switch>("wifiSwitch"_s);
      SafePointer<CheckBox>               check      = loaded.lookup<CheckBox>("wifiCheck"_s);
      SafePointer<Switch>                 shown      = loaded.lookup<Switch>("wifiReadOnly"_s);

      ButtonFamilyPage::open(loaded);
      robot.settle();
      EXPECT_TRUE(two->isSelected());
      EXPECT_TRUE(check->isSelected());
      EXPECT_TRUE(shown->hasPseudoState(PseudoState::READ_ONLY));
      // Two ways: the reader's change reaches the property, and from there the other two.
      check->setSelected(false);
      EXPECT_FALSE(controller->wifiProperty().get());
      EXPECT_FALSE(two->isSelected());
      EXPECT_FALSE(shown->isSelected());
      controller->flipWifi();
      EXPECT_TRUE(two->isSelected());
      EXPECT_TRUE(check->isSelected());
      EXPECT_TRUE(shown->isSelected());
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundTest, TheSuppliedCopyButtonAsksItsController) {
   FamilyPage::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FamilyPage::load();
      SafePointer<ButtonFamilyController> controller = FamilyPage::controllerOf(loaded);
      SafePointer<CopyButton>             supplied   = loaded.lookup<CopyButton>("supplied"_s);

      ButtonFamilyPage::open(loaded);
      robot.settle();
      (void)supplied->copy();
      // The supplier runs at the press whether or not the headless clipboard keeps the text.
      sbool asked = false;

      for (const SafePointer<Component>& line : controller->log()->children()) {
         asked = asked || Class::tryCast<Label>(line)->text().contains("contentSupplier #currentKey"_s);
      }
      EXPECT_TRUE(asked);
      loaded.window().close();
   }));
}
