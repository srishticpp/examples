// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The window and status line the theming example changes when the theme does,
// shared by its listeners through copies of one DarkThemeParts.
#pragma once

#ifndef COM_EXAMPLE_UI_THEMING_DARKTHEMEPARTS_HPP
#define COM_EXAMPLE_UI_THEMING_DARKTHEMEPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::theming {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief Everything the theming screen changes when the theme changes.
 *
 * @details Copies share one state: the demo makes one and every listener
 * captures a copy, so a control set through one is seen through all. Not
 * synchronized; touched only on the UI thread.
 */
class DarkThemeParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no window and no status line yet. */
   DarkThemeParts();

   /** @brief Makes the null-state parts. */
   DarkThemeParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~DarkThemeParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The window whose appearance the screen changes. */
   SafePointer<SrishtiWindow> getShell() const;

   /** @brief Sets the window whose appearance the screen changes. */
   void setShell(SafePointer<SrishtiWindow> value);

   /** @brief The line that says what the last change did. */
   SafePointer<Label> getSaid() const;

   /** @brief Sets the line that says what the last change did. */
   void setSaid(SafePointer<Label> value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::theming

#endif // COM_EXAMPLE_UI_THEMING_DARKTHEMEPARTS_HPP
