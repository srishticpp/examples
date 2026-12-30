// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartsPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's charts page: document, registrations, window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_CHARTSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_CHARTSPAGE_HPP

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
 * The charts of P8 batch 14 declared in markup: a line, area and bar chart with its axes and series and an annotation,
 * a 3D bar chart whose zoom is bound both ways, a gauge following a slider's reading, a pie, a polar chart, a radar
 * chart, a sparkline following the controller's history, and a treemap. The bench switches direction, theme, style
 * sheet, the enabled state and reduced motion, and Reset puts everything back. A static-only class.
 */
class ChartsPage final {
public:
   ChartsPage() = delete;

   /// Names the application. Later calls do nothing.
   static void prepareApplication();

   /// The page's document.
   static String document();

   /// The page's style sheet: the charts' grounds, frames and inks.
   static String styleSheet();

   /// The size the window asks to open at.
   static Size openingSize();

   /// Opens the loaded document's window at openingSize().
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_CHARTSPAGE_HPP
