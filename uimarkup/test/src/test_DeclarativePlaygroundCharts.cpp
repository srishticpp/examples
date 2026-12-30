// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundCharts.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's charts page: every chart takes its tags, the bound
 *              charts follow their sources, the reader's zoom reaches the controller, Reset puts everything back, and
 *              the log keeps its room.
 */

#include "com/example/ui/declarative/ChartsController.hpp"
#include "com/example/ui/declarative/ChartsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/chart/Chart.hpp"
#include "com/srishticpp/ui/chart/Chart3D.hpp"
#include "com/srishticpp/ui/chart/Gauge.hpp"
#include "com/srishticpp/ui/chart/AreaSeries.hpp"
#include "com/srishticpp/ui/chart/Bar3DSeries.hpp"
#include "com/srishticpp/ui/chart/BarSeries.hpp"
#include "com/srishticpp/ui/chart/HistogramSeries.hpp"
#include "com/srishticpp/ui/chart/LineSeries.hpp"
#include "com/srishticpp/ui/chart/Scatter3DSeries.hpp"
#include "com/srishticpp/ui/chart/ScatterSeries.hpp"
#include "com/srishticpp/ui/chart/Surface3DSeries.hpp"
#include "com/srishticpp/ui/chart/PieChart.hpp"
#include "com/srishticpp/ui/chart/PolarChart.hpp"
#include "com/srishticpp/ui/chart/RadarChart.hpp"
#include "com/srishticpp/ui/chart/Sparkline.hpp"
#include "com/srishticpp/ui/chart/Treemap.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/Slider.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/graphics/TextLayout.hpp"
#include "com/srishticpp/ui/svg/SvgCanvas.hpp"
#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/ui/scene3d/Vector3.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::chart;
using com::example::ui::declarative::ChartsController;
using com::example::ui::declarative::ChartsPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::Slider;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::scene3d::Vector3;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::graphics::TextLayout;
using com::srishticpp::ui::svg::SvgCanvas;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded charts page.
class ChartsCheck final {
public:
   ChartsCheck() = delete;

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
      ChartsPage::prepareApplication();
      return(MarkupLoader().loadDocument(ChartsPage::document(), "views/charts.xml"_s, MarkupLoadOptions()));
   }

   static sbool logged(const SafePointer<ChartsController>& controller, const String& line) {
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

      // Half a pixel: a layout that rounds to the pixel grid may land a hair past an edge it fits.
      if (at.x() < area.x() - slack || at.y() < area.y() - slack || at.right() > area.right() + slack ||
          at.bottom() > area.bottom() + slack) {
         found.add(String::format("{} at {}"_s, component->getClass().getSimpleName(), at));
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      // What a scroll view holds is scrolled and clipped by it: a page larger than a PDF viewer is read by scrolling.
      if (!container.isNull() && Class::tryCast<ScrollView>(component).isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }
};
} // namespace

TEST(DeclarativePlaygroundChartsTest, EveryChartIsBuiltWithItsData) {
   ChartsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ChartsCheck::load();

      ChartsPage::open(loaded);
      robot.settle();
      EXPECT_EQ(loaded.lookup<Chart>("chart"_s)->seriesCount(), 4_si);
      EXPECT_EQ(loaded.lookup<Chart>("chart"_s)->annotationCount(), 1_si);
      EXPECT_EQ(loaded.lookup<Chart>("spread"_s)->seriesCount(), 1_si);
      EXPECT_EQ(loaded.lookup<Chart3D>("solid"_s)->seriesCount(), 3_si);
      EXPECT_EQ(loaded.lookup<Gauge>("gauge"_s)->value(), 42.0_sd);
      EXPECT_EQ(loaded.lookup<PieChart>("pie"_s)->sliceCount(), 4_si);
      EXPECT_EQ(loaded.lookup<PolarChart>("polar"_s)->seriesCount(), 2_si);   // bound, as every chart's data is
      EXPECT_EQ(loaded.lookup<RadarChart>("radar"_s)->categoryCount(), 5_si);
      EXPECT_EQ(loaded.lookup<RadarChart>("radar"_s)->seriesCount(), 2_si);
      EXPECT_EQ(loaded.lookup<Sparkline>("spark"_s)->values().length(), 7_si);
      EXPECT_EQ(loaded.lookup<Treemap>("tiles"_s)->itemCount(), 5_si);
      loaded.window().close();
   }));
}

// Gauge style turns the one gauge through a needle, an arc and a bar, so its track is seen in each look and every
// theme; each turn is a line of the log, the page keeps its proportions, and Reset brings the needle back.
TEST(DeclarativePlaygroundChartsTest, GaugeStyleTurnsTheGaugeThroughItsLooks) {
   ChartsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ChartsCheck::load();
      SafePointer<ChartsController> controller = Class::tryCast<ChartsController>(loaded.controller());
      SafePointer<Gauge>            gauge      = loaded.lookup<Gauge>("gauge"_s);

      ChartsPage::open(loaded);
      robot.settle();
      const Rectangle room = ChartsCheck::inWindow(SafePointer<Component>(gauge));

      EXPECT_EQ(gauge->style(), Gauge::Style::NEEDLE);
      controller->nextGaugeStyle();
      EXPECT_EQ(gauge->style(), Gauge::Style::ARC);
      EXPECT_TRUE(ChartsCheck::logged(controller, "Gauge: arc"_s));
      controller->nextGaugeStyle();
      robot.settle();
      EXPECT_EQ(gauge->style(), Gauge::Style::BAR);
      EXPECT_TRUE(ChartsCheck::logged(controller, "Gauge: bar"_s));
      EXPECT_EQ(ChartsCheck::inWindow(SafePointer<Component>(gauge)), room);
      controller->nextGaugeStyle();
      EXPECT_EQ(gauge->style(), Gauge::Style::NEEDLE);
      controller->nextGaugeStyle();
      controller->reset();
      robot.settle();
      EXPECT_EQ(gauge->style(), Gauge::Style::NEEDLE);
      loaded.window().close();
   }));
}

// The slider moves the gauge through the controller, a reading reaches the line and the sparkline, the chart's zoom
// on the 3D chart reaches the controller and its log, and Reset puts every source back.
TEST(DeclarativePlaygroundChartsTest, TheBoundChartsFollowTheirSourcesAndResetPutsThemBack) {
   ChartsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ChartsCheck::load();
      SafePointer<ChartsController> controller = Class::tryCast<ChartsController>(loaded.controller());
      SafePointer<Gauge>            gauge      = loaded.lookup<Gauge>("gauge"_s);
      SafePointer<Chart3D>          solid      = loaded.lookup<Chart3D>("solid"_s);
      SafePointer<Sparkline>        spark      = loaded.lookup<Sparkline>("spark"_s);

      ChartsPage::open(loaded);
      robot.settle();
      loaded.lookup<Slider>("cpu"_s)->setValue(75.0_sd);
      EXPECT_EQ(controller->cpuProperty().get(), 75.0_sd);
      EXPECT_EQ(gauge->value(), 75.0_sd);
      controller->addReading();
      EXPECT_EQ(spark->values().length(), 8_si);
      EXPECT_EQ(spark->values()[7_si], 75.0_sd);
      LineSeries *line = Class::tryCast<LineSeries>(loaded.lookup<Chart>("chart"_s)->seriesAt(0_si).getPointer());

      ASSERT_TRUE(line != null);
      EXPECT_EQ(line->pointCount(), 8_si);
      solid->setZoom(1.5_sd);   // the reader's keys and wheel are UiRobot's, in testingui's ChartsInteractionTest
      robot.settle();
      EXPECT_EQ(solid->zoom(), 1.5_sd);
      EXPECT_EQ(controller->nearnessProperty().get(), solid->zoom());
      EXPECT_TRUE(ChartsCheck::logged(controller, "3D zoom:"_s));
      solid->setCamera(80.0_sd, 10.0_sd);   // the reader's turn, which no source holds
      controller->reset();
      robot.settle();
      EXPECT_EQ(gauge->value(), 42.0_sd);
      EXPECT_EQ(solid->zoom(), 1.0_sd);
      EXPECT_NE(solid->yaw(), 80.0_sd);   // Reset turned the camera back
      EXPECT_NE(solid->pitch(), 10.0_sd);
      EXPECT_EQ(spark->values().length(), 7_si);
      EXPECT_EQ(line->pointCount(), 7_si);
      loaded.window().close();
   }));
}

// Every event is a line of the log: fifty of them, and every chart keeps the room it had.
TEST(DeclarativePlaygroundChartsTest, TheChartsKeepTheirRoomAsTheLogFills) {
   ChartsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ChartsCheck::load();
      SafePointer<ChartsController> controller = Class::tryCast<ChartsController>(loaded.controller());
      const Array<String>           ids        = Array<String>::of("chart"_s, "spread"_s, "solid"_s, "gauge"_s,
                                                                   "spark"_s, "pie"_s, "polar"_s, "radar"_s,
                                                                   "tiles"_s);

      ChartsPage::open(loaded);
      robot.settle();
      DynamicArray<Rectangle> before(ids.length());

      for (const String& id : ids) {
         const Rectangle bounds = ChartsCheck::inWindow(loaded.lookup<Component>(id));

         EXPECT_GT(bounds.height(), 40.0_sd) << id;
         before.add(bounds);
      }
      for (sint i = 0_si; i < 50_si; ++i) {
         controller->cpuProperty().set(static_cast<sdouble>(i));
         robot.settle();
         for (sint at = 0_si; at < ids.length(); ++at) {
            ASSERT_EQ(ChartsCheck::inWindow(loaded.lookup<Component>(ids[at])), before[at]) << ids[at];
         }
      }
      loaded.window().close();
   }));
}

namespace {
template<typename S, typename C>
S *seriesOf(const SafePointer<C>& chart, sint index) {
   return(Class::tryCast<S>(chart->seriesAt(index).getPointer()));
}
} // namespace

// Every kind of series, and every chart's own data, follows the controller's source it is bound to; the bars follow a
// list model a reading at a time; and Reset puts every one back.
TEST(DeclarativePlaygroundChartsTest, EveryKindOfSeriesFollowsItsSourceAndResetPutsItBack) {
   ChartsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ChartsCheck::load();
      SafePointer<ChartsController> controller = Class::tryCast<ChartsController>(loaded.controller());
      SafePointer<Chart>            chart      = loaded.lookup<Chart>("chart"_s);
      SafePointer<Chart3D>          solid      = loaded.lookup<Chart3D>("solid"_s);
      SafePointer<PieChart>         pie        = loaded.lookup<PieChart>("pie"_s);
      SafePointer<Treemap>          tiles      = loaded.lookup<Treemap>("tiles"_s);
      SafePointer<RadarChart>       radar      = loaded.lookup<RadarChart>("radar"_s);
      SafePointer<PolarChart>       polar      = loaded.lookup<PolarChart>("polar"_s);
      AreaSeries *area         = seriesOf<AreaSeries>(chart, 1_si);
      BarSeries *bars          = seriesOf<BarSeries>(chart, 2_si);
      ScatterSeries *spikes    = seriesOf<ScatterSeries>(chart, 3_si);
      HistogramSeries *latency = seriesOf<HistogramSeries>(loaded.lookup<Chart>("spread"_s), 0_si);
      Bar3DSeries *units       = seriesOf<Bar3DSeries>(solid, 0_si);
      Scatter3DSeries *targets = seriesOf<Scatter3DSeries>(solid, 1_si);
      Surface3DSeries *trend   = seriesOf<Surface3DSeries>(solid, 2_si);

      ChartsPage::open(loaded);
      robot.settle();
      ASSERT_TRUE(area != null && bars != null && spikes != null && latency != null && units != null &&
                  targets != null && trend != null);
      EXPECT_EQ(area->pointCount(), 7_si);
      EXPECT_EQ(bars->count(), 7_si);
      EXPECT_EQ(spikes->weights(), Array<sdouble>::of(2.0_sd, 6.0_sd, 3.0_sd));
      EXPECT_EQ(latency->values().length(), 9_si);
      EXPECT_EQ(units->rowCount(), 3_si);
      EXPECT_EQ(targets->pointCount(), 3_si);
      EXPECT_EQ(trend->xCount(), 4_si);
      EXPECT_EQ(radar->seriesNameAt(1_si), "Model B"_s);
      EXPECT_EQ(polar->seriesNameAt(0_si), "Gusts"_s);
      // Readings stream into the bars through their model: one more each time, the oldest gone past twelve.
      for (sint i = 0_si; i < 6_si; ++i) {
         controller->addReading();
      }
      robot.settle();
      EXPECT_EQ(bars->count(), 12_si);
      EXPECT_TRUE(ChartsCheck::logged(controller, "Disk: 12 readings"_s));
      const sdouble firstShare = pie->valueAt(0_si);

      controller->shuffle();
      robot.settle();
      EXPECT_NE(pie->valueAt(0_si), firstShare);
      EXPECT_TRUE(ChartsCheck::logged(controller, "Shares: 4 slices"_s));
      controller->memoryProperty().set(Array<Point>::of(Point(0.0_sd, 50.0_sd)));
      controller->cloudProperty().set(Array<Vector3>());
      controller->depthProperty().set(Array<sdouble>::of(0.0_sd, 1.0_sd));   // ragged: three rows of heights
      controller->browsersProperty().set(Array<String>::of("One"_s));
      controller->foldersProperty().set(Array<String>());
      controller->windProperty().set(Array<Array<Point> >());
      robot.settle();
      EXPECT_EQ(area->pointCount(), 1_si);
      EXPECT_EQ(targets->pointCount(), 0_si);
      EXPECT_EQ(trend->xCount(), 0_si);
      EXPECT_EQ(pie->nameAt(1_si), String::EMPTY);
      EXPECT_EQ(tiles->nameAt(0_si), String::EMPTY);
      EXPECT_EQ(polar->seriesCount(), 0_si);
      // A bound series refuses code's own writes.
      EXPECT_THROW((void)area->append(9.0_sd, 9.0_sd), IllegalStateException);
      controller->reset();
      robot.settle();
      EXPECT_EQ(area->pointCount(), 7_si);
      EXPECT_EQ(bars->count(), 7_si);
      EXPECT_EQ(bars->valueAt(0_si), 8.0_sd);
      EXPECT_EQ(pie->valueAt(0_si), firstShare);
      EXPECT_EQ(pie->nameAt(1_si), "Chrome"_s);
      EXPECT_EQ(tiles->nameAt(0_si), "Photos"_s);
      EXPECT_EQ(targets->pointCount(), 3_si);
      EXPECT_EQ(trend->xCount(), 4_si);
      EXPECT_EQ(polar->seriesCount(), 2_si);
      EXPECT_EQ(spikes->weights(), Array<sdouble>::of(2.0_sd, 6.0_sd, 3.0_sd));
      EXPECT_EQ(latency->values()[0_si], 12.0_sd);
      EXPECT_EQ(units->valueAt(0_si, 0_si), 5.0_sd);
      EXPECT_EQ(radar->valueAt(0_si, 0_si), 4.0_sd);
      loaded.window().close();
   }));
}

namespace {
/**
 * @brief The origins of the text a chart wrote, read from its SVG, in the chart's own coordinates: after the one
 *        transform that places the chart, and before any other turns or moves the canvas.
 */
Array<Point> untransformedTextOrigins(const String& svg) {
   DynamicArray<Point> origins;
   const sint          placed = svg.indexOf("transform="_s);
   const sint          turned = placed < 0_si ? -1_si : svg.indexOf("transform="_s, placed + 10_si);
   sint at = svg.indexOf("<text x=\""_s);

   while (at >= 0_si && (turned < 0_si || at < turned)) {
      const sint xEnd   = svg.indexOf("\""_s, at + 9_si);
      const sint yStart = svg.indexOf("y=\""_s, xEnd) + 3_si;
      const sint yEnd   = svg.indexOf("\""_s, yStart);

      origins.add(Point(Double::parseDouble(svg.substring(at + 9_si, xEnd)),
                        Double::parseDouble(svg.substring(yStart, yEnd))));
      at = svg.indexOf("<text x=\""_s, yEnd);
   }
   return(origins.releaseAsArray());
}
} // namespace

// The page fits the window it opens in, every chart inside it, and every caption a chart writes -- a title, a
// legend, a gauge's name under its dial -- inside the chart's own bounds, where a style sheet draws its frame.
TEST(DeclarativePlaygroundChartsTest, EveryChartAndEveryCaptionFitsInsideThePageAndItsFrame) {
   ChartsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded   = ChartsCheck::load();
      const Array<String> ids = Array<String>::of("chart"_s, "spread"_s, "solid"_s, "gauge"_s, "spark"_s, "pie"_s,
                                                  "polar"_s, "radar"_s, "tiles"_s);
      const auto metrics = TextLayout::shape("Mg"_s, ThemeManager::theme().font()).metrics();

      ChartsPage::open(loaded);
      robot.settle();
      const Rectangle page = ChartsCheck::inWindow(loaded.lookup<Component>("matrix"_s));

      EXPECT_LE(page.right(), ChartsPage::openingSize().width()) << page.toString();
      EXPECT_LE(page.bottom(), ChartsPage::openingSize().height()) << page.toString();
      for (const String& id : ids) {
         SafePointer<Component> chart = loaded.lookup<Component>(id);
         const Rectangle placed       = ChartsCheck::inWindow(chart);

         EXPECT_GE(placed.x(), page.x() - 0.5_sd) << id;
         EXPECT_LE(placed.right(), page.right() + 0.5_sd) << id;
         EXPECT_GE(placed.y(), page.y() - 0.5_sd) << id;
         EXPECT_LE(placed.bottom(), page.bottom() + 0.5_sd) << id;
         SvgCanvas canvas(Size(chart->bounds().width(), chart->bounds().height()));

         chart->paint(canvas);
         const Array<Point> origins = untransformedTextOrigins(canvas.toSvg());

         if (id.equals("gauge"_s)) {
            EXPECT_EQ(origins.length(), 2_si);   // the reading and the caption, both checked below
         }
         for (const Point& origin : origins) {
            const sdouble top = origin.y() - metrics.ascent();

            EXPECT_GE(origin.x(), 0.0_sd) << id;
            EXPECT_GE(top, 0.0_sd) << id;
            // A caption's line ends a pixel or more inside the bottom edge, clear of the frame drawn on it.
            EXPECT_LE(top + metrics.lineHeight(), chart->bounds().height() - 1.0_sd) << id << " " << origin.toString();
         }
      }
      loaded.window().close();
   }));
}

// Every component of the page, not only the ones a test names, stays inside the window the page opens in.
TEST(DeclarativePlaygroundChartsTest, EveryComponentFitsItsWindow) {
   ChartsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = ChartsCheck::load();

      ChartsPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      ChartsCheck::outside(loaded.component(), ChartsCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      loaded.window().close();
   }));
}
