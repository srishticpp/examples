/*
 * The playground tab of Window kinds and an MDI area.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_WINDOWSPANE_HPP
#define COM_EXAMPLE_COMPLETENESS_WINDOWSPANE_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground tab of Window kinds and an MDI area.
 * @since SCPP1.0
 */
class WindowsPane final {
public:

   /**
    * @brief Window kinds and an MDI area.
    * @param log Where the tab notes what the reader did.
    * @return The tab.
    * @par Usage
    * @code
    *   SafePointer<Component> tab = WindowsPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(PlaygroundLog log);

private:

   /**
    * @brief Where a window an owner opens goes: over the owner, at a fraction of the room it leaves.
    * @details A window's bounds are on the screen, so fixed numbers put a palette at the screen's
    * corner wherever the window that opened it stands. 0 puts the new window against the owner's
    * left or top edge, 1 against its right or bottom edge, 0.5 in the middle.
    * @param owner The window opening another.
    * @param across Where across the owner, from 0 to 1.
    * @param down Where down the owner, from 0 to 1.
    * @param size The new window's size.
    * @return The new window's outer bounds.
    * @par Usage
    * @code
    *   Rectangle centred = WindowsPane::overOwner(main, 0.5_sd, 0.5_sd, Size(320.0_sd, 120.0_sd));
    * @endcode
    */
   static com::srishticpp::ui::geometry::Rectangle overOwner(const com::srishticpp::ui::Window& owner, sdouble across,
                                                             sdouble down, com::srishticpp::ui::geometry::Size size);

   WindowsPane() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_WINDOWSPANE_HPP
