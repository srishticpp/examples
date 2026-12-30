// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// An application's own undoable step: the counter in the undo example moved
// from one value to another, recorded on the framework UndoStack.
#pragma once

#ifndef COM_EXAMPLE_UI_UNDO_COUNTSTEP_HPP
#define COM_EXAMPLE_UI_UNDO_COUNTSTEP_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::undo {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::undo;
/// @endcond

/**
 * @brief The counter moved by one: what an application writes for a document
 *        of its own.
 *
 * @details It reaches the label weakly, as every command reaches its
 * document, and refuses once the label is gone.
 */
class CountStep final : public UndoCommand {
public:

   /**
    * @brief Records a move of the counter shown in @p label.
    *
    * @param label the label showing the count, held weakly
    * @param from the count before the step
    * @param to the count after the step
    */
   CountStep(WeakPointer<Label> label, sint from, sint to);

   ~CountStep() override = default;

   /**
    * @brief Shows the count after the step.
    *
    * @return false once the label is gone
    */
   sbool redo() override;

   /**
    * @brief Shows the count before the step.
    *
    * @return false once the label is gone
    */
   sbool undo() override;

   /**
    * @brief Describes the step for the Edit menu.
    *
    * @return "count to N"
    */
   String text() const override;

private:
   /// Shows @p value in the label, answering false when the label is gone.
   sbool show(sint value);

   struct Data {
      WeakPointer<Label> dLabel;
      sint               dFrom{ 0_si };
      sint               dTo{ 0_si };
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::undo

#endif // COM_EXAMPLE_UI_UNDO_COUNTSTEP_HPP
