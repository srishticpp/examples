/*
 * The playground tab of Miller columns over a tree.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_COLUMNSPANE_HPP
#define COM_EXAMPLE_COMPLETENESS_COLUMNSPANE_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground tab of Miller columns over a tree.
 * @since SCPP1.0
 */
class ColumnsPane final {
public:

   /**
    * @brief Miller columns over a tree.
    * @param log Where the tab notes what the reader did.
    * @return The tab.
    * @par Usage
    * @code
    *   SafePointer<Component> tab = ColumnsPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(PlaygroundLog log);

   ColumnsPane() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_COLUMNSPANE_HPP
