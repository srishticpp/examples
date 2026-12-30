// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundAxes.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's chart axes page: every axis and series tag is built
 *              with its data, the formatters the document names label the axes, Add point and Reset change and
 *              restore the series, the bench's switches reach every chart, and the page fits its window.
 */

#include "com/example/ui/declarative/ChartAxesController.hpp"
#include "com/example/ui/declarative/ChartAxesPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/chart/BarSeries.hpp"
#include "com/srishticpp/ui/chart/CategoryAxis.hpp"
#include "com/srishticpp/ui/chart/Chart.hpp"
#include "com/srishticpp/ui/chart/Chart3D.hpp"
#include "com/srishticpp/ui/chart/DateTimeAxis.hpp"
#include "com/srishticpp/ui/chart/HistogramSeries.hpp"
#include "com/srishticpp/ui/chart/LogarithmicAxis.hpp"
#include "com/srishticpp/ui/chart/Scatter3DSeries.hpp"
#include "com/srishticpp/ui/chart/ScatterSeries.hpp"
#include "com/srishticpp/ui/chart/Surface3DSeries.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::chart;
using com::example::ui::declarative::ChartAxesController;
using com::example::ui::declarative::ChartAxesPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::control::Button;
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
/// Checks over the loaded chart axes page.
class AxesCheck final {
public:
   AxesCheck() = delete;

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
      ChartAxesPage::prepareApplication();
      return(MarkupLoader().loadDocument(ChartAxesPage::document(), "views/axes.xml"_s, MarkupLoadOptions()));
   }

   static sbool logged(const SafePointer<ChartAxesController>& controller, const String& line) {
      for (const SafePointer<Component>& child : controller->log()->children()) {
         const SafePointer<Label> label = Class::tryCast<Label>(child);

         if (!label.isNull() && label->text().contains(line)) {
            return(true);
         }
      }
      return(false);
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Point origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), component->bounds().width(), component->bounds().height()));
   }

   template<typename T>
   static T *seriesOf(const LoadedUi& loaded, const String& chart) {
      return(Class::tryCast<T>(loaded.lookup<Chart>(chart)->seriesAt(0_si).getPointer()));
   }

   template<typename T>
   static T *seriesOf3D(const LoadedUi& loaded, const String& chart) {
      return(Class::tryCast<T>(loaded.lookup<Chart3D>(chart)->seriesAt(0_si).getPointer()));
   }
};
} // namespace

// Every axis and series tag the page shows is built, with the data the document gave it.
TEST(DeclarativePlaygroundAxesTest, EveryAxisAndSeriesIsBuiltWithItsData) {
   AxesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = AxesCheck::load();

      ChartAxesPage::open(loaded);
      robot.settle();
      const CategoryAxis *categories = Class::tryCast<CategoryAxis>(
         loaded.lookup<Chart>("categoryChart"_s)->xAxis().getPointer());
      const DateTimeAxis *dates = Class::tryCast<DateTimeAxis>(
         loaded.lookup<Chart>("dateChart"_s)->xAxis().getPointer());
      const LogarithmicAxis *logarithmic = Class::tryCast<LogarithmicAxis>(
         loaded.lookup<Chart>("logChart"_s)->yAxis().getPointer());

      ASSERT_TRUE(categories != null);
      ASSERT_TRUE(dates != null);
      ASSERT_TRUE(logarithmic != null);
      EXPECT_EQ(categories->categories(), Array<String>::of("Q1"_s, "Q2"_s, "Q3"_s, "Q4"_s));
      EXPECT_EQ(logarithmic->base(), 10.0_sd);
      EXPECT_EQ(AxesCheck::seriesOf<ScatterSeries>(loaded, "dateChart"_s)->pointCount(), 7_si);
      EXPECT_EQ(AxesCheck::seriesOf<ScatterSeries>(loaded, "logChart"_s)->pointCount(), 5_si);
      EXPECT_EQ(AxesCheck::seriesOf<HistogramSeries>(loaded, "histogramChart"_s)->values().length(), 20_si);
      EXPECT_EQ(AxesCheck::seriesOf<HistogramSeries>(loaded, "histogramChart"_s)->binCount(), 8_si);
      EXPECT_TRUE(AxesCheck::seriesOf3D<Scatter3DSeries>(loaded, "scatter3D"_s) != null);
      EXPECT_TRUE(AxesCheck::seriesOf3D<Surface3DSeries>(loaded, "surface"_s) != null);
      loaded.window().close();
   }));
}

// The label formatters the document names are the controller's handlers.
TEST(DeclarativePlaygroundAxesTest, TheAxesAreLabelledByTheControllersFormatters) {
   AxesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = AxesCheck::load();
      SafePointer<ChartAxesController> controller = Class::tryCast<ChartAxesController>(loaded.controller());

      ChartAxesPage::open(loaded);
      robot.settle();
      EXPECT_EQ(controller->dayLabel(1767398400000_sl), "Jan 3"_s);
      EXPECT_EQ(controller->thousands(10000.0_sd), "10k"_s);
      EXPECT_EQ(controller->thousands(100.0_sd), "100"_s);
      loaded.window().close();
   }));
}

// Add point, pressed: a point on the logarithmic chart and a sample in the histogram, said in the log; Reset puts
// both series back.
TEST(DeclarativePlaygroundAxesTest, AddPointChangesTheSeriesAndResetPutsThemBack) {
   AxesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = AxesCheck::load();
      SafePointer<ChartAxesController> controller = Class::tryCast<ChartAxesController>(loaded.controller());

      ChartAxesPage::open(loaded);
      robot.settle();
      controller->addPoint();
      controller->addPoint();
      robot.settle();
      EXPECT_EQ(AxesCheck::seriesOf<ScatterSeries>(loaded, "logChart"_s)->pointCount(), 7_si);
      EXPECT_EQ(AxesCheck::seriesOf<HistogramSeries>(loaded, "histogramChart"_s)->values().length(), 22_si);
      EXPECT_TRUE(AxesCheck::logged(controller, "Point 2"_s));
      controller->reset();
      robot.settle();
      EXPECT_EQ(AxesCheck::seriesOf<ScatterSeries>(loaded, "logChart"_s)->pointCount(), 5_si);
      EXPECT_EQ(AxesCheck::seriesOf<HistogramSeries>(loaded, "histogramChart"_s)->values().length(), 20_si);
      loaded.window().close();
   }));
}

// The bench's switches reach the charts: disabled, right to left, and back.
TEST(DeclarativePlaygroundAxesTest, TheBenchSwitchesReachEveryChart) {
   AxesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = AxesCheck::load();
      SafePointer<ChartAxesController> controller = Class::tryCast<ChartAxesController>(loaded.controller());

      ChartAxesPage::open(loaded);
      robot.settle();
      controller->toggleEnabled();
      controller->toggleDirection();
      robot.settle();
      for (const String& name : Array<String>::of("categoryChart"_s, "dateChart"_s, "logChart"_s,
                                                  "histogramChart"_s)) {
         EXPECT_FALSE(loaded.lookup<Chart>(name)->isEnabledInTree()) << name;
         EXPECT_TRUE(loaded.lookup<Chart>(name)->isRightToLeft()) << name;
      }
      EXPECT_FALSE(loaded.lookup<Chart3D>("surface"_s)->isEnabledInTree());
      controller->reset();
      robot.settle();
      EXPECT_TRUE(loaded.lookup<Chart>("logChart"_s)->isEnabledInTree());
      EXPECT_FALSE(loaded.lookup<Chart>("logChart"_s)->isRightToLeft());
      loaded.window().close();
   }));
}

// The page fits the playground's work area: every chart has room, and nothing reaches past the window, as the log
// fills.
TEST(DeclarativePlaygroundAxesTest, ThePageFitsItsWindowAsTheLogFills) {
   AxesCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = AxesCheck::load();
      SafePointer<ChartAxesController> controller = Class::tryCast<ChartAxesController>(loaded.controller());

      ChartAxesPage::open(loaded);
      robot.settle();
      const Rectangle window = AxesCheck::inWindow(loaded.component());

      for (sint i = 0_si; i < 12_si; ++i) {
         controller->addPoint();
      }
      robot.settle();
      for (const String& name : Array<String>::of("categoryChart"_s, "dateChart"_s, "logChart"_s,
                                                  "histogramChart"_s)) {
         const Rectangle chart = AxesCheck::inWindow(SafePointer<Component>(loaded.lookup<Chart>(name)));

         EXPECT_GT(chart.height(), 100.0_sd) << name;   // a row the 3D charts squeezed was 60 tall
         EXPECT_LE(chart.bottom(), window.bottom() + 0.5_sd) << name;
      }
      const Rectangle surface = AxesCheck::inWindow(SafePointer<Component>(loaded.lookup<Chart3D>("surface"_s)));

      EXPECT_LE(surface.right(), window.right() + 0.5_sd);
      EXPECT_LE(AxesCheck::inWindow(controller->log()).bottom(), window.bottom() + 0.5_sd);
      loaded.window().close();
   }));
}
