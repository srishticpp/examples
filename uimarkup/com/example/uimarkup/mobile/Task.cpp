// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Task.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: A task of the Tasks mobile application.
 */

#include "com/example/uimarkup/mobile/Task.hpp"
#include "com/srishticpp/lang/Objects.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::uimarkup::mobile {
struct Task::Data {
   Property<String> dTitle { String::EMPTY };
   Property<String> dNotes { String::EMPTY };
   Property<sbool>  dDone { false };
};

Task::Task() : Task(String::EMPTY, String::EMPTY, false) {
}

Task::Task(snull) : Object(null), DefaultObject(null), mData(null) {
}

Task::Task(const String& title, const String& notes, sbool done) : mData(SafePointer<Data>::create()) {
   mData->dTitle.set(title);
   mData->dNotes.set(notes);
   mData->dDone.set(done);
}

Property<String> Task::titleProperty() const {
   return(mData->dTitle);
}

Property<String> Task::notesProperty() const {
   return(mData->dNotes);
}

Property<sbool> Task::doneProperty() const {
   return(mData->dDone);
}

sbool Task::equals(const Object& other) const {
   if (this == &other) {
      return(true);
   }
   const Task *that = Objects::getEqualsPointer(this, other);

   if (that == null) {
      return(false);
   }
   return(mData.getPointer() == that->mData.getPointer());
}

HashCode Task::hashCode() const {
   return(isNull() ? HashCode::ZERO : HashCode(static_cast<sulong>(System::identityHashCode(*this))));
}

sbool Task::isNull() const {
   return(!mData);
}

ObjectIdentity Task::objectIdentity() const {
   return(ObjectIdentity::ofStorage(mData));
}

String Task::toString() const {
   return(isNull() ? String::EMPTY : mData->dTitle.get());
}
} // namespace com::example::uimarkup::mobile
