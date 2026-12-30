/*
 * The selected icon at the chosen size, what it resolves to now, and the icon at every size.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_SELECTIONPREVIEW_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_SELECTIONPREVIEW_HPP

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
 * @brief The selected icon, said three ways: drawn at 64 pixels on a framed
 *        panel beside its name and what it is, then drawn at every size the
 *        playground offers, side by side -- the gallery's size marked -- so a
 *        glyph that blurs at 12 pixels or thins at 64 shows against its
 *        neighbours.
 *
 * @details What the icon is comes from the registry as it stands --
 * `IconRegistry::resolve()` under the theme in force -- so a name whose dark
 * variant is in force says so, and a built-in name the application overrode
 * says it is an SVG. Call `show()` again after anything that changes that:
 * another icon, another size, another theme. It is a UI-thread object, as
 * every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<SelectionPreview> preview = SafePointer<SelectionPreview>::create();
 *   preview->show("demo.save"_s, 24.0_sd);
 * @endcode
 *
 * @since SCPP1.0
 */
class SelectionPreview final : public Container {
public:

   /**
    * @brief Creates the preview, showing nothing until `show()`.
    * @par Usage
    * @code
    *   SafePointer<SelectionPreview>::create();
    * @endcode
    */
   SelectionPreview();

   /**
    * @brief Creates the null-state preview.
    * @param value The null marker.
    */
   SelectionPreview(snull value);

   /// Destroys the preview.
   ~SelectionPreview() override;

   /**
    * @brief Shows @p name as the registry resolves it now: at 64 pixels on a
    *        framed panel, and at every size, @p size marked among them.
    * @param name The icon's registered or built-in name.
    * @param size The size the gallery draws it at, in pixels.
    * @par Usage
    * @code
    *   preview->show("demo.logo"_s, 48.0_sd);
    * @endcode
    */
   void show(const String& name, sdouble size);

   /**
    * @brief Returns whether this is the null-state preview.
    * @return `true` for the preview made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the content in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::iconplayground

#endif
