// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the chart engine -- one control, two axes, and series that draw
// themselves.
//
// A chart is not thirty controls. It is this one: a title, an axis across, an
// axis up, a grid, a legend, and a list of series. What differs between a line
// chart and a bar chart is the series in it, which is why adding a chart type
// means writing a class that draws itself rather than another rendering
// system.
//
// The three axes are here because the axis is what a chart is really made of:
// a numeric axis that fits itself to the data and rounds to numbers a reader
// would have chosen, a category axis that gives each name a band, and a date
// axis that steps in the units a clock reads in.
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/time/Instant.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::chart;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::charts {

/** @brief Shows the one chart control with numeric, category and date axes. */
class ChartEngineDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Charts"_s);

      shell->setSubtitle("One chart control, three kinds of axis, and series "
                         "that draw themselves"_s);

      SafePointer<Column> body = SafePointer<Column>::create(14.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(note(
                                               "Point at a plot: the nearest reading is marked, the crosshair says "
                                               "which one, and the tooltip says what it is. The first plot also "
                                               "carries annotations -- a budget line and the window a deploy "
                                               "went out in."_s)));

      SafePointer<Row> top = SafePointer<Row>::create(14.0_sd);

      top->setLayoutParameters(top->layoutParameters().withGrow(1.0_sd));
      top->addChild(panel("A numeric axis, fitted to the data it was given"_s,
                          numeric()));
      top->addChild(panel("A category axis: one band each, named"_s, category()));
      body->addChild(SafePointer<Component>(top));

      SafePointer<Row> bottom = SafePointer<Row>::create(14.0_sd);

      bottom->setLayoutParameters(bottom->layoutParameters().withGrow(1.0_sd));
      bottom->addChild(panel("A date axis, stepping the way a clock reads"_s,
                             dated()));
      bottom->addChild(panel("Two series, a fixed range, and the legend beside "
                             "the plot"_s, paired()));
      body->addChild(SafePointer<Component>(bottom));
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("The axes decide the room; the series only ever work "
                           "in their own units"_s);
      shell->setCentredBounds(1000.0_sd, 720.0_sd);
      shell->open();
   }

private:
   /** @brief Auto-range: the axis fits the data and rounds outwards. */
   static SafePointer<Chart> numeric() {
      SafePointer<Chart>      chart = SafePointer<Chart>::create("Latency"_s);
      SafePointer<LineSeries> line  = SafePointer<LineSeries>::create("p95"_s);

      for (sint i = 0_si; i < 40_si; ++i) {
         line->append(static_cast<sdouble>(i), wander(i, 47.0_sd, 22.0_sd));
      }
      line->setMarkersShown(false);
      chart->xAxis()->setTitle("sample"_s);
      chart->yAxis()->setTitle("ms"_s);
      chart->addSeries(SafePointer<Series>(line));

      // The data says what happened; the annotations say what it was meant
      // to be. The band is drawn under the readings and the limit over them,
      // and neither moves the axis: a limit is not a measurement.
      chart->addAnnotation(ChartAnnotation::horizontalLine(60.0_sd, "budget 60ms"_s));
      chart->addAnnotation(ChartAnnotation::verticalBand(12.0_sd, 17.0_sd,
                                                         "deploy"_s));
      chart->setLegendVisible(false);
      return(chart);
   }

   /** @brief A band per name, and a line whose x values are the indexes. */
   static SafePointer<Chart> category() {
      SafePointer<Chart>        chart = SafePointer<Chart>::create("By module"_s);
      SafePointer<CategoryAxis> names = SafePointer<CategoryAxis>::create(
         Array<String>::of("lang"_s, "io"_s, "net"_s, "json"_s,
                           "ui"_s, "math"_s));
      SafePointer<NumericAxis> count = SafePointer<NumericAxis>::create();

      // Anchored at zero, because a count that started at 40 would make 41 and
      // 42 look like a doubling.
      count->setZeroAnchored(true);
      count->setTitle("tests"_s);
      chart->setXAxis(SafePointer<Axis>(names));
      chart->setYAxis(SafePointer<Axis>(count));

      SafePointer<LineSeries> line = SafePointer<LineSeries>::create(
         "tests"_s, Array<sdouble>::of(412.0_sd, 130.0_sd, 208.0_sd, 63.0_sd,
                                       306.0_sd, 1508.0_sd));

      line->setMarkersShown(true);
      chart->addSeries(SafePointer<Series>(line));
      chart->setLegendVisible(false);
      return(chart);
   }

   /** @brief Timestamps on the axis across, labelled as a clock. */
   static SafePointer<Chart> dated() {
      SafePointer<Chart>        chart = SafePointer<Chart>::create("Last hour"_s);
      SafePointer<DateTimeAxis> when  = SafePointer<DateTimeAxis>::create();
      SafePointer<LineSeries>   line  = SafePointer<LineSeries>::create("requests"_s);
      const slong now = Instant::now().toEpochMillis();

      for (sint i = 0_si; i < 60_si; ++i) {
         line->append(static_cast<sdouble>(now - (59_sl - static_cast<slong>(i)) * 60000_sl),
                      wander(i, 820.0_sd, 260.0_sd));
      }
      chart->setXAxis(SafePointer<Axis>(when));
      chart->yAxis()->setTitle("per minute"_s);
      chart->addSeries(SafePointer<Series>(line));
      chart->setLegendVisible(false);
      return(chart);
   }

   /** @brief Two series, a range that was fixed, and a legend down the side. */
   static SafePointer<Chart> paired() {
      SafePointer<Chart>       chart   = SafePointer<Chart>::create("Utilisation"_s);
      SafePointer<NumericAxis> percent = SafePointer<NumericAxis>::create(0.0_sd, 100.0_sd);

      percent->setTitle("%"_s);
      chart->setYAxis(SafePointer<Axis>(percent));
      chart->xAxis()->setTitle("minute"_s);

      SafePointer<LineSeries> cpu    = SafePointer<LineSeries>::create("CPU"_s);
      SafePointer<LineSeries> memory = SafePointer<LineSeries>::create("Memory"_s);

      for (sint i = 0_si; i < 48_si; ++i) {
         cpu->append(static_cast<sdouble>(i), Math::max(2.0_sd, wander(i, 52.0_sd, 28.0_sd)));
         memory->append(static_cast<sdouble>(i),
                        Math::max(2.0_sd, wander(i + 9_si, 68.0_sd, 12.0_sd)));
      }
      // Dashed, because two lines of the same weight in one plot are two lines
      // a reader has to keep telling apart by colour alone.
      memory->setDashes(Array<sdouble>::of(6.0_sd, 4.0_sd));
      chart->addSeries(SafePointer<Series>(cpu));
      chart->addSeries(SafePointer<Series>(memory));
      chart->setLegendPosition(LegendPosition::END);
      return(chart);
   }

private:
   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief A reading that wanders, so a line has something to say. */
   static sdouble wander(sint step, sdouble base, sdouble spread) {
      const sdouble angle = static_cast<sdouble>(step);

      return(base + Math::sin(angle / 3.0_sd) * spread +
             Math::sin(angle / 7.0_sd) * spread * 0.6_sd);
   }

   /** @brief One chart in a titled box, so the page reads as a set of them. */
   static SafePointer<Component> panel(const String& says, SafePointer<Chart> chart) {
      SafePointer<Column> column = SafePointer<Column>::create(4.0_sd);

      chart->setLayoutParameters(chart->layoutParameters().withGrow(1.0_sd));
      column->addChild(SafePointer<Component>(note(says)));
      column->addChild(SafePointer<Component>(chart));
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd));
      return(SafePointer<Component>(column));
   }
};
} // namespace com::example::ui::charts

SRISHTI_UI_MAIN(com::example::ui::charts::ChartEngineDemo)
