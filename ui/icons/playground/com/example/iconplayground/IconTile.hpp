/*
 * One icon in the gallery: drawn at the chosen size over its name; a click selects it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_ICONTILE_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_ICONTILE_HPP

#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/event/Event.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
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
 * @brief One icon in the gallery: the icon drawn at the chosen size, its
 *        short name under it, on a rounded tile that lights under the pointer
 *        and is outlined in the accent while selected. A click selects it.
 *
 * @details A name whose resource the registry could not read draws nothing;
 * its tile carries the toolkit's warning glyph in its corner, read from
 * `IconRegistry::describe()`, which loads nothing. Every tile of one size is the same size, so the gallery's wrapping
 * layout lines them up in even rows; the tile grows with the icon, so a
 * 64-pixel icon still has room around it. It is a UI-thread object, as every
 * component is.
 *
 * @par Usage
 * @code
 *   SafePointer<IconTile> tile = SafePointer<IconTile>::create("demo.save"_s, 24.0_sd,
 *      Function<void()>([]() { System::out.println("chosen"_s); }));
 *   tile->setSelected(true);   // outlined in the accent
 * @endcode
 *
 * @since SCPP1.0
 */
class IconTile final : public Container {
public:

   /**
    * @brief Creates a tile for @p name, drawn at @p size pixels.
    * @param name The icon's registered or built-in name.
    * @param size The icon's size, in pixels.
    * @param chosen Called when the tile is clicked.
    * @par Usage
    * @code
    *   SafePointer<IconTile>::create("srishti.close"_s, 24.0_sd, Function<void()>([]() {}));
    * @endcode
    */
   IconTile(String name, sdouble size, Function<void()> chosen);

   /**
    * @brief Creates the null-state tile.
    * @param value The null marker.
    */
   IconTile(snull value);

   /// Destroys the tile.
   ~IconTile() override;

   /**
    * @brief Returns the name of the icon the tile shows.
    * @return The icon's registered or built-in name.
    * @par Usage
    * @code
    *   tile->iconName();   // "demo.save"
    * @endcode
    */
   String iconName() const;

   /**
    * @brief Outlines the tile in the accent, or stops.
    * @param selected `true` while it is the selected icon.
    * @par Usage
    * @code
    *   tile->setSelected(true);
    * @endcode
    */
   void setSelected(sbool selected);

   /**
    * @brief Returns whether the tile is outlined as selected.
    * @return `true` while selected.
    * @par Usage
    * @code
    *   tile->isSelected();   // false until setSelected(true)
    * @endcode
    */
   sbool isSelected() const;

   /**
    * @brief Draws the icon at @p size pixels, the tile growing with it.
    * @param size The icon's size, in pixels.
    * @par Usage
    * @code
    *   tile->setIconSize(48.0_sd);
    * @endcode
    */
   void setIconSize(sdouble size);

   /**
    * @brief Returns whether this is the null-state tile.
    * @return `true` for the tile made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the icon and its name in place as children, once a handle owns the tile.
   void attach();

   /// Lights the tile under the pointer, or stops; the event names the tile to repaint.
   static void hover(WeakPointer<Data> weak, SafePointer<com::srishticpp::ui::event::Event> event, sbool hovered);
};
} // namespace com::example::iconplayground

#endif
