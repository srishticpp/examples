/*
 * The icon sizes the playground previews, from 12 to 64 pixels.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_ICONSIZES_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_ICONSIZES_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::iconplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The sizes an icon is previewed at: 12, 16, 20, 24, 32, 48 and 64
 *        pixels, the sizes toolkits draw icons at from a dense list to a
 *        launcher.
 *
 * @details A static-only utility. The playground opens at `DEFAULT_INDEX`,
 * 24 pixels, the size a toolbar draws its icons at.
 *
 * @par Usage
 * @code
 *   IconSizes::all()[IconSizes::DEFAULT_INDEX];   // 24.0
 *   IconSizes::labels()[0_si];                     // "12 px"
 * @endcode
 *
 * @since SCPP1.0
 */
class IconSizes final {
public:

   /// Where 24 pixels, the size the playground opens at, sits among them.
   static constexpr sint DEFAULT_INDEX = 3_si;

   /**
    * @brief Returns every size, smallest first.
    * @return The sizes in pixels.
    * @par Usage
    * @code
    *   IconSizes::all().length();   // 7
    * @endcode
    */
   static Array<sdouble> all();

   /**
    * @brief Returns each size as a chooser shows it.
    * @return `"12 px"` through `"64 px"`, in the order of `all()`.
    * @par Usage
    * @code
    *   IconSizes::labels()[IconSizes::DEFAULT_INDEX];   // "24 px"
    * @endcode
    */
   static Array<String> labels();

private:
   IconSizes() = delete;
};
} // namespace com::example::iconplayground

#endif
