// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/EventLog.hpp"

#include "com/srishticpp/lang/Objects.hpp"
#include "com/srishticpp/ui/control/DefaultListModel.hpp"

namespace com::example::modelview {
using com::srishticpp::ui::control::DefaultListModel;
using com::srishticpp::ui::control::ListModel;
using com::srishticpp::ui::control::ListView;

struct EventLog::Data {
   Data() : dLines(SafePointer<DefaultListModel<String> >::create()),
      dView(SafePointer<ListView<String> >::create(SafePointer<ListModel<String> >(dLines))) {
   }

   SafePointer<DefaultListModel<String> > dLines;
   SafePointer<ListView<String> >         dView;
};

EventLog::EventLog() : mData(SafePointer<Data>::create()) {
}

EventLog::EventLog(snull) : Object(null), mData(null) {
}

SafePointer<ListView<String> > EventLog::view() const {
   return(mData->dView);
}

void EventLog::note(const String& where, const String& what) {
   // Newest first, and no more than a reader would scroll back through.
   mData->dLines->insert(0_si, where + ": "_s + what);
   while (mData->dLines->size() > 200_si) {
      (void)mData->dLines->removeAt(mData->dLines->size() - 1_si);
   }
}

sbool EventLog::equals(const Object& other) const {
   const EventLog *that = Objects::getEqualsPointer(this, other);

   return(that != null && mData.getPointer() == that->mData.getPointer());
}

HashCode EventLog::hashCode() const {
   return(isNull() ? HashCode::ZERO : HashCode::of(reinterpret_cast<sulong>(mData.getPointer())));
}

sbool EventLog::isNull() const {
   return(!mData);
}

String EventLog::toString() const {
   return(isNull() ? String::NULLSTR : String::format("EventLog[lines={}]"_s, mData->dLines->size()));
}
} // namespace com::example::modelview
