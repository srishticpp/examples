// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Charts: a spline, a secondary and a logarithmic axis, radar and polar charts.
#include "com/example/completeness/ChartsPane.hpp"
#include "com/example/completeness/PaneSupport.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::completeness {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::chart;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::state;

SafePointer<Component> ChartsPane::make(PlaygroundLog log) {
   SafePointer<Chart>      weather = SafePointer<Chart>::create("Weather: heat (left) and rain (right)"_s);
   SafePointer<LineSeries> heat    = SafePointer<LineSeries>::create(
      "Heat"_s, Array<sdouble>::of(4.0_sd, 7.0_sd, 12.0_sd, 17.0_sd, 21.0_sd, 19.0_sd, 13.0_sd, 6.0_sd));
   SafePointer<LineSeries> rain = SafePointer<LineSeries>::create(
      "Rain"_s, Array<sdouble>::of(80.0_sd, 60.0_sd, 45.0_sd, 20.0_sd, 10.0_sd, 30.0_sd, 70.0_sd, 95.0_sd));

   rain->setOnSecondaryAxis(true);
   heat->setSmooth(true);
   weather->addSeries(SafePointer<Series>(heat));
   weather->addSeries(SafePointer<Series>(rain));
   weather->yAxis()->setTitle("°C"_s);
   SafePointer<Axis> rainAxis = SafePointer<Axis>(SafePointer<NumericAxis>::create());

   rainAxis->setTitle("mm"_s);
   weather->setSecondaryYAxis(rainAxis);

   SafePointer<Chart>      latency = SafePointer<Chart>::create("Latency on a logarithmic axis"_s);
   SafePointer<LineSeries> spread  = SafePointer<LineSeries>::create(
      "p99 (ms)"_s, Array<sdouble>::of(0.4_sd, 2.0_sd, 15.0_sd, 90.0_sd, 600.0_sd, 2500.0_sd));

   spread->setMarkersShown(true);
   latency->addSeries(SafePointer<Series>(spread));
   latency->setYAxis(SafePointer<Axis>(SafePointer<LogarithmicAxis>::create()));

   SafePointer<RadarChart> radar = SafePointer<RadarChart>::create("Laptops"_s);

   radar->setCategories(Array<String>::of("Speed"_s, "Battery"_s, "Weight"_s, "Screen"_s, "Price"_s));
   (void)radar->addSeries("Air"_s, Array<sdouble>::of(7.0_sd, 9.0_sd, 9.0_sd, 6.0_sd, 7.0_sd));
   (void)radar->addSeries("Pro"_s, Array<sdouble>::of(9.0_sd, 7.0_sd, 5.0_sd, 9.0_sd, 4.0_sd));
   radar->setMaximum(10.0_sd);

   SafePointer<PolarChart> wind = SafePointer<PolarChart>::create("Wind by direction"_s);
   const sint gusts             = wind->addSeries("Gusts"_s);
   const sint calm = wind->addSeries("Calm days"_s);

   for (sint i = 0_si; i < 8_si; ++i) {
      wind->append(gusts, 45.0_sd * static_cast<sdouble>(i), 12.0_sd + 10.0_sd * Math::abs(Math::sin(i * 0.8_sd)));
      wind->append(calm, 45.0_sd * static_cast<sdouble>(i) + 20.0_sd, 3.0_sd + static_cast<sdouble>(i % 3));
   }
   wind->setSeriesClosed(gusts, true);
   wind->setSeriesJoined(calm, false);
   wind->setAngularStep(45.0_sd);
   wind->setAngleLabelFormatter(Function<String(sdouble)>([](sdouble degrees) {
         const Array<String> points = Array<String>::of("N"_s, "NE"_s, "E"_s, "SE"_s, "S"_s, "SW"_s, "W"_s, "NW"_s);

         return(points[static_cast<sint>(Math::round(degrees / 45.0_sd)) % 8_si]);
      }));

   SafePointer<CheckBox> smooth = SafePointer<CheckBox>::create("Smooth heat line"_s);

   smooth->setSelected(true);
   auto onSmooth = Function<void()>([smooth, heat, log]() mutable {
         heat->setSmooth(smooth->isSelected());
         log.note(smooth->isSelected() ? "Heat drawn as a spline"_s : "Heat drawn as straight segments"_s);
      });

   (void)smooth->addEventListener(EventType::VALUE_CHANGED, PaneSupport::onEvent(onSmooth));
   SafePointer<CheckBox> secondary = SafePointer<CheckBox>::create("Rain on its own axis"_s);

   secondary->setSelected(true);
   auto onSecondary = Function<void()>([secondary, rain, weather, rainAxis, log]() mutable {
         // The right axis stands only while rain is read on it: an axis no series uses would show a scale of
         // nothing, 0 to 1 in millimetres.
         rain->setOnSecondaryAxis(secondary->isSelected());
         weather->setSecondaryYAxis(secondary->isSelected() ? rainAxis : SafePointer<Axis>(null));
         log.note(secondary->isSelected() ? "Rain read on the right axis"_s : "Rain shares the left axis"_s);
      });

   (void)secondary->addEventListener(EventType::VALUE_CHANGED, PaneSupport::onEvent(onSecondary));

   SafePointer<Row>    top   = SafePointer<Row>::create(12.0_sd);
   SafePointer<Row>    lower = SafePointer<Row>::create(12.0_sd);
   SafePointer<Column> grid  = SafePointer<Column>::create(12.0_sd);

   top->addChild(PaneSupport::grown(SafePointer<Component>(weather)));
   top->addChild(PaneSupport::grown(SafePointer<Component>(latency)));
   lower->addChild(PaneSupport::grown(SafePointer<Component>(radar)));
   lower->addChild(PaneSupport::grown(SafePointer<Component>(wind)));
   grid->addChild(PaneSupport::grown(SafePointer<Component>(top)));
   grid->addChild(PaneSupport::grown(SafePointer<Component>(lower)));
   SafePointer<Row> options = SafePointer<Row>::create(16.0_sd);

   options->addChild(SafePointer<Component>(smooth));
   options->addChild(SafePointer<Component>(secondary));
   SafePointer<Column> page = SafePointer<Column>::create(10.0_sd);

   // A little room under the tab strip, which the first row would otherwise touch.
   options->setLayoutParameters(options->layoutParameters().withMargin(Insets(10.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   page->addChild(SafePointer<Component>(options));
   page->addChild(PaneSupport::grown(SafePointer<Component>(grid)));
   return(SafePointer<Component>(page));
}
} // namespace com::example::completeness
