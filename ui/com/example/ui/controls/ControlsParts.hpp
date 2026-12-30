// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the report line and progress controls ControlsDemo's listeners share.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_CONTROLSPARTS_HPP
#define COM_EXAMPLE_UI_CONTROLS_CONTROLSPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
/// @endcond

/**
 * @brief The line at the foot, and the controls that keep it honest.
 *
 * @details Copies share one state: the demo makes one and every listener captures a copy, so a control set
 * through one copy is seen through all of them. Not synchronized; touched only on the UI thread.
 */
class ControlsParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no controls yet. */
   ControlsParts();

   /** @brief Makes the null-state parts. */
   ControlsParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~ControlsParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The line that reports what the last control did. */
   SafePointer<Label> getSaid() const;

   /** @brief Sets the line that reports what the last control did. */
   void setSaid(SafePointer<Label> value);

   /** @brief The progress bar the Less and More buttons move. */
   SafePointer<ProgressBar> getProgress() const;

   /** @brief Sets the progress bar the Less and More buttons move. */
   void setProgress(SafePointer<ProgressBar> value);

   /** @brief The spinner beside the progress bar. */
   SafePointer<Spinner> getSpinner() const;

   /** @brief Sets the spinner beside the progress bar. */
   void setSpinner(SafePointer<Spinner> value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_CONTROLSPARTS_HPP
