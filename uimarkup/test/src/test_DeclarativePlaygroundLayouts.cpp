// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundLayouts.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's layouts page holds together: every layout shown at the window's minimum,
 *              the form and split built from their children's constraints, the bar's switches and Reset.
 */

#include "com/example/ui/declarative/LayoutsController.hpp"
#include "com/example/ui/declarative/LayoutsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/layout/FormLayout.hpp"
#include "com/srishticpp/ui/layout/SplitLayout.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::LayoutsController;
using com::example::ui::declarative::LayoutsPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::layout::FormLayout;
using com::srishticpp::ui::layout::SplitLayout;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded layouts page, in window coordinates.
class LayoutsCheck final {
public:
   LayoutsCheck() = delete;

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
      return(MarkupLoader().loadDocument(LayoutsPage::document(), "views/layouts.xml"_s, MarkupLoadOptions()));
   }

   static SafePointer<LayoutsController> controllerOf(const LoadedUi& loaded) {
      return(Class::tryCast<LayoutsController>(loaded.controller()));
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

   /// The first button under @p root whose text is @p text.
   static SafePointer<Button> button(const SafePointer<Component>& root, const String& text) {
      const SafePointer<Button> found = Class::tryCast<Button>(root);

      if (!found.isNull() && found->text().equals(text)) {
         return(found);
      }
      const SafePointer<Container> container = Class::tryCast<Container>(root);

      if (!container.isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            const SafePointer<Button> inner = button(child, text);

            if (!inner.isNull()) {
               return(inner);
            }
         }
      }
      return(SafePointer<Button>(null));
   }

   /// The text of the event log's newest line.
   static String lastLogLine(const SafePointer<LayoutsController>& controller) {
      const Array<SafePointer<Component> > lines = controller->log()->children();

      return(lines.length() == 0_si ? String::EMPTY : Class::tryCast<Label>(lines[lines.length() - 1_si])->text());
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
};
} // namespace

TEST(DeclarativePlaygroundLayoutsTest, ItStopsAtItsMinimumWithEveryLayoutShown) {
   LayoutsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = LayoutsCheck::load();

      LayoutsPage::open(loaded);
      robot.settle();
      Window window       = loaded.window();
      const Size minimum  = LayoutsPage::minimumSize();
      const Size expected = Size(Math::min(minimum.width(), window.bounds().width()),
                                 Math::min(minimum.height(), window.bounds().height()));

      EXPECT_EQ(window.minimumSize(), expected);
      window.setBounds(Rectangle(window.bounds().x(), window.bounds().y(), 300.0_sd, 300.0_sd));
      robot.settle();
      EXPECT_EQ(LayoutsCheck::outside(loaded.component(), LayoutsCheck::inWindow(loaded.component())),
                Array<String>());
      window.close();
   }));
}

TEST(DeclarativePlaygroundLayoutsTest, TheFormAndSplitAreBuiltFromTheirChildrensConstraints) {
   LayoutsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = LayoutsCheck::load();

      LayoutsPage::open(loaded);
      robot.settle();
      const SafePointer<FormLayout> form   = loaded.lookup<FormLayout>("form"_s);
      const SafePointer<Button>     browse = LayoutsCheck::button(SafePointer<Component>(form), "Browse"_s);

      // A heading, three named fields (Browse after the key file's) and the spanning button row.
      EXPECT_EQ(form->rowCount(), 5_si);
      ASSERT_FALSE(browse.isNull());
      const SafePointer<Button> save = LayoutsCheck::button(SafePointer<Component>(form), "Save"_s);

      ASSERT_FALSE(save.isNull());
      // The spanning row is aligned to the form's end.
      EXPECT_NEAR(LayoutsCheck::inWindow(SafePointer<Component>(save)).right(),
                  LayoutsCheck::inWindow(SafePointer<Component>(form)).right(), 0.5_sd);
      // The vertical split opens with its log folded: the pane holds no height.
      const SafePointer<Button> logPane = LayoutsCheck::button(loaded.component(), "Log (opens folded)"_s);

      ASSERT_FALSE(logPane.isNull());
      EXPECT_DOUBLE_EQ(logPane->bounds().height(), 0.0_sd);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundLayoutsTest, TheBarActsOnTheLayoutsAndResetPutsEverythingBack) {
   LayoutsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = LayoutsCheck::load();
      SafePointer<LayoutsController> controller = LayoutsCheck::controllerOf(loaded);

      ASSERT_FALSE(controller.isNull());
      LayoutsPage::open(loaded);
      robot.settle();
      EXPECT_EQ(Application::styleSheets().length(), 1_si);
      const sint chips = controller->wrap()->childCount();

      controller->addChip();
      controller->addChip();
      EXPECT_EQ(controller->wrap()->childCount(), chips + 2_si);
      controller->toggleDirection();
      EXPECT_TRUE(controller->layouts()->isRightToLeft());
      controller->toggleEnabled();
      EXPECT_FALSE(controller->wrap()->isEnabledInTree());
      controller->toggleStyleSheet();
      EXPECT_EQ(Application::styleSheets().length(), 0_si);
      controller->nextTheme();
      EXPECT_TRUE(ThemeManager::hasOverride());
      // The reader's rearrangements, made here as the split makes them: the log pane unfolded, the files pane widened.
      SafePointer<Button> logPane = LayoutsCheck::button(loaded.component(), "Log (opens folded)"_s);
      SafePointer<Button> files   = LayoutsCheck::button(loaded.component(), "Files (1)"_s);

      logPane->setLayoutParameters(logPane->layoutParameters().withSplitCollapsed(false));
      files->setLayoutParameters(files->layoutParameters().withSplitWeight(5.0_sd));
      robot.settle();
      EXPECT_GT(logPane->bounds().height(), 0.0_sd);

      controller->reset();
      robot.settle();
      EXPECT_EQ(controller->wrap()->childCount(), chips);
      EXPECT_FALSE(controller->layouts()->isRightToLeft());
      EXPECT_TRUE(controller->wrap()->isEnabledInTree());
      EXPECT_EQ(Application::styleSheets().length(), 1_si);
      EXPECT_FALSE(ThemeManager::hasOverride());
      EXPECT_EQ(LayoutsCheck::lastLogLine(controller), "1. Reset"_s);
      // The splits as the document opened them.
      EXPECT_TRUE(logPane->layoutParameters().isSplitCollapsed());
      EXPECT_DOUBLE_EQ(logPane->bounds().height(), 0.0_sd);
      EXPECT_DOUBLE_EQ(files->layoutParameters().splitWeight(), 1.0_sd);
      // A pane's action reaches the controller, which says where the layout put it. The robot drives its own window,
      // not the page's, so the button is fired as a press would fire it.
      LayoutsCheck::button(loaded.component(), "Editor (3)"_s)->fire();
      robot.settle();
      EXPECT_TRUE(LayoutsCheck::lastLogLine(controller).startsWith("2. Button \"Editor (3)\" at "_s))
         << LayoutsCheck::lastLogLine(controller);
      loaded.window().close();
   }));
}

// The page takes its style sheet back as its window closes, rather than leaving it on whatever the application shows
// next. (The split's onValueChanged handler is resolved when the page loads, which refuses a handler it cannot call.)
TEST(DeclarativePlaygroundLayoutsTest, ClosingTakesTheSheetBack) {
   LayoutsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = LayoutsCheck::load();
      SafePointer<LayoutsController> controller = LayoutsCheck::controllerOf(loaded);

      LayoutsPage::open(loaded);
      robot.settle();
      EXPECT_EQ(Application::styleSheets().length(), 1_si);
      controller->closing();
      EXPECT_EQ(Application::styleSheets().length(), 0_si);
      controller->closing();   // twice is once
      EXPECT_EQ(Application::styleSheets().length(), 0_si);
      loaded.window().close();
   }));
}
