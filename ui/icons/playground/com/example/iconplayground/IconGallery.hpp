/*
 * Every icon the playground knows, as tiles: the application's, then the toolkit's own.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_ICONGALLERY_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_ICONGALLERY_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::iconplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
/// @endcond

/**
 * @brief Every icon the playground knows, as tiles in two sections: the
 *        names the application registered, then the toolkit's built-in
 *        glyphs under their `"srishti."` names.
 *
 * @details The application's section is read from `IconRegistry::names()`,
 * so it lists what is registered rather than what the playground meant to
 * register. Each section wraps its tiles to the width it is given. One tile
 * at a time is selected; a click on another selects it and tells the
 * gallery's listener its name. It is a UI-thread object, as every component
 * is.
 *
 * @par Usage
 * @code
 *   SafePointer<IconGallery> gallery = SafePointer<IconGallery>::create(24.0_sd,
 *      Function<void(String)>([](String name) { System::out.println(name); }));
 *   gallery->select("demo.save"_s);
 *   gallery->setIconSize(48.0_sd);   // every tile redrawn at 48 pixels
 * @endcode
 *
 * @since SCPP1.0
 */
class IconGallery final : public Container {
public:

   /**
    * @brief Creates the gallery, every icon drawn at @p size pixels.
    * @param size The icons' size, in pixels.
    * @param chosen Called with an icon's name when its tile is clicked.
    * @par Usage
    * @code
    *   SafePointer<IconGallery>::create(24.0_sd, Function<void(String)>([](String) {}));
    * @endcode
    */
   IconGallery(sdouble size, Function<void(String)> chosen);

   /**
    * @brief Creates the null-state gallery.
    * @param value The null marker.
    */
   IconGallery(snull value);

   /// Destroys the gallery.
   ~IconGallery() override;

   /**
    * @brief Outlines @p name's tile as selected, and no other.
    * @param name The icon's name; a name with no tile selects nothing.
    * @par Usage
    * @code
    *   gallery->select("srishti.close"_s);
    * @endcode
    */
   void select(const String& name);

   /**
    * @brief Returns the selected icon's name.
    * @return The name, or a null `String` before one is selected.
    * @par Usage
    * @code
    *   gallery->selected();   // "demo.save"
    * @endcode
    */
   String selected() const;

   /**
    * @brief Draws every icon at @p size pixels.
    * @param size The icons' size, in pixels.
    * @par Usage
    * @code
    *   gallery->setIconSize(16.0_sd);
    * @endcode
    */
   void setIconSize(sdouble size);

   /**
    * @brief Shows only the icons whose name holds @p filter, case aside.
    * @details Only what is shown changes; the registry is read and nothing in
    *          it is opened or changed. A section none of whose icons match is
    *          hidden, heading and all, and a note says when none matches.
    * @param filter The text to look for; blank, or empty, shows every icon.
    * @throws NullPointerException if @p filter is null.
    * @par Usage
    * @code
    *   gallery->setFilter("CHEV"_s);   // the four chevrons
    * @endcode
    */
   void setFilter(const String& filter);

   /**
    * @brief Returns how many icons the filter shows.
    * @return The tiles shown.
    * @par Usage
    * @code
    *   gallery->matchCount();   // 4 under the filter "chev"
    * @endcode
    */
   sint matchCount() const;

   /**
    * @brief Returns how many icons the gallery holds, shown or not.
    * @return Every tile.
    * @par Usage
    * @code
    *   gallery->iconCount();
    * @endcode
    */
   sint iconCount() const;

   /**
    * @brief Builds the tiles again from the names registered now, keeping the size, filter and selection.
    * @details Called after the application registers or removes a name.
    * @par Usage
    * @code
    *   IconLibrary::registerLazily();
    *   gallery->reload();   // demo.lazy has a tile
    * @endcode
    */
   void reload();

   /**
    * @brief Returns whether this is the null-state gallery.
    * @return `true` for the gallery made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the sections in place as children, once a handle owns the gallery.
   void attach();

   /// Builds @p data's sections from the names registered now.
   static void build(SafePointer<Data> data);

   /// Adds a section to @p data's column: @p heading, then a tile for each of @p names.
   static void addSection(SafePointer<Data> data, const String& heading, const Array<String>& names);

   /// Shows the tiles matching @p data's filter, and hides an emptied section.
   static void applyFilter(SafePointer<Data> data);
};
} // namespace com::example::iconplayground

#endif
