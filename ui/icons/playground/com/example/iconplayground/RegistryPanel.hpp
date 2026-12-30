/*
 * What registration does: a theme variant, and the toolkit's own glyphs replaced and restored.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_REGISTRYPANEL_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_REGISTRYPANEL_HPP

#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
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
 * @brief What registering a name does, live: the logo's art for each theme,
 *        and two of the toolkit's own glyphs -- the close cross and the
 *        dropdown chevron -- replaced by registering their built-in names,
 *        then restored by removing the registrations, each behind a switch
 *        and a status row that draws what the name resolves to now.
 *
 * @details A replacement shows everywhere the toolkit draws that glyph, at
 * once: in the closable tabs that were already open, in tabs added after it,
 * in the gallery's tile and in every dropdown in the window -- the size
 * chooser included -- because each draws through `Icon::named()` of the
 * built-in name and the registry repaints every open window when it changes.
 * Removing the registration falls back to the toolkit's glyph the same way.
 * The panel says, for each name, what the registry resolves it to now, and
 * tells its listener after each change so the rest of the playground can say
 * so too. It is a UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<RegistryPanel> registry = SafePointer<RegistryPanel>::create(
 *      Function<void()>([]() { System::out.println("the registry changed"_s); }));
 * @endcode
 *
 * @since SCPP1.0
 */
class RegistryPanel final : public Container {
public:

   /**
    * @brief Creates the panel, every glyph the toolkit's own.
    * @param changed Called after the panel replaces or restores a glyph.
    * @par Usage
    * @code
    *   SafePointer<RegistryPanel>::create(Function<void()>([]() {}));
    * @endcode
    */
   explicit RegistryPanel(Function<void()> changed);

   /**
    * @brief Creates the null-state panel.
    * @param value The null marker.
    */
   RegistryPanel(snull value);

   /// Destroys the panel.
   ~RegistryPanel() override;

   /**
    * @brief Says again what each name resolves to: after a theme change, say.
    * @par Usage
    * @code
    *   registry->refresh();
    * @endcode
    */
   void refresh();

   /**
    * @brief Returns whether this is the null-state panel.
    * @return `true` for the panel made with `null`.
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

   /// Makes built-in glyph @p which (0 the close cross, 1 the dropdown chevron) what its switch says.
   static void toggle(WeakPointer<Data> weak, sint which);

   /// Says what each name resolves to now.
   static void describe(SafePointer<Data> data);
};
} // namespace com::example::iconplayground

#endif
