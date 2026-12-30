// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_UiMarkupPlaygrounds.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests for the two markup playgrounds' layouts, opened on the headless backend: each shows
 *              its whole view at the size it opens at, keeps it in view at its minimum, and the bindings playground's
 *              controls hold still while its event log fills.
 */
#include "com/example/uimarkup/bindings/BindingsController.hpp"
#include "com/example/uimarkup/bindings/BindingsWindow.hpp"
#include "com/example/uimarkup/loader/PlaygroundWindow.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/cli/TestMain.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"

using namespace com::srishticpp::lang;
using com::example::uimarkup::bindings::BindingsController;
using com::example::uimarkup::bindings::BindingsWindow;
using com::example::uimarkup::loader::PlaygroundWindow;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;

namespace {
/// Layout checks over a loaded playground, in window coordinates.
class PlaygroundLayout final {
public:
   PlaygroundLayout() = delete;

   /// Runs @p test on the UI thread of a headless application.
   static void onUiThread(Function<void(UiRobot)> test) {
      UiTest::run(Function<SafePointer<Component>()>([]() {
            return(SafePointer<Component>(SafePointer<Column>::create()));
         }), test);
   }

   /// Where @p component is in its window.
   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Rectangle local  = component->bounds();
      const Point     origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), local.width(), local.height()));
   }

   /// Every visible component in the tree under @p root that does not lie inside @p area, one line each.
   static Array<String> outside(const SafePointer<Component>& root, const Rectangle& area) {
      DynamicArray<String> found;

      collect(root, area, found);
      return(found.releaseAsArray());
   }

   /// @p minimum, no larger than @p opened in either direction.
   static Size heldTo(const Size& minimum, const Rectangle& opened) {
      return(Size(Math::min(minimum.width(), opened.width()), Math::min(minimum.height(), opened.height())));
   }

   /// The text of a name longer than any window: what a reader typing at length leaves in the field.
   static String longName() {
      StringBuilder name;

      for (sint i = 0_si; i < 8_si; ++i) {
         name.append("Augusta Ada King "_s);
      }
      return(name.toString());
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
      SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            collect(child, area, found);
         }
      }
   }
};

LoadedUi loadBindings() {
   BindingsWindow::registerTypes();
   return(MarkupLoader().loadDocument(BindingsWindow::document(), "views/bindings.xml"_s, MarkupLoadOptions()));
}

LoadedUi loadPlayground() {
   return(MarkupLoader().loadDocument(PlaygroundWindow::document(), "views/playground.xml"_s, MarkupLoadOptions()));
}
} // namespace

TEST(BindingsPlaygroundTest, ItOpensAtItsOpeningSizeShowingItsLastRow) {
   PlaygroundLayout::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      // Where a shell asked for the opening size opens on this screen: fitted to it, as the playground's must be.
      SrishtiWindow reference("Reference"_s);

      reference.setCentredBounds(BindingsWindow::openingSize().width(), BindingsWindow::openingSize().height());
      Window referenceWindow   = reference.open();
      const Rectangle expected = referenceWindow.bounds();

      referenceWindow.close();
      const LoadedUi loaded = loadBindings();

      BindingsWindow::open(loaded);
      robot.settle();
      // The headless backend's text is smaller than a desktop's, so the view would fit even at the 800 by 600 the
      // window opened at before, where Linux cut its last row: the size it opens at is held here as well as the fit.
      EXPECT_EQ(loaded.window().bounds().width(), expected.width());
      EXPECT_EQ(loaded.window().bounds().height(), expected.height());
      const Rectangle content = PlaygroundLayout::inWindow(loaded.component());

      // The content area is the window's: what lies inside it is on screen.
      EXPECT_LE(content.bottom(), loaded.window().bounds().height());
      // The read-only field is the last row of the controls column; at 800 by 600 it was cut at the bottom.
      EXPECT_EQ(PlaygroundLayout::outside(loaded.component(), content), Array<String>());
      EXPECT_LE(PlaygroundLayout::inWindow(SafePointer<Component>(loaded.lookup<TextField>("status"_s))).bottom(),
                content.bottom());
      loaded.window().close();
   }));
}

TEST(BindingsPlaygroundTest, LongLogLinesLeaveTheControlsWhereTheyAre) {
   PlaygroundLayout::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = loadBindings();
      SafePointer<BindingsController> controller = Class::tryCast<BindingsController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      BindingsWindow::open(loaded);
      robot.settle();
      const SafePointer<Component> field = SafePointer<Component>(loaded.lookup<TextField>("nameField"_s));
      const Rectangle before             = PlaygroundLayout::inWindow(field);

      // Each writes a log line wider than the log column: when both columns grew, the split followed the longest.
      controller->takeOutNameLabel();
      controller->takeOutNameLabel();
      controller->putBackNameLabel();
      controller->writeBoundLabel();
      robot.settle();
      const Rectangle after = PlaygroundLayout::inWindow(field);

      EXPECT_EQ(after.x(), before.x());
      EXPECT_EQ(after.width(), before.width());
      EXPECT_EQ(PlaygroundLayout::outside(loaded.component(), PlaygroundLayout::inWindow(loaded.component())),
                Array<String>());
      loaded.window().close();
   }));
}

TEST(BindingsPlaygroundTest, ALongNameStaysInsideTheWindow) {
   PlaygroundLayout::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = loadBindings();
      SafePointer<BindingsController> controller = Class::tryCast<BindingsController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      BindingsWindow::open(loaded);
      robot.settle();
      Property<String> name = controller->nameProperty();

      // With a shrink weight of 0 the controls column never gave, and ran past the window's edge.
      name.set(PlaygroundLayout::longName());
      robot.settle();
      const Rectangle content = PlaygroundLayout::inWindow(loaded.component());

      EXPECT_LE(PlaygroundLayout::inWindow(SafePointer<Component>(loaded.lookup<TextField>("nameField"_s))).right(),
                content.right());
      EXPECT_LE(PlaygroundLayout::inWindow(SafePointer<Component>(loaded.lookup<Component>("greeting"_s))).right(),
                content.right());
      loaded.window().close();
   }));
}

TEST(BindingsPlaygroundTest, ItStopsAtItsMinimumWithItsWholeViewShown) {
   PlaygroundLayout::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = loadBindings();

      BindingsWindow::open(loaded);
      robot.settle();
      Window window = loaded.window();
      // The minimum, held to the size the window opened at where the screen made that smaller.
      const Size expected = PlaygroundLayout::heldTo(BindingsWindow::minimumSize(), window.bounds());

      EXPECT_EQ(window.minimumSize(), expected);
      window.setBounds(Rectangle(window.bounds().x(), window.bounds().y(), 300.0_sd, 300.0_sd));
      robot.settle();
      EXPECT_EQ(window.bounds().width(), expected.width());
      EXPECT_EQ(window.bounds().height(), expected.height());
      EXPECT_LE(PlaygroundLayout::inWindow(loaded.component()).bottom(), window.bounds().height());
      EXPECT_EQ(PlaygroundLayout::outside(loaded.component(), PlaygroundLayout::inWindow(loaded.component())),
                Array<String>());
      window.close();
   }));
}

TEST(MarkupPlaygroundTest, ItStopsAtItsMinimumWithItsWholeViewShown) {
   PlaygroundLayout::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = loadPlayground();

      PlaygroundWindow::open(loaded);
      robot.settle();
      Window window = loaded.window();
      // The minimum, held to the size the window opened at where the screen made that smaller.
      const Size expected = PlaygroundLayout::heldTo(PlaygroundWindow::minimumSize(), window.bounds());

      EXPECT_EQ(window.minimumSize(), expected);
      window.setBounds(Rectangle(window.bounds().x(), window.bounds().y(), 300.0_sd, 300.0_sd));
      robot.settle();
      EXPECT_EQ(window.bounds().width(), expected.width());
      EXPECT_EQ(window.bounds().height(), expected.height());
      EXPECT_LE(PlaygroundLayout::inWindow(loaded.component()).bottom(), window.bounds().height());
      EXPECT_EQ(PlaygroundLayout::outside(loaded.component(), PlaygroundLayout::inWindow(loaded.component())),
                Array<String>());
      window.close();
   }));
}

SRISHTI_TEST_MAIN()
