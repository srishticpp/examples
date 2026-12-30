// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartAxesController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's chart axes page.
 */

#include "com/example/ui/declarative/ChartAxesController.hpp"
#include "com/example/ui/declarative/ChartAxesPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/chart/HistogramSeries.hpp"
#include "com/srishticpp/ui/chart/ScatterSeries.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::chart::HistogramSeries;
using com::srishticpp::ui::chart::ScatterSeries;

namespace {
/// Midnight on 1 January 2026, UTC, and one day, in milliseconds.
const slong FIRST_DAY = 1767225600000_sl;
const slong ONE_DAY   = 86400000_sl;
} // namespace

struct ChartAxesController::Data {
   WeakPointer<Chart> dLogChart;
   WeakPointer<Chart> dHistogramChart;
   sint               dAdded { 0_si };

   ScatterSeries *downloads() const {
      const SafePointer<Chart> chart = dLogChart.lock();

      return(chart ? Class::tryCast<ScatterSeries>(chart->seriesAt(0_si).getPointer()) : null);
   }

   HistogramSeries *responses() const {
      const SafePointer<Chart> chart = dHistogramChart.lock();

      return(chart ? Class::tryCast<HistogramSeries>(chart->seriesAt(0_si).getPointer()) : null);
   }
};

ChartAxesController::ChartAxesController()
   : PlaygroundBench(ChartAxesPage::styleSheet()), mData(SafePointer<Data>::create()) {
}

SafePointer<Chart> ChartAxesController::logChart() const {
   return(mData->dLogChart.lock());
}

void ChartAxesController::setLogChart(SafePointer<Chart> value) {
   mData->dLogChart = WeakPointer<Chart>(value);
}

SafePointer<Chart> ChartAxesController::histogramChart() const {
   return(mData->dHistogramChart.lock());
}

void ChartAxesController::setHistogramChart(SafePointer<Chart> value) {
   mData->dHistogramChart = WeakPointer<Chart>(value);
}

String ChartAxesController::dayLabel(slong millis) {
   const slong day = (millis - FIRST_DAY) / ONE_DAY;

   return(day >= 0_sl && day < 31_sl ? String::format("Jan {}"_s, day + 1_sl) : String::format("day {}"_s, day));
}

String ChartAxesController::thousands(sdouble value) {
   return(value >= 1000.0_sd ? String::format("{:.0f}k"_s, value / 1000.0_sd) : String::format("{:.0f}"_s, value));
}

void ChartAxesController::addPoint() {
   ScatterSeries *  points  = mData->downloads();
   HistogramSeries *samples = mData->responses();

   if (points == null || samples == null) {
      return;
   }
   ++mData->dAdded;
   // Inside the chart's fixed x axis, 0 to 6, and spread over three decades of the logarithmic one.
   const sdouble x = 0.5_sd + static_cast<sdouble>((mData->dAdded * 3_si) % 11_si) * 0.5_sd;
   const sdouble y = Math::pow(10.0_sd, 1.0_sd + static_cast<sdouble>(mData->dAdded % 4_si));

   points->append(x, y);
   samples->append(20.0_sd + static_cast<sdouble>(mData->dAdded % 10_si));
   append(String::format("Point {}: ({:.0f}, {:.0f}); {} downloads points, a sample added to the histogram"_s,
                         mData->dAdded, x, y, points->pointCount()));
}

void ChartAxesController::resetValues() {
   ScatterSeries *  points  = mData->downloads();
   HistogramSeries *samples = mData->responses();

   mData->dAdded = 0_si;
   if (points != null) {
      points->clear();
      points->appendAll(Array<sdouble>::of(1.0_sd, 2.0_sd, 3.0_sd, 4.0_sd, 5.0_sd),
                        Array<sdouble>::of(3.0_sd, 40.0_sd, 600.0_sd, 9000.0_sd, 60000.0_sd));
   }
   if (samples != null) {
      samples->setValues(Array<sdouble>::of(12.0_sd, 15.0_sd, 14.0_sd, 18.0_sd, 22.0_sd, 19.0_sd, 25.0_sd, 31.0_sd,
                                            28.0_sd, 17.0_sd, 16.0_sd, 21.0_sd, 24.0_sd, 13.0_sd, 19.0_sd, 20.0_sd,
                                            26.0_sd, 30.0_sd, 35.0_sd, 18.0_sd));
   }
}
} // namespace com::example::ui::declarative
