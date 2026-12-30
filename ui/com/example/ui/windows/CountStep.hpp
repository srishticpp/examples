// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// CountStep: the undo command DesktopGapsPlayground's Undo history tab pushes for each step of its counter.
#pragma once

#ifndef COM_EXAMPLE_UI_WINDOWS_COUNTSTEP_HPP
#define COM_EXAMPLE_UI_WINDOWS_COUNTSTEP_HPP

#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::windows {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::undo;
/// @endcond

/**
 * @brief The counter moved by one, as an application writes a command for a document of its own.
 * @details The command owns the change: undoing or redoing it sets the counter, whether a button or a click on a row
 *          of the history walked the stack. Kept beside the stack instead, the counter went wrong after a click on a
 *          row, and the next step pushed numbers that skipped.
 */
class CountStep final : public UndoCommand {
public:

   /**
    * @brief A step of the counter from @p from to @p to.
    *
    * @param label the label that shows the counter; held weakly, so a closed window refuses the replay
    * @param counter the counter the step sets
    * @param from the value undo restores
    * @param to the value redo restores
    */
   CountStep(WeakPointer<Label> label, SafePointer<sint> counter, sint from, sint to);

   ~CountStep() override = default;

   /** @brief Sets the counter to the step's later value; false when the label is gone. */
   sbool redo() override;

   /** @brief Sets the counter to the step's earlier value; false when the label is gone. */
   sbool undo() override;

   /** @brief The step as the history lists it, "Count 2 -> 3". */
   String text() const override;

private:
   struct Data {
      WeakPointer<Label> dLabel;
      SafePointer<sint>  dCounter{ null };
      sint               dFrom = 0_si;
      sint               dTo   = 0_si;
   };

   SafePointer<Data> mData;

   sbool show(sint value);
};
} // namespace com::example::ui::windows

#endif // COM_EXAMPLE_UI_WINDOWS_COUNTSTEP_HPP
