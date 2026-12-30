// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's charts page.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_CHARTSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_CHARTSCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/chart/Chart.hpp"
#include "com/srishticpp/ui/chart/Chart3D.hpp"
#include "com/srishticpp/ui/chart/Gauge.hpp"
#include "com/srishticpp/ui/control/ListModel.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/scene3d/Vector3.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::chart::Chart;
using com::srishticpp::ui::chart::Chart3D;
using com::srishticpp::ui::chart::Gauge;
using com::srishticpp::ui::control::ListModel;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::scene3d::Vector3;
/// @endcond

/**
 * The charts page's controller. Every chart on the page draws data the document binds to a property here, one of every
 * kind of series: a line's readings, an area's points, bars that follow a list model, a scatter's points and weights,
 * a histogram's measurements, a 3D grid, 3D points and a surface's three values, a pie's and a treemap's names and
 * values, a radar's scores and a polar chart's readings. The CPU reading a slider moves is a gauge's, the 3D chart's
 * zoom is bound both ways, and a button streams the reading into the line, the bars and the sparkline. Reset puts
 * every source back, and every change to one is logged.
 */
class ChartsController : public PlaygroundBench {
public:
   ChartsController();

   /// Closes the log's observers of the sources and lets the bars' model go.
   ~ChartsController() override;

   /// The CPU reading: the slider's both ways, the gauge's one way.
   Property<sdouble> cpuProperty();

   /// The readings the line and the sparkline draw, one way.
   Property<Array<sdouble> > historyProperty();

   /// The 3D chart's zoom, both ways.
   Property<sdouble> nearnessProperty();

   /// The area's points, each at its own hour.
   Property<Array<Point> > memoryProperty();

   /// The list of numbers the disk bars follow: a reading added is one bar more, and nothing else is read again.
   Property<SafePointer<ListModel<Double> > > diskProperty();

   /// The scatter's points.
   Property<Array<Point> > samplesProperty();

   /// The scatter's weights, one per point.
   Property<Array<sdouble> > sizesProperty();

   /// The histogram's measurements.
   Property<Array<sdouble> > latenciesProperty();

   /// The 3D bars' grid, a row per year.
   Property<Array<Array<sdouble> > > unitsProperty();

   /// The 3D scatter's points.
   Property<Array<Vector3> > cloudProperty();

   /// The surface's positions across.
   Property<Array<sdouble> > acrossProperty();

   /// The surface's positions into the depth.
   Property<Array<sdouble> > depthProperty();

   /// The surface's heights, a row per depth.
   Property<Array<Array<sdouble> > > heightsProperty();

   /// The pie's slice names.
   Property<Array<String> > browsersProperty();

   /// The pie's slice values.
   Property<Array<sdouble> > sharesProperty();

   /// The treemap's tile names.
   Property<Array<String> > foldersProperty();

   /// The treemap's tile values.
   Property<Array<sdouble> > sizesOnDiskProperty();

   /// The radar's scores, a row per model.
   Property<Array<Array<sdouble> > > scoresProperty();

   /// The polar chart's readings, a row per series, each an angle and a speed.
   Property<Array<Array<Point> > > windProperty();

   /// The line chart, whose zoom and pan Reset puts back.
   SafePointer<Chart> chart() const;

   /// Injection point of the line chart.
   void setChart(SafePointer<Chart> value);

   /// The 3D chart, whose camera Reset turns back.
   SafePointer<Chart3D> solid() const;

   /// Injection point of the 3D chart.
   void setSolid(SafePointer<Chart3D> value);

   /// The gauge, whose look Gauge style turns through.
   SafePointer<Gauge> gauge() const;

   /// Injection point of the gauge.
   void setGauge(SafePointer<Gauge> value);

   /// Turns the gauge to its next look -- a needle, an arc, a bar -- so its track is seen in each.
   void nextGaugeStyle();

   /// An axis label: the value and a percent sign.
   String percent(sdouble value);

   /// Streams the CPU reading into the line, the sparkline and the disk bars.
   void addReading();

   /// Reshapes the data of every chart at once, so each is seen to follow its source.
   void shuffle();

protected:
   void resetValues() override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_CHARTSCONTROLLER_HPP
