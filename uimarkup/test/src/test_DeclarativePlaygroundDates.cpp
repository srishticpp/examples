// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundDates.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's dates and calendars pages hold together: every control inside the window,
 *              the bound controls following the controller's values, the bar's switches and Reset.
 */

#include "com/example/ui/declarative/DatesController.hpp"
#include "com/example/ui/declarative/DatesPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/CalendarView.hpp"
#include "com/srishticpp/ui/control/DateRangePicker.hpp"
#include "com/srishticpp/ui/control/DateTimePicker.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::DatesController;
using com::example::ui::declarative::DatesPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::CalendarView;
using com::srishticpp::ui::control::DateRange;
using com::srishticpp::ui::control::DateRangePicker;
using com::srishticpp::ui::control::DateTimePicker;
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
/// Checks over the loaded dates page.
class DatesCheck final {
public:
   DatesCheck() = delete;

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

   static LoadedUi load(const String& document = DatesPage::document()) {
      return(MarkupLoader().loadDocument(document, "views/dates.xml"_s, MarkupLoadOptions()));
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
         return;   // a picker's own parts are not the page's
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

TEST(DeclarativePlaygroundDatesTest, EveryPickerIsShownInsideTheWindow) {
   DatesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DatesCheck::load();

      DatesPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      // The headless screen is a laptop's, 1280 by 700 to work in: the window is fitted to it, and so is the page.
      DatesCheck::outside(loaded.component(), DatesCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      EXPECT_EQ(DatesCheck::all<DateTimePicker>(loaded.component()).length(), 18_si);
      EXPECT_EQ(DatesCheck::all<DateRangePicker>(loaded.component()).length(), 6_si);
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundDatesTest, EveryCalendarIsShownWholeInsideTheWindow) {
   DatesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DatesCheck::load(DatesPage::calendarDocument());

      DatesPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      DatesCheck::outside(loaded.component(), DatesCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      const Array<SafePointer<CalendarView> > months = DatesCheck::all<CalendarView>(loaded.component());

      EXPECT_EQ(months.length(), 5_si);
      for (const SafePointer<CalendarView>& month : months) {
         EXPECT_GT(month->bounds().width(), 200.0_sd) << month->bounds();   // a whole month, not a squeezed one
      }
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundDatesTest, TheBoundCalendarsFollowTheControllerAndResetPutsThemBack) {
   DatesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DatesCheck::load(DatesPage::calendarDocument());
      SafePointer<DatesController> controller = Class::tryCast<DatesController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      DatesPage::open(loaded);
      robot.settle();
      Array<SafePointer<CalendarView> > months = DatesCheck::all<CalendarView>(loaded.component());
      SafePointer<CalendarView> day            = months[1_si];
      SafePointer<CalendarView> range          = months[2_si];
      SafePointer<CalendarView> oneWay         = months[3_si];

      EXPECT_EQ(day->date().getDay(), 21_si);
      EXPECT_EQ(range->selectedRange().toString(), "2026-08-03/2026-08-09"_s);
      EXPECT_TRUE(oneWay->isReadOnly());
      controller->changeValues();
      EXPECT_EQ(day->date().getDay(), 28_si);
      EXPECT_EQ(oneWay->date().getDay(), 28_si);
      EXPECT_EQ(range->selectedRange().toString(), "2026-08-10/2026-08-23"_s);
      controller->reset();
      robot.settle();
      EXPECT_EQ(day->date().getDay(), 21_si);
      EXPECT_EQ(range->selectedRange().toString(), "2026-08-03/2026-08-09"_s);
      controller->closing();
      loaded.window().close();
   }));
}

TEST(DeclarativePlaygroundDatesTest, TheBoundControlsFollowTheControllerAndResetPutsThemBack) {
   DatesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DatesCheck::load();
      SafePointer<DatesController> controller = Class::tryCast<DatesController>(loaded.controller());

      ASSERT_FALSE(controller.isNull());
      DatesPage::open(loaded);
      robot.settle();
      EXPECT_EQ(Application::styleSheets().length(), 1_si);
      Array<SafePointer<DateRangePicker> > ranges = DatesCheck::all<DateRangePicker>(loaded.component());
      SafePointer<DateRangePicker> twoWay         = ranges[1_si];
      SafePointer<DateRangePicker> oneWay         = ranges[3_si];

      EXPECT_EQ(twoWay->value().toString(), "2026-08-03/2026-08-09"_s);
      EXPECT_TRUE(oneWay->isReadOnly());
      controller->changeValues();
      EXPECT_EQ(twoWay->value().toString(), "2026-08-10/2026-08-23"_s);
      EXPECT_EQ(oneWay->value().toString(), "2026-08-10/2026-08-23"_s);
      twoWay->setValue(DateRange::parse("2026-01-01/2026-01-02"_s));
      EXPECT_EQ(controller->periodProperty().get().toString(), "2026-01-01/2026-01-02"_s);
      ranges[0_si]->setValue(DateRange::parse("2026-03-01/2026-03-02"_s));
      controller->toggleDirection();
      controller->toggleEnabled();
      controller->toggleStyleSheet();
      EXPECT_EQ(Application::styleSheets().length(), 0_si);
      controller->nextTheme();
      EXPECT_TRUE(ThemeManager::hasOverride());

      controller->reset();
      robot.settle();
      EXPECT_EQ(twoWay->value().toString(), "2026-08-03/2026-08-09"_s);
      EXPECT_TRUE(ranges[0_si]->value().isEmpty());
      EXPECT_FALSE(controller->matrix()->isRightToLeft());
      EXPECT_TRUE(controller->matrix()->isEnabledInTree());
      EXPECT_EQ(Application::styleSheets().length(), 1_si);
      EXPECT_FALSE(ThemeManager::hasOverride());
      const Array<SafePointer<Component> > lines = controller->log()->children();

      ASSERT_GT(lines.length(), 0_si);
      EXPECT_EQ(Class::tryCast<Label>(lines[lines.length() - 1_si])->text(), "1. Reset"_s);
      controller->closing();
      EXPECT_EQ(Application::styleSheets().length(), 0_si);
      loaded.window().close();
   }));
}
