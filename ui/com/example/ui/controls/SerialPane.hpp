// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's Serial tab.
#pragma once
#ifndef COM_EXAMPLE_UI_CONTROLS_SERIALPANE_HPP
#define COM_EXAMPLE_UI_CONTROLS_SERIALPANE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {
/// @cond INTERNAL
using com::srishticpp::lang::SafePointer;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::control::LogView;
/// @endcond

/**
 * The Serial tab: the serial ports the system has, and one of them opened at a baud rate the box gives. A line typed
 * in the field is sent with a newline after it, and what the device sends back is shown a line at a time. Reads wait
 * on a thread of the tab's own, which closing the port wakes; a read that times out, a device unplugged and a closed
 * port are told apart by `SerialPort::lastReadStatus()`.
 */
class SerialPane final {
public:
   SerialPane() = delete;

   /** The tab's content, writing what happens to @p log. */
   static SafePointer<Component> create(SafePointer<LogView> log);
};
} // namespace com::example::ui::controls
#endif
