/*
 * One named icon drawn through the toolkit's own icon path, at a size, in the theme's ink.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_ICONSWATCH_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_ICONSWATCH_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"

namespace com::example::iconplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/**
 * @brief One icon, by its registered name, drawn at a size in the theme's
 *        text ink, centred in whatever room it is given.
 *
 * @details It draws through `Icon::named(name).paint()` -- the path every
 * control's icon takes -- so what it shows is what a button or a tab shows:
 * the registry resolves the name at each paint, a theme variant replaces the
 * plain registration while its theme is in force, and an override of a
 * built-in name shows at the next paint. It parses and rasterises nothing of
 * its own. It asks for a square of its size. It is a UI-thread object, as
 * every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<IconSwatch> swatch = SafePointer<IconSwatch>::create("demo.save"_s, 24.0_sd);
 *   swatch->setIconSize(48.0_sd);   // drawn twice the size from the next paint
 * @endcode
 *
 * @since SCPP1.0
 */
class IconSwatch final : public Component {
public:

   /**
    * @brief Creates a swatch drawing @p name at @p size pixels.
    * @param name The icon's registered or built-in name.
    * @param size The side of the square it is drawn in, in pixels.
    * @par Usage
    * @code
    *   SafePointer<IconSwatch>::create("srishti.close"_s, 16.0_sd);
    * @endcode
    */
   IconSwatch(String name, sdouble size);

   /**
    * @brief Creates the null-state swatch.
    * @param value The null marker.
    */
   IconSwatch(snull value);

   /// Destroys the swatch.
   ~IconSwatch() override;

   /**
    * @brief Draws @p name from the next paint.
    * @param name The icon's registered or built-in name.
    * @par Usage
    * @code
    *   swatch->setIconName("demo.logo"_s);
    * @endcode
    */
   void setIconName(String name);

   /**
    * @brief Returns the name drawn.
    * @return The icon's name.
    * @par Usage
    * @code
    *   swatch->iconName();   // "demo.save"
    * @endcode
    */
   String iconName() const;

   /**
    * @brief Draws the icon at @p size pixels, and asks for that much room.
    * @param size The side of the square, in pixels.
    * @par Usage
    * @code
    *   swatch->setIconSize(64.0_sd);
    * @endcode
    */
   void setIconSize(sdouble size);

   /**
    * @brief Returns the size the icon is drawn at.
    * @return The side of the square, in pixels.
    * @par Usage
    * @code
    *   swatch->iconSize();   // 24.0
    * @endcode
    */
   sdouble iconSize() const;

   /**
    * @brief Asks for at least a @p side square, whatever the icon's size, the icon centred in it.
    * @details Swatches of several sizes given one room line their icons up on
    *          one row of centres, and a swatch whose size changes does not move
    *          what is laid out beside it.
    * @param side The least side of the square it asks for, in pixels; 0 for none.
    * @par Usage
    * @code
    *   swatch->setLeastRoom(64.0_sd);
    * @endcode
    */
   void setLeastRoom(sdouble side);

   /**
    * @brief Draws the room as a framed panel under the icon, or not.
    * @details A preview stands apart from the facts beside it on a panel of
    *          the control fill, outlined as a control is.
    * @param framed `true` to draw the panel.
    * @par Usage
    * @code
    *   swatch->setFramed(true);
    * @endcode
    */
   void setFramed(sbool framed);

   /**
    * @brief Returns whether this is the null-state swatch.
    * @return `true` for the swatch made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      String  dName;
      sdouble dSize   = 24.0_sd;
      sdouble dRoom   = 0.0_sd;
      sbool   dFramed = false;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::iconplayground

#endif
