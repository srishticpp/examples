// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the panels a dashboard is made of.
//
// A dashboard says how something is doing right now, so it wants shapes a
// reader takes in at a glance rather than plots they measure along: a gauge
// with the safe band drawn behind the needle, a heat map where the busy hour
// is simply the darkest cell, candles for what a price did rather than where
// it ended, a box for how spread a set of measurements is, and a treemap for
// what is taking up the room.
//
// The heat map, the candles and the boxes are Series, so they are drawn by the
// same Chart control as a line or a bar and get its axes, its grid and its
// tooltip for nothing. Only the gauge and the treemap are controls of their
// own, because neither has axes to be drawn against.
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

/** @brief Lays out the panels a dashboard is made of: figures, sparklines and charts. */
class ChartDashboardDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Dashboard charts"_s);

      shell->setSubtitle("Gauges, heat maps, candles, box plots and a treemap"_s);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(row(panel("A dial, with the safe band behind it"_s, dial()),
                         panel("The same reading as a needle"_s, needle()),
                         panel("And as a meter, where a row is all there is"_s,
                               meters())));
      body->addChild(row(panel("Heat map: a week of hours, darkest is busiest"_s,
                               heat()),
                         panel("Candles: what each day did, not just its close"_s,
                               candles()),
                         panel("Box plots: how spread each release was"_s,
                               boxes())));
      body->addChild(panel("Treemap: what is taking up the disk, largest first"_s,
                           treemap()));
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("Hover a cell, a candle, a box or a tile -- each one "
                           "says what it is"_s);
      shell->setCentredBounds(1180.0_sd, 860.0_sd);
      shell->open();
   }

private:

   /** @brief A gauge as a ring, with the bands a reading is judged against. */
   static SafePointer<Component> dial() {
      SafePointer<Gauge> gauge = SafePointer<Gauge>::create("CPU"_s);

      gauge->setRange(0.0_sd, 100.0_sd);
      gauge->setValue(72.0_sd);
      gauge->setUnit("%"_s);
      gauge->addBand(0.0_sd, 60.0_sd, Color::of(0.20_sd, 0.70_sd, 0.45_sd));
      gauge->addBand(60.0_sd, 85.0_sd, Color::of(0.90_sd, 0.70_sd, 0.20_sd));
      gauge->addBand(85.0_sd, 100.0_sd, Color::of(0.90_sd, 0.30_sd, 0.30_sd));
      return(SafePointer<Component>(gauge));
   }

   /** @brief The same numbers with a needle, which some readers prefer. */
   static SafePointer<Component> needle() {
      SafePointer<Gauge> gauge = SafePointer<Gauge>::create("Requests a second"_s);

      gauge->setStyle(Gauge::Style::NEEDLE);
      gauge->setRange(0.0_sd, 5000.0_sd);
      gauge->setValue(3120.0_sd);
      gauge->addBand(0.0_sd, 4000.0_sd, Color::of(0.20_sd, 0.55_sd, 0.85_sd));
      gauge->addBand(4000.0_sd, 5000.0_sd, Color::of(0.90_sd, 0.30_sd, 0.30_sd));
      return(SafePointer<Component>(gauge));
   }

   /** @brief Meters, which is what a gauge becomes when the room is a row. */
   static SafePointer<Component> meters() {
      SafePointer<Column> column = SafePointer<Column>::create(10.0_sd);
      const Array<String> names  = Array<String>::of("Memory"_s, "Disk"_s, "Network"_s);
      const sdouble       held[] = { 61.0_sd, 88.0_sd, 24.0_sd };

      for (sint i = 0_si; i < 3_si; ++i) {
         SafePointer<Gauge> meter = SafePointer<Gauge>::create(names[i]);

         meter->setStyle(Gauge::Style::BAR);
         meter->setValue(held[i]);
         meter->setUnit("%"_s);
         meter->addBand(85.0_sd, 100.0_sd, Color::of(0.90_sd, 0.30_sd, 0.30_sd));
         column->addChild(SafePointer<Component>(meter));
      }
      return(SafePointer<Component>(column));
   }

   /** @brief A week of hours: the cell is the reading, the colour is the value. */
   static SafePointer<Component> heat() {
      SafePointer<Chart>         chart = SafePointer<Chart>::create();
      SafePointer<HeatMapSeries> grid  =
         SafePointer<HeatMapSeries>::create("requests"_s, 24_si, 7_si);

      for (sint day = 0_si; day < 7_si; ++day) {
         for (sint hour = 0_si; hour < 24_si; ++hour) {
            // Busy in office hours, quieter at the weekend, and one hour of
            // Thursday left unmeasured so the blank cell is visible.
            if (day == 3_si && hour == 14_si) {
               continue;
            }
            const sdouble office = Math::max(0.0_sd,
                                             Math::sin((static_cast<sdouble>(hour) - 6.0_sd) /
                                                       12.0_sd * Math::PI));
            const sdouble week = day >= 5_si ? 0.35_sd : 1.0_sd;

            grid->setValue(hour, day, office * week * 100.0_sd +
                           static_cast<sdouble>((hour * 7_si + day) % 11_si));
         }
      }
      grid->setScale(Color::of(0.94_sd, 0.96_sd, 0.99_sd), Color::of(0.05_sd, 0.20_sd, 0.55_sd));

      SafePointer<NumericAxis>  hours = SafePointer<NumericAxis>::create(-0.5_sd, 23.5_sd);
      SafePointer<CategoryAxis> days  = SafePointer<CategoryAxis>::create(
         Array<String>::of("Mon"_s, "Tue"_s, "Wed"_s, "Thu"_s,
                           "Fri"_s, "Sat"_s, "Sun"_s));

      // Cells fill the plot, so grid lines would only be drawn under them.
      hours->setGridShown(false);
      days->setGridShown(false);
      chart->setXAxis(SafePointer<Axis>(hours));
      chart->setYAxis(SafePointer<Axis>(days));
      chart->addSeries(SafePointer<Series>(grid));
      chart->setLegendVisible(false);
      return(SafePointer<Component>(chart));
   }

   /** @brief Four numbers a day, which a line of closing prices cannot say. */
   static SafePointer<Component> candles() {
      SafePointer<Chart>             chart  = SafePointer<Chart>::create();
      SafePointer<CandlestickSeries> prices =
         SafePointer<CandlestickSeries>::create("SRSH"_s);
      sdouble last = 104.0_sd;

      for (sint i = 0_si; i < 22_si; ++i) {
         const sdouble drift = Math::sin(static_cast<sdouble>(i) / 2.4_sd) * 3.4_sd +
                               Math::sin(static_cast<sdouble>(i) / 6.1_sd) * 2.2_sd;
         const sdouble open  = last;
         const sdouble close = open + drift;
         const sdouble high  = Math::max(open, close) +
                               Math::abs(Math::sin(static_cast<sdouble>(i))) * 1.8_sd;
         const sdouble low = Math::min(open, close) -
                             Math::abs(Math::cos(static_cast<sdouble>(i))) * 1.8_sd;

         prices->append(open, high, low, close);
         last = close;
      }
      chart->addSeries(SafePointer<Series>(prices));
      chart->setLegendVisible(false);
      return(SafePointer<Component>(chart));
   }

   /** @brief One box a release: the middle half, the whiskers, the strays. */
   static SafePointer<Component> boxes() {
      SafePointer<Chart>         chart  = SafePointer<Chart>::create();
      SafePointer<BoxPlotSeries> spread = SafePointer<BoxPlotSeries>::create(
         "response time"_s);

      for (sint release = 0_si; release < 4_si; ++release) {
         DynamicArray<sdouble> readings;

         for (sint i = 0_si; i < 40_si; ++i) {
            readings.add(28.0_sd - static_cast<sdouble>(release) * 3.0_sd +
                         Math::abs(Math::sin(static_cast<sdouble>(i * 7_si + release))) *
                         12.0_sd);
         }
         // One request in every release went badly: an outlier, which is a
         // point the whiskers must not be stretched to reach.
         readings.add(90.0_sd + static_cast<sdouble>(release) * 6.0_sd);

         DynamicArray<sdouble> valuesBuffer(readings.size());

         for (sint i = 0_si; i < readings.size(); ++i) {
            valuesBuffer.add(readings[i]);
         }
         Array<sdouble> values = valuesBuffer.releaseAsArray();
         spread->addSamples(values);
      }
      chart->setXAxis(SafePointer<Axis>(SafePointer<CategoryAxis>::create(
                                           Array<String>::of("1.0"_s, "1.1"_s,
                                                             "1.2"_s, "1.3"_s))));
      chart->addSeries(SafePointer<Series>(spread));
      chart->setLegendVisible(false);
      return(SafePointer<Component>(chart));
   }

   /** @brief A whole shared out by area, where a pie would have too many slices. */
   static SafePointer<Component> treemap() {
      SafePointer<Treemap> map = SafePointer<Treemap>::create();

      map->setItems(Array<String>::of("photos"_s, "video"_s, "code"_s,
                                      "music"_s, "mail"_s, "builds"_s,
                                      "caches"_s, "documents"_s,
                                      "downloads"_s, "other"_s),
                    Array<sdouble>::of(412.0_sd, 306.0_sd, 96.0_sd, 180.0_sd, 44.0_sd,
                                       128.0_sd, 74.0_sd, 38.0_sd, 61.0_sd, 12.0_sd));
      return(SafePointer<Component>(map));
   }

private:
   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief One panel in a box with a line about it, sized to share a row. */
   static SafePointer<Component> panel(const String& says, SafePointer<Component> content) {
      SafePointer<Column> column = SafePointer<Column>::create(4.0_sd);
      SafePointer<Column> box    = SafePointer<Column>::create(0.0_sd);

      content->setLayoutParameters(content->layoutParameters().withGrow(1.0_sd)
                                   .withShrink(1.0_sd));
      box->setLayoutParameters(box->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      box->addChild(content);
      column->addChild(SafePointer<Component>(note(says)));
      column->addChild(SafePointer<Component>(box));
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd)
                                  .withShrink(1.0_sd));
      return(SafePointer<Component>(column));
   }

   static SafePointer<Component> row(SafePointer<Component> first, SafePointer<Component> second,
                                     SafePointer<Component> third) {
      SafePointer<Row> made = SafePointer<Row>::create(12.0_sd);

      made->setLayoutParameters(made->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      made->addChild(first);
      made->addChild(second);
      made->addChild(third);
      return(SafePointer<Component>(made));
   }
};
} // namespace com::example::ui::charts

SRISHTI_UI_MAIN(com::example::ui::charts::ChartDashboardDemo)
