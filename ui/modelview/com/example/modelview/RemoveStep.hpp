/*
 * An item the Tree tab took out with everything under it, put back by an undo where it stood.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_REMOVESTEP_HPP
#define COM_EXAMPLE_MODELVIEW_REMOVESTEP_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/DefaultTreeModel.hpp"
#include "com/srishticpp/ui/control/TreeView.hpp"
#include "com/srishticpp/ui/undo/UndoCommand.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::DefaultTreeModel;
using com::srishticpp::ui::control::TreeView;
/// @endcond

/**
 * @brief An item taken out of the Tree tab's model with everything under it, put back by an undo where it stood.
 *
 * @details Its subtree is kept as each node and its parent, level by level, so putting it back adds every node
 * after its parent and in its old order; the nodes that were open open again. The model and the view are held
 * weakly: a step outliving them answers `false` and changes nothing.
 *
 * @par Usage
 * @code
 *   SafePointer<RemoveStep> step = SafePointer<RemoveStep>::create(staffHeld, treeHeld, chosen, parent, index);
 *   staff->remove(chosen);
 *   tree->undoStack()->record(SafePointer<UndoCommand>(step));
 * @endcode
 *
 * @since SCPP1.0
 */
class RemoveStep final : public com::srishticpp::ui::undo::UndoCommand {
public:

   /**
    * @brief A step for @p item, recorded before it goes so the subtree the model is about to forget is kept.
    * @param staff The model the item is in.
    * @param tree The view showing it, whose open nodes are remembered.
    * @param item The item to be taken out.
    * @param parent The item it stands under.
    * @param index Where it stands among the parent's children.
    */
   RemoveStep(WeakPointer<DefaultTreeModel<String> > staff, WeakPointer<TreeView<String> > tree, String item,
              String parent, sint index);

   ~RemoveStep() override;

   /// Takes the item out again.
   sbool redo() override;

   /// Puts the item and its subtree back where they stood, opening what was open.
   sbool undo() override;

   /// "remove" and the item's name.
   String text() const override;

private:
   /// The model, the view, where the item stood and its subtree.
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::modelview

#endif // COM_EXAMPLE_MODELVIEW_REMOVESTEP_HPP
