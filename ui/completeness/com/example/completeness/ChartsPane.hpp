/*
 * The playground tab of Charts: a spline, a secondary and a logarithmic axis, radar and polar charts.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_CHARTSPANE_HPP
#define COM_EXAMPLE_COMPLETENESS_CHARTSPANE_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground tab of Charts: a spline, a secondary and a logarithmic axis, radar and polar charts.
 * @since SCPP1.0
 */
class ChartsPane final {
public:

   /**
    * @brief Charts: a spline, a secondary and a logarithmic axis, radar and polar charts.
    * @param log Where the tab notes what the reader did.
    * @return The tab.
    * @par Usage
    * @code
    *   SafePointer<Component> tab = ChartsPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(PlaygroundLog log);

   ChartsPane() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_CHARTSPANE_HPP
