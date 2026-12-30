// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundFeedback.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's status and notices pages hold together: every control inside the
 *              window, the bound controls following the controller's values, and Reset.
 */

#include "com/example/ui/declarative/FeedbackController.hpp"
#include "com/example/ui/declarative/FeedbackPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Avatar.hpp"
#include "com/srishticpp/ui/control/Badge.hpp"
#include "com/srishticpp/ui/control/Banner.hpp"
#include "com/srishticpp/ui/control/EmptyState.hpp"
#include "com/srishticpp/ui/control/LcdNumber.hpp"
#include "com/srishticpp/ui/control/ProgressBar.hpp"
#include "com/srishticpp/ui/control/SkeletonLoader.hpp"
#include "com/srishticpp/ui/control/Spinner.hpp"
#include "com/srishticpp/ui/control/Toast.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::FeedbackController;
using com::example::ui::declarative::FeedbackPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Avatar;
using com::srishticpp::ui::control::Badge;
using com::srishticpp::ui::control::Banner;
using com::srishticpp::ui::control::EmptyState;
using com::srishticpp::ui::control::LcdNumber;
using com::srishticpp::ui::control::ProgressBar;
using com::srishticpp::ui::control::SkeletonLoader;
using com::srishticpp::ui::control::Spinner;
using com::srishticpp::ui::control::Toast;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded feedback pages.
class FeedbackCheck final {
public:
   FeedbackCheck() = delete;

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

   static LoadedUi load(const String& document = FeedbackPage::document()) {
      return(MarkupLoader().loadDocument(document, "views/feedback.xml"_s, MarkupLoadOptions()));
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

TEST(DeclarativePlaygroundFeedbackTest, EveryControlOfTheStatusPageIsShownInsideTheWindow) {
   FeedbackCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FeedbackCheck::load();

      FeedbackPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      // The headless screen is a laptop's, 1280 by 700 to work in: the window is fitted to it, and so is the page.
      FeedbackCheck::outside(loaded.component(), FeedbackCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(FeedbackCheck::all<Avatar>(loaded.component()).length(), 5_si);
      EXPECT_EQ(FeedbackCheck::all<Badge>(loaded.component()).length(), 5_si);
      EXPECT_EQ(FeedbackCheck::all<ProgressBar>(loaded.component()).length(), 10_si);
      EXPECT_EQ(FeedbackCheck::all<LcdNumber>(loaded.component()).length(), 5_si);
      EXPECT_EQ(FeedbackCheck::all<Spinner>(loaded.component()).length(), 5_si);
      EXPECT_EQ(FeedbackCheck::all<SkeletonLoader>(loaded.component()).length(), 5_si);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundFeedbackTest, EveryControlOfTheNoticesPageIsShownInsideTheWindow) {
   FeedbackCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FeedbackCheck::load(FeedbackPage::noticesDocument());

      FeedbackPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      FeedbackCheck::outside(loaded.component(), FeedbackCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(FeedbackCheck::all<Banner>(loaded.component()).length(), 5_si);
      EXPECT_EQ(FeedbackCheck::all<Toast>(loaded.component()).length(), 5_si);
      EXPECT_EQ(FeedbackCheck::all<EmptyState>(loaded.component()).length(), 5_si);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundFeedbackTest, TheBoundControlsFollowTheControllerAndResetPutsThemBack) {
   FeedbackCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FeedbackCheck::load();
      SafePointer<FeedbackController> controller = Class::tryCast<FeedbackController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      FeedbackPage::open(loaded);
      robot.settle();
      Array<SafePointer<ProgressBar> >          bars      = FeedbackCheck::all<ProgressBar>(loaded.component());
      const Array<SafePointer<LcdNumber> >      displays  = FeedbackCheck::all<LcdNumber>(loaded.component());
      const Array<SafePointer<Spinner> >        spinners  = FeedbackCheck::all<Spinner>(loaded.component());
      const Array<SafePointer<SkeletonLoader> > skeletons = FeedbackCheck::all<SkeletonLoader>(loaded.component());

      EXPECT_EQ(bars[1_si]->value(), 40.0_sd);
      EXPECT_TRUE(bars[6_si]->isIndeterminate());
      EXPECT_EQ(displays[1_si]->text(), "26"_s);
      EXPECT_TRUE(spinners[1_si]->isSpinning());
      EXPECT_TRUE(skeletons[1_si]->isLoading());
      bars[0_si]->setValue(90.0_sd);
      controller->changeValues();
      EXPECT_EQ(bars[1_si]->value(), 55.0_sd);
      EXPECT_FALSE(bars[6_si]->isIndeterminate());
      EXPECT_EQ(displays[1_si]->text(), "27"_s);
      EXPECT_FALSE(spinners[1_si]->isSpinning());
      EXPECT_FALSE(skeletons[1_si]->isLoading());
      controller->reset();
      robot.settle();
      EXPECT_EQ(bars[0_si]->value(), 25.0_sd);
      EXPECT_EQ(bars[1_si]->value(), 40.0_sd);
      EXPECT_EQ(displays[1_si]->text(), "26"_s);
      EXPECT_TRUE(spinners[1_si]->isSpinning());
      controller->closing();
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundFeedbackTest, TheNoticesShownFromTheSourceFollowItAndADismissedBannerComesBack) {
   FeedbackCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = FeedbackCheck::load(FeedbackPage::noticesDocument());
      SafePointer<FeedbackController> controller = Class::tryCast<FeedbackController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      FeedbackPage::open(loaded);
      robot.settle();
      Array<SafePointer<Banner> >           banners = FeedbackCheck::all<Banner>(loaded.component());
      const Array<SafePointer<Toast> >      toasts  = FeedbackCheck::all<Toast>(loaded.component());
      const Array<SafePointer<EmptyState> > empties = FeedbackCheck::all<EmptyState>(loaded.component());

      EXPECT_TRUE(banners[1_si]->isVisible());
      EXPECT_TRUE(toasts[1_si]->isVisible());
      EXPECT_TRUE(empties[1_si]->isVisible());
      banners[0_si]->setVisible(false);   // what its close mark does
      EXPECT_FALSE(banners[0_si]->isVisible());
      controller->changeValues();
      EXPECT_FALSE(banners[1_si]->isVisible());
      EXPECT_FALSE(toasts[1_si]->isVisible());
      EXPECT_FALSE(empties[1_si]->isVisible());
      controller->reset();
      robot.settle();
      EXPECT_TRUE(banners[0_si]->isVisible());
      EXPECT_TRUE(banners[1_si]->isVisible());
      controller->closing();
      loaded.window().close();
   }));
}
