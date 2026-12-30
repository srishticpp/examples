/*
 * The playground tab of The small controls, context help, and a component written out as SVG.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_CONTROLSPANE_HPP
#define COM_EXAMPLE_COMPLETENESS_CONTROLSPANE_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/LcdNumber.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground tab of The small controls, context help, and a component written out as SVG.
 * @since SCPP1.0
 */
class ControlsPane final {
public:

   /**
    * @brief The small controls, context help, and a component written out as SVG.
    * @param log Where the tab notes what the reader did.
    * @param exported What "Export as SVG" writes out.
    * @return The tab.
    * @par Usage
    * @code
    *   SafePointer<Component> tab = ControlsPane::make(log, charts);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(PlaygroundLog log,
                                                           SafePointer<com::srishticpp::ui::Component> exported);

private:

   /**
    * @brief Shows the time on a display, and again half a second later while it lives.
    * @param clock The display, held weakly.
    * @par Usage
    * @code
    *   ControlsPane::tick(WeakPointer<LcdNumber>(clock));
    * @endcode
    */
   static void tick(WeakPointer<com::srishticpp::ui::control::LcdNumber> clock);

   ControlsPane() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_CONTROLSPANE_HPP
