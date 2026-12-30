// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: what TrayAndWindowFlagsDemo's controls share -- the shell, the tray button and icon, and the click count
#pragma once

#ifndef COM_EXAMPLE_UI_WINDOWS_TRAYANDWINDOWFLAGSPARTS_HPP
#define COM_EXAMPLE_UI_WINDOWS_TRAYANDWINDOWFLAGSPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::windows {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief What the window's controls share: the shell, the tray button and icon, and the click count.
 *
 * @details Copies share one state: the tray icon's handlers and the window's
 * listeners each hold a copy, so a click counted by one is the count the
 * others see. Not synchronized; touched only on the UI thread.
 */
class TrayAndWindowFlagsParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no window, no icon and no clicks yet. */
   TrayAndWindowFlagsParts();

   /** @brief Makes the null-state parts. */
   TrayAndWindowFlagsParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~TrayAndWindowFlagsParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The window whose flags the demo changes. */
   SafePointer<SrishtiWindow> getShell() const;

   /** @brief Sets the window whose flags the demo changes. */
   void setShell(SafePointer<SrishtiWindow> value);

   /** @brief The button that adds and removes the tray icon. */
   SafePointer<Button> getTray() const;

   /** @brief Sets the button that adds and removes the tray icon. */
   void setTray(SafePointer<Button> value);

   /** @brief The line that says the window's opacity. */
   SafePointer<Label> getOpacity() const;

   /** @brief Sets the line that says the window's opacity. */
   void setOpacity(SafePointer<Label> value);

   /** @brief The tray icon; null-state until it is made. */
   TrayIcon getIcon() const;

   /** @brief Sets the tray icon; null-state until it is made. */
   void setIcon(const TrayIcon& value);

   /** @brief How many times the tray icon was clicked. */
   sint getClicks() const;

   /** @brief Sets how many times the tray icon was clicked. */
   void setClicks(sint value);

   /** @brief Whether the icon is drawn green rather than red. */
   sbool isGreen() const;

   /** @brief Sets whether the icon is drawn green rather than red. */
   void setGreen(sbool value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::windows

#endif // COM_EXAMPLE_UI_WINDOWS_TRAYANDWINDOWFLAGSPARTS_HPP
