// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartAxesController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's chart axes page.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_CHARTAXESCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_CHARTAXESCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/chart/Chart.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::chart::Chart;
/// @endcond

/**
 * The chart axes page's controller: the axes' label formatters the document names, and the handler that adds a
 * point to the logarithmic chart's scatter series and a sample to the histogram, which Reset takes back. The bar, the
 * log and Reset are the bench's.
 */
class ChartAxesController : public PlaygroundBench {
public:
   ChartAxesController();

   /// The logarithmic chart, whose scatter series a point is added to.
   SafePointer<Chart> logChart() const;

   /// Injection point of the logarithmic chart.
   void setLogChart(SafePointer<Chart> value);

   /// The histogram's chart, whose series a sample is added to.
   SafePointer<Chart> histogramChart() const;

   /// Injection point of the histogram's chart.
   void setHistogramChart(SafePointer<Chart> value);

   /// The date axis's label: "Jan 3" for a time in the first week of January 2026, the day otherwise.
   String dayLabel(slong millis);

   /// The logarithmic axis's label: "10k" for 10000, "100" for 100.
   String thousands(sdouble value);

   /// Adds a point to the logarithmic chart, within its axes, and a sample to the histogram.
   void addPoint();

protected:
   void resetValues() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_CHARTAXESCONTROLLER_HPP
