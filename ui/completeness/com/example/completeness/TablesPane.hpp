/*
 * The playground tab of Tables and trees: merged cells, a block of tree cells, a rubber band.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_TABLESPANE_HPP
#define COM_EXAMPLE_COMPLETENESS_TABLESPANE_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground tab of Tables and trees: merged cells, a block of tree cells, a rubber band.
 * @since SCPP1.0
 */
class TablesPane final {
public:

   /**
    * @brief Tables and trees: merged cells, a block of tree cells, a rubber band.
    * @param log Where the tab notes what the reader did.
    * @return The tab.
    * @par Usage
    * @code
    *   SafePointer<Component> tab = TablesPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(PlaygroundLog log);

   TablesPane() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_TABLESPANE_HPP
