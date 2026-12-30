// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// One theme colour token drawn as the colour it is, with its name beside it,
// so the theming example can show what a mode actually changes.
#pragma once

#ifndef COM_EXAMPLE_UI_THEMING_SWATCH_HPP
#define COM_EXAMPLE_UI_THEMING_SWATCH_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::theming {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::theme;
/// @endcond

/**
 * @brief One token, drawn as the colour it is with its name beside it.
 *
 * @details The colour is read from the current theme on every paint, so a
 * swatch follows a change of mode or accent without being told.
 */
class Swatch final : public Component {
public:

   /**
    * @brief Makes a swatch for @p token, labelled @p name.
    *
    * @param token the theme colour the swatch shows
    * @param name the text drawn beside the colour
    */
   Swatch(ThemeColorToken token, String name);

   /** @brief Makes the null-state swatch. */
   Swatch(snull);

   ~Swatch() override = default;

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      ThemeColorToken dToken{ ThemeColorToken::TEXT };
      String          dName;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::theming

#endif // COM_EXAMPLE_UI_THEMING_SWATCH_HPP
