// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// ToastParts: the shared controls, server list and Undo state of the toast example.
#include "com/example/ui/dialogs/ToastParts.hpp"

namespace com::example::ui::dialogs {

struct ToastParts::Data {
   SafePointer<ListView<String> > dList;
   SafePointer<StringListModel>   dModel;
   SafePointer<NumericField>      dSeconds;
   SafePointer<Switch>            dStays;
   SafePointer<Label>             dSummary;
   DynamicArray<String>           dServers;
   String                         dRemoved   = String::EMPTY;
   sint                           dRemovedAt = -1_si;
};

ToastParts::ToastParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

ToastParts::ToastParts(snull) : DefaultObject(null), mData(null) {
}

ToastParts::~ToastParts() = default;

sbool ToastParts::isNull() const {
   return(!mData);
}

SafePointer<ListView<String> > ToastParts::getList() const {
   return(mData->dList);
}

void ToastParts::setList(SafePointer<ListView<String> > value) {
   mData->dList = value;
}

SafePointer<StringListModel> ToastParts::getModel() const {
   return(mData->dModel);
}

void ToastParts::setModel(SafePointer<StringListModel> value) {
   mData->dModel = value;
}

SafePointer<NumericField> ToastParts::getSeconds() const {
   return(mData->dSeconds);
}

void ToastParts::setSeconds(SafePointer<NumericField> value) {
   mData->dSeconds = value;
}

SafePointer<Switch> ToastParts::getStays() const {
   return(mData->dStays);
}

void ToastParts::setStays(SafePointer<Switch> value) {
   mData->dStays = value;
}

SafePointer<Label> ToastParts::getSummary() const {
   return(mData->dSummary);
}

void ToastParts::setSummary(SafePointer<Label> value) {
   mData->dSummary = value;
}

DynamicArray<String> ToastParts::getServers() const {
   return(mData->dServers);
}

void ToastParts::setServers(const DynamicArray<String>& value) {
   mData->dServers = value;
}

String ToastParts::getRemoved() const {
   return(mData->dRemoved);
}

void ToastParts::setRemoved(const String& value) {
   mData->dRemoved = value;
}

sint ToastParts::getRemovedAt() const {
   return(mData->dRemovedAt);
}

void ToastParts::setRemovedAt(sint value) {
   mData->dRemovedAt = value;
}

void ToastParts::addServer(const String& name) {
   mData->dServers.add(name);
}

void ToastParts::removeServerAt(sint index) {
   mData->dServers.removeAt(index);
}
} // namespace com::example::ui::dialogs
