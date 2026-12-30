// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's Bluetooth tab.
#pragma once
#ifndef COM_EXAMPLE_UI_CONTROLS_BLUETOOTHPANE_HPP
#define COM_EXAMPLE_UI_CONTROLS_BLUETOOTHPANE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {
/// @cond INTERNAL
using com::srishticpp::lang::SafePointer;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::control::LogView;
/// @endcond

/**
 * The Bluetooth tab: the radio's state; the devices the system has paired with, Classic and LE, in range or not, from
 * `BluetoothAdapter::pairedDevices()`; a scan for Bluetooth LE devices that lists each one once with its latest signal
 * strength, named ones only unless the switch is turned off (most of what a scan hears never says its name); and a
 * connection to the device picked in either list that lists its services and characteristics, reading each one that
 * can be read. Scan results reach the list on the UI thread through `EventQueue::executor()`.
 */
class BluetoothPane final {
public:
   BluetoothPane() = delete;

   /** The tab's content, writing what happens to @p log. */
   static SafePointer<Component> create(SafePointer<LogView> log);
};
} // namespace com::example::ui::controls
#endif
