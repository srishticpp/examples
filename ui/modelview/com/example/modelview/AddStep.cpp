/*
 * A person the Tree tab added to a team, taken out again by an undo.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/modelview/AddStep.hpp"

namespace com::example::modelview {
struct AddStep::Data {
   WeakPointer<DefaultTreeModel<String> > dStaff;
   String                                 dTeam;
   String                                 dPerson;
};

AddStep::AddStep(WeakPointer<DefaultTreeModel<String> > staff, String team, String person)
   : Object(), UndoCommand(), mData(SafePointer<Data>::create()) {
   mData->dStaff  = staff;
   mData->dTeam   = team;
   mData->dPerson = person;
}

AddStep::~AddStep() = default;

sbool AddStep::redo() {
   SafePointer<DefaultTreeModel<String> > model = mData->dStaff.lock();

   if (!model || !model->contains(mData->dTeam) || model->contains(mData->dPerson)) {
      return(false);
   }
   model->add(mData->dTeam, mData->dPerson);
   return(true);
}

sbool AddStep::undo() {
   SafePointer<DefaultTreeModel<String> > model = mData->dStaff.lock();

   if (!model || !model->contains(mData->dPerson)) {
      return(false);
   }
   model->remove(mData->dPerson);
   return(true);
}

String AddStep::text() const {
   return(String::format("add {}"_s, mData->dPerson));
}
} // namespace com::example::modelview
