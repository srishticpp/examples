/*
 * A row the Columns tab's toolbar put in or took out, as one step on the tree's history.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_ROWSTEP_HPP
#define COM_EXAMPLE_MODELVIEW_ROWSTEP_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/StandardItem.hpp"
#include "com/srishticpp/ui/undo/UndoCommand.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::StandardItem;
/// @endcond

/**
 * @brief A row put in or taken out by the Columns tab's toolbar, as one step on the tree's history.
 *
 * @details The row itself is kept, so an undo puts back the very items -- with whatever is under them -- where
 * they stood, and a redo takes them out again. A step that finds the row moved or gone since answers `false`
 * and changes nothing.
 *
 * @par Usage
 * @code
 *   tree->undoStack()->record(SafePointer<UndoCommand>(SafePointer<RowStep>::create(parent, at, row, true)));
 * @endcode
 *
 * @since SCPP1.0
 */
class RowStep final : public com::srishticpp::ui::undo::UndoCommand {
public:

   /**
    * @brief A step for @p items at @p row under @p parent.
    * @param parent The item the row stands under.
    * @param row Where it stands among the parent's rows.
    * @param items The row's items, one a column.
    * @param added Whether the toolbar put the row in (`true`) or took it out (`false`).
    */
   RowStep(StandardItem parent, sint row, Array<StandardItem> items, sbool added);

   ~RowStep() override;

   /// Does the toolbar's change again.
   sbool redo() override;

   /// Takes the toolbar's change back.
   sbool undo() override;

   /// "add" or "remove" and the row's name.
   String text() const override;

private:
   /// The parent, the row's place, its items and which way the toolbar went.
   struct Data;

   SafePointer<Data> mData;

   /// The row out of its parent, if it still stands where it was put.
   sbool takeOut();

   /// The row back under its parent, where it stood or at the end if fewer rows are left.
   sbool putBack();
};
} // namespace com::example::modelview

#endif // COM_EXAMPLE_MODELVIEW_ROWSTEP_HPP
