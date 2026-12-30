// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the chart types most applications actually need.
//
// Every plot here is the same Chart control with a different series in it --
// a line, an area, bars beside each other, bars on top of each other, a
// scatter, a histogram -- except the pie and the donut, which have no axes and
// so are their own control, and the sparklines, which are charts the size of a
// word.
//
// What that costs is one class per chart type rather than one rendering
// system per chart type, which is the whole point of the split.
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::chart;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::charts {

/** @brief A gallery of the chart types most applications need. */
class ChartGalleryDemo {
public:
   // Called on the UI thread once the event loop is ready (SRISHTI_UI_MAIN below); the program ends when the
   // window closes.
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Chart types"_s);

      shell->setSubtitle("Line, area, bars, stacks, pie, donut, scatter, histogram and sparklines"_s);
      shell->setContent(chartGrid());
      shell->setStatusText("One chart control; the series is what makes it a line, a bar or a histogram"_s);
      shell->setCentredBounds(1180.0_sd, 820.0_sd);
      shell->open();
   }

private:
   /** Every chart type, three to a row. */
   static SafePointer<Component> chartGrid() {
      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(row(panel("Line and area, stacked"_s, lineAndArea(), 200.0_sd),
                         panel("Bars, side by side"_s, grouped(), 200.0_sd),
                         panel("Bars, stacked to 100%"_s, stacked(), 200.0_sd)));
      body->addChild(row(panel("Pie"_s, pie(), 200.0_sd),
                         panel("Donut, with the total in the hole"_s, donut(), 200.0_sd),
                         panel("Scatter, sized by weight"_s, bubbles(), 200.0_sd)));
      body->addChild(row(panel("Histogram: measurements, counted into bins"_s, histogram(), 200.0_sd),
                         panel("Sparklines: a chart the size of a word"_s, sparklines(), 200.0_sd),
                         panel("Horizontal bars"_s, horizontal(), 200.0_sd)));
      return(SafePointer<Component>(body));
   }

   static SafePointer<Component> row(SafePointer<Component> first,
                                     SafePointer<Component> second,
                                     SafePointer<Component> third) {
      SafePointer<Row> row = SafePointer<Row>::create(12.0_sd);

      row->setLayoutParameters(row->layoutParameters().withGrow(1.0_sd)
                               .withShrink(1.0_sd));
      row->addChild(first);
      row->addChild(second);
      row->addChild(third);
      return(SafePointer<Component>(row));
   }

   /** @brief A line over a stack of two areas: the shape and the quantity. */
   static SafePointer<Component> lineAndArea() {
      SafePointer<Chart>      chart = SafePointer<Chart>::create();
      SafePointer<AreaSeries> disk  = SafePointer<AreaSeries>::create("disk"_s);
      SafePointer<AreaSeries> net   = SafePointer<AreaSeries>::create("network"_s);
      SafePointer<LineSeries> total = SafePointer<LineSeries>::create("total"_s);

      for (sint i = 0_si; i < 24_si; ++i) {
         const sdouble one = Math::max(2.0_sd, wander(i, 24.0_sd, 10.0_sd));
         const sdouble two = Math::max(2.0_sd, wander(i + 5_si, 16.0_sd, 8.0_sd));

         disk->append(static_cast<sdouble>(i), one);
         net->append(static_cast<sdouble>(i), two);
         total->append(static_cast<sdouble>(i), one + two);
      }
      disk->setStackGroup("io"_s);
      net->setStackGroup("io"_s);
      total->setDashes(Array<sdouble>::of(5.0_sd, 4.0_sd));
      chart->addSeries(SafePointer<Series>(disk));
      chart->addSeries(SafePointer<Series>(net));
      chart->addSeries(SafePointer<Series>(total));
      chart->setLegendPosition(LegendPosition::BOTTOM);
      return(SafePointer<Component>(chart));
   }

   /** @brief Two series dividing each category's band between them. */
   static SafePointer<Component> grouped() {
      SafePointer<Chart>     chart = SafePointer<Chart>::create();
      SafePointer<BarSeries> plan  = SafePointer<BarSeries>::create(
         "planned"_s, Array<sdouble>::of(38.0_sd, 44.0_sd, 51.0_sd, 47.0_sd));
      SafePointer<BarSeries> done = SafePointer<BarSeries>::create(
         "shipped"_s, Array<sdouble>::of(31.0_sd, 46.0_sd, 42.0_sd, 50.0_sd));

      chart->setXAxis(SafePointer<Axis>(SafePointer<CategoryAxis>::create(quarters())));
      chart->addSeries(SafePointer<Series>(plan));
      chart->addSeries(SafePointer<Series>(done));
      return(SafePointer<Component>(chart));
   }

   /** @brief Three series sharing each band out as percentages. */
   static SafePointer<Component> stacked() {
      SafePointer<Chart> chart = SafePointer<Chart>::create();
      // Not colour words: a series called "green" that the palette draws blue
      // reads as a chart that has muddled its own legend.
      const Array<String> names      = Array<String>::of("passed"_s, "flaky"_s, "failed"_s);
      const sdouble       data[3][4] = {
         { 82.0_sd, 78.0_sd, 88.0_sd, 91.0_sd },
         { 12.0_sd, 14.0_sd,  8.0_sd,  6.0_sd },
         {  6.0_sd,  8.0_sd,  4.0_sd,  3.0_sd }
      };

      chart->setXAxis(SafePointer<Axis>(SafePointer<CategoryAxis>::create(quarters())));
      for (sint i = 0_si; i < 3_si; ++i) {
         SafePointer<BarSeries> series = SafePointer<BarSeries>::create(
            names[i], Array<sdouble>::of(data[i][0], data[i][1], data[i][2],
                                         data[i][3]));

         series->setStacking(BarSeries::Stacking::PERCENT);
         series->setStackGroup("runs"_s);
         series->setCornerRadius(0.0_sd);
         chart->addSeries(SafePointer<Series>(series));
      }
      return(SafePointer<Component>(chart));
   }

   /** @brief A whole shared out, with no axes to measure along. */
   static SafePointer<Component> pie() {
      SafePointer<PieChart> pie = SafePointer<PieChart>::create();

      pie->setSlices(Array<String>::of("lang"_s, "io"_s, "net"_s,
                                       "ui"_s),
                     Array<sdouble>::of(38.0_sd, 22.0_sd, 18.0_sd, 22.0_sd));
      pie->setLegendPosition(LegendPosition::END);
      return(SafePointer<Component>(pie));
   }

   /** @brief The same, hollowed out, with the total written in the hole. */
   static SafePointer<Component> donut() {
      SafePointer<PieChart> donut = SafePointer<PieChart>::create();

      donut->setSlices(Array<String>::of("code"_s, "data"_s, "free"_s),
                       Array<sdouble>::of(180.0_sd, 260.0_sd, 560.0_sd));
      donut->setHoleRatio(0.58_sd);
      donut->setCentreText("1 TB"_s);
      donut->setLegendPosition(LegendPosition::END);
      return(SafePointer<Component>(donut));
   }

   /** @brief Points that are not joined, each as heavy as it is worth. */
   static SafePointer<Component> bubbles() {
      SafePointer<Chart>         chart  = SafePointer<Chart>::create();
      SafePointer<ScatterSeries> spread = SafePointer<ScatterSeries>::create(
         "modules"_s);

      for (sint i = 0_si; i < 26_si; ++i) {
         const sdouble x = 10.0_sd + wander(i, 40.0_sd, 26.0_sd);
         const sdouble y = 20.0_sd + wander(i * 2_si + 3_si, 42.0_sd, 24.0_sd);

         spread->append(x, y, 1.0_sd + static_cast<sdouble>((i * 7_si) % 9_si));
      }
      spread->setMaximumBubbleSize(26.0_sd);
      spread->setOpacity(0.6_sd);
      chart->xAxis()->setTitle("tests"_s);
      chart->yAxis()->setTitle("coverage"_s);
      chart->addSeries(SafePointer<Series>(spread));
      chart->setLegendVisible(false);
      return(SafePointer<Component>(chart));
   }

   /** @brief Measurements counted into bins the series chose itself. */
   static SafePointer<Component> histogram() {
      SafePointer<Chart>    chart = SafePointer<Chart>::create();
      DynamicArray<sdouble> readings;

      for (sint i = 0_si; i < 600_si; ++i) {
         // Three sines beaten together make a lump with tails, which is what a
         // histogram is worth drawing for.
         readings.add(48.0_sd + Math::sin(static_cast<sdouble>(i)) * 9.0_sd +
                      Math::sin(static_cast<sdouble>(i) * 0.37_sd) * 7.0_sd +
                      Math::sin(static_cast<sdouble>(i) * 1.9_sd) * 4.0_sd);
      }
      DynamicArray<sdouble> valuesBuffer(readings.size());

      for (sint i = 0_si; i < readings.size(); ++i) {
         valuesBuffer.add(readings[i]);
      }
      Array<sdouble> values = valuesBuffer.releaseAsArray();
      SafePointer<HistogramSeries> spread = SafePointer<HistogramSeries>::create(
         "latency"_s, values);

      spread->setBinCount(18_si);
      chart->xAxis()->setTitle("ms"_s);
      chart->yAxis()->setTitle("count"_s);
      chart->addSeries(SafePointer<Series>(spread));
      chart->setLegendVisible(false);
      return(SafePointer<Component>(chart));
   }

   /** @brief Three readings, each beside the number it belongs to. */
   static SafePointer<Component> sparklines() {
      SafePointer<Column> column = SafePointer<Column>::create(10.0_sd);
      const Array<String> names  = Array<String>::of("CPU"_s, "Memory"_s, "Requests"_s);
      const Array<String> values = Array<String>::of("43%"_s, "62%"_s, "1.2k"_s);

      for (sint i = 0_si; i < 3_si; ++i) {
         SafePointer<Row>       row  = SafePointer<Row>::create(10.0_sd);
         SafePointer<Sparkline> line = SafePointer<Sparkline>::create();
         DynamicArray<sdouble>  readings;

         for (sint step = 0_si; step < 40_si; ++step) {
            readings.add(wander(step + i * 4_si, 50.0_sd, 20.0_sd + i * 6.0_sd));
         }
         DynamicArray<sdouble> shapeBuffer(readings.size());

         for (sint step = 0_si; step < readings.size(); ++step) {
            shapeBuffer.add(readings[step]);
         }
         Array<sdouble> shape = shapeBuffer.releaseAsArray();
         line->setValues(shape);
         line->setFilled(true);
         line->setExtremesShown(i == 0_si);
         line->setLayoutParameters(line->layoutParameters().withGrow(1.0_sd));

         SafePointer<Label> name = SafePointer<Label>::create(names[i]);
         SafePointer<Label> now  = SafePointer<Label>::create(values[i]);

         now->setHeading(true);
         row->addChild(SafePointer<Component>(name));
         row->addChild(SafePointer<Component>(line));
         row->addChild(SafePointer<Component>(now));
         column->addChild(SafePointer<Component>(row));
      }
      return(SafePointer<Component>(column));
   }

   /** @brief The same bars, run across: a category axis up. */
   static SafePointer<Component> horizontal() {
      SafePointer<Chart>     chart = SafePointer<Chart>::create();
      SafePointer<BarSeries> bars  = SafePointer<BarSeries>::create(
         "size"_s, Array<sdouble>::of(6.4_sd, 4.1_sd, 3.2_sd, 2.6_sd, 1.1_sd));

      bars->setHorizontal(true);
      chart->setYAxis(SafePointer<Axis>(SafePointer<CategoryAxis>::create(
                                           Array<String>::of("ui"_s, "math"_s,
                                                             "net"_s, "io"_s,
                                                             "lang"_s))));
      chart->xAxis()->setTitle("MB"_s);
      chart->addSeries(SafePointer<Series>(bars));
      chart->setLegendVisible(false);
      return(SafePointer<Component>(chart));
   }

private:
   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   static sdouble wander(sint step, sdouble base, sdouble spread) {
      const sdouble angle = static_cast<sdouble>(step);

      return(base + Math::sin(angle / 3.0_sd) * spread + Math::sin(angle / 7.0_sd) *
             spread * 0.5_sd);
   }

   static Array<String> quarters() {
      return(Array<String>::of("Q1"_s, "Q2"_s, "Q3"_s, "Q4"_s));
   }

   /** @brief One chart in a box with a line about it, sized so a page of them fits. */
   static SafePointer<Component> panel(const String& says, SafePointer<Component> chart,
                                       sdouble height) {
      SafePointer<Column> column = SafePointer<Column>::create(4.0_sd);
      SafePointer<Column> box    = SafePointer<Column>::create(0.0_sd);

      // Grow to take a share, shrink to give one back: a chart asks for a
      // comfortable size, and three rows of them ask for more than a window has.
      // Without the shrink each row keeps the height it wanted and the last one
      // -- and every legend along the bottom of every chart -- falls off the end.
      chart->setLayoutParameters(chart->layoutParameters().withGrow(1.0_sd)
                                 .withShrink(1.0_sd));
      box->setLayoutParameters(box->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      box->addChild(chart);
      column->addChild(SafePointer<Component>(note(says)));
      column->addChild(SafePointer<Component>(box));
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd)
                                  .withShrink(1.0_sd));
      (void)height;
      return(SafePointer<Component>(column));
   }
};
} // namespace com::example::ui::charts

SRISHTI_UI_MAIN(com::example::ui::charts::ChartGalleryDemo)
