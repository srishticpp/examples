// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's Biometric tab.
#pragma once
#ifndef COM_EXAMPLE_UI_CONTROLS_BIOMETRICPANE_HPP
#define COM_EXAMPLE_UI_CONTROLS_BIOMETRICPANE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {
/// @cond INTERNAL
using com::srishticpp::lang::SafePointer;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::control::LogView;
/// @endcond

/**
 * The Biometric tab: what the device can verify its owner with, and the system's own prompt -- Windows Hello, Touch
 * ID, Face ID, Android's biometric prompt, fprintd -- with the reason and policy the controls give. The prompt belongs
 * to the system: the application learns only whether it verified the owner, and on Windows it cannot take the prompt
 * down, so Cancel answers the application at once and leaves the prompt for the reader to dismiss.
 */
class BiometricPane final {
public:
   BiometricPane() = delete;

   /** The tab's content, writing what happens to @p log. */
   static SafePointer<Component> create(SafePointer<LogView> log);
};
} // namespace com::example::ui::controls
#endif
