/*
 * The playground tab of A page that messages the application.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_BROWSERPANE_HPP
#define COM_EXAMPLE_COMPLETENESS_BROWSERPANE_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground tab of A page that messages the application.
 * @since SCPP1.0
 */
class BrowserPane final {
public:

   /**
    * @brief A page that messages the application.
    * @param log Where the tab notes what the reader did.
    * @return The tab.
    * @par Usage
    * @code
    *   SafePointer<Component> tab = BrowserPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(PlaygroundLog log);

   BrowserPane() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_BROWSERPANE_HPP
