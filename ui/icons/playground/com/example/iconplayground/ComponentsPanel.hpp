/*
 * The same commands, each carrying its icon, in a toolbar, a menu, buttons and tabs.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_COMPONENTSPANEL_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_COMPONENTSPANEL_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Command.hpp"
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
 * @brief Three commands -- Open, Save, Settings -- each defined once with its
 *        icon, and shown wherever a command can be: a toolbar, a menu bar's
 *        menu, buttons, and tab headers.
 *
 * @details The icon travels with the command (`Command::withIcon()`); no
 * control is told an icon of its own except the tabs, which hold the
 * commands' icons. Running a command from any of them reports which ran. A
 * switch disables the commands -- their `canExecute` answers false -- and
 * every control made from one greys its icon with its text at once. It is a
 * UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<ComponentsPanel> components = SafePointer<ComponentsPanel>::create();
 *   tabs->addTab(Tab("components"_s, "Components"_s, SafePointer<Component>(components)));
 * @endcode
 *
 * @since SCPP1.0
 */
class ComponentsPanel final : public Container {
public:

   /**
    * @brief Creates the panel, its commands enabled.
    * @par Usage
    * @code
    *   SafePointer<ComponentsPanel>::create();
    * @endcode
    */
   ComponentsPanel();

   /**
    * @brief Creates the null-state panel.
    * @param value The null marker.
    */
   ComponentsPanel(snull value);

   /// Destroys the panel.
   ~ComponentsPanel() override;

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

   /// A command named @p id, carrying the icon of that name, reporting @p label when it runs.
   static com::srishticpp::ui::Command makeCommand(WeakPointer<Data> weak, const String& id, const String& label);
};
} // namespace com::example::iconplayground

#endif
