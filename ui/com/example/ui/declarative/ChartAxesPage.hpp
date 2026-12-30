// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartAxesPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's chart axes page: category, date and logarithmic axes, and the histogram,
 *              scatter and 3D scatter and surface series.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_CHARTAXESPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_CHARTAXESPAGE_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The chart axes page: every axis and series tag the charts page leaves out -- CategoryAxis, DateTimeAxis,
 * LogarithmicAxis, HistogramSeries, ScatterSeries, Scatter3DSeries and Surface3DSeries -- each in a chart of its own,
 * with the bench's switches (disabled, theme, right to left, style sheet, reduced motion, Reset), a button that adds
 * a point the controller reads, and the event log. A static-only class.
 */
class ChartAxesPage final {
public:
   ChartAxesPage() = delete;

   /// Names the application. Later calls do nothing.
   static void prepareApplication();

   /// The page's document.
   static String document();

   /// The page's style sheet: the charts' frames and inks.
   static String styleSheet();

   /// The size the window asks to open at: the playground's work area.
   static Size openingSize();

   /// Opens the loaded document's window at openingSize().
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_CHARTAXESPAGE_HPP
