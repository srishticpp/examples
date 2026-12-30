/*
 * A row the Columns tab's toolbar put in or took out, as one step on the tree's history.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/modelview/RowStep.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::modelview {
struct RowStep::Data {
   StandardItem        dParent;
   sint                dRow = 0_si;
   Array<StandardItem> dItems;
   sbool               dAdded = false;
};

RowStep::RowStep(StandardItem parent, sint row, Array<StandardItem> items, sbool added)
   : Object(), UndoCommand(), mData(SafePointer<Data>::create()) {
   mData->dParent = parent;
   mData->dRow    = row;
   mData->dItems  = items;
   mData->dAdded  = added;
}

RowStep::~RowStep() = default;

sbool RowStep::redo() {
   return(mData->dAdded ? putBack() : takeOut());
}

sbool RowStep::undo() {
   return(mData->dAdded ? takeOut() : putBack());
}

String RowStep::text() const {
   return(String::format(mData->dAdded ? "add {}"_s : "remove {}"_s, mData->dItems[0_si].text()));
}

sbool RowStep::takeOut() {
   if (mData->dRow >= mData->dParent.rowCount() || !mData->dParent.child(mData->dRow).equals(mData->dItems[0_si])) {
      return(false);   // moved or gone since: not this step's to take
   }
   (void)mData->dParent.takeRow(mData->dRow);
   return(true);
}

sbool RowStep::putBack() {
   if (!mData->dItems[0_si].parent().isNull()) {
      return(false);   // already in the tree
   }
   mData->dParent.insertRow(Math::min(mData->dRow, mData->dParent.rowCount()), mData->dItems);
   return(true);
}
} // namespace com::example::modelview
