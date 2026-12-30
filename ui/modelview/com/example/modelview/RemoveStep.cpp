/*
 * An item the Tree tab took out with everything under it, put back by an undo where it stood.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/modelview/RemoveStep.hpp"

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"

namespace com::example::modelview {
struct RemoveStep::Data {
   WeakPointer<DefaultTreeModel<String> > dStaff;
   WeakPointer<TreeView<String> >         dTree;
   String                                 dParent;
   sint                                   dIndex = 0_si;
   DynamicArray<String>                   dNodes;
   DynamicArray<String>                   dParents;
   DynamicArray<String>                   dOpen;
};

RemoveStep::RemoveStep(WeakPointer<DefaultTreeModel<String> > staff, WeakPointer<TreeView<String> > tree,
                       String item, String parent, sint index)
   : Object(), UndoCommand(), mData(SafePointer<Data>::create()) {
   mData->dStaff  = staff;
   mData->dTree   = tree;
   mData->dParent = parent;
   mData->dIndex  = index;
   SafePointer<DefaultTreeModel<String> > model = staff.lock();
   SafePointer<TreeView<String> >         view  = tree.lock();
   DynamicArray<String>& nodes = mData->dNodes;

   // Level by level: every node is kept after its parent, and siblings in their order.
   nodes.add(item);
   mData->dParents.add(parent);
   for (sint at = 0_si; model && at < nodes.size(); ++at) {
      for (sint child = 0_si; child < model->childCount(nodes[at]); ++child) {
         nodes.add(model->childAt(nodes[at], child));
         mData->dParents.add(nodes[at]);
      }
   }
   // Which of them were open: put back, they open again, so the subtree comes back as it was seen.
   for (sint at = 0_si; view && at < nodes.size(); ++at) {
      if (view->isExpanded(nodes[at])) {
         mData->dOpen.add(nodes[at]);
      }
   }
}

RemoveStep::~RemoveStep() = default;

sbool RemoveStep::redo() {
   SafePointer<DefaultTreeModel<String> > model = mData->dStaff.lock();

   if (!model || !model->contains(mData->dNodes[0_si])) {
      return(false);
   }
   model->remove(mData->dNodes[0_si]);
   return(true);
}

sbool RemoveStep::undo() {
   SafePointer<DefaultTreeModel<String> > model = mData->dStaff.lock();
   const DynamicArray<String>&            nodes = mData->dNodes;

   if (!model || !model->contains(mData->dParent) || model->contains(nodes[0_si])) {
      return(false);
   }
   model->insert(mData->dParent, Math::min(mData->dIndex, model->childCount(mData->dParent)), nodes[0_si]);
   for (sint i = 1_si; i < nodes.size(); ++i) {
      model->add(mData->dParents[i], nodes[i]);
   }
   SafePointer<TreeView<String> > view = mData->dTree.lock();

   for (sint i = 0_si; view && i < mData->dOpen.size(); ++i) {
      for (sint row = 0_si; row < view->visibleItemCount(); ++row) {
         if (view->visibleItemAt(row).item().equals(mData->dOpen[i])) {
            view->expand(row);
            break;
         }
      }
   }
   return(true);
}

String RemoveStep::text() const {
   return(String::format("remove {}"_s, mData->dNodes[0_si]));
}
} // namespace com::example::modelview
