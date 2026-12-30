// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// BreadcrumbParts: the shared handles of BreadcrumbDemo's trail, list and path.
#include "com/example/ui/controls/BreadcrumbParts.hpp"

namespace com::example::ui::controls {

struct BreadcrumbParts::Data {
   SafePointer<Breadcrumb>        dTrail;
   SafePointer<ListView<String> > dChildren;
   SafePointer<Column>            dHost;
   SafePointer<Label>             dSummary;
   DynamicArray<String>           dPath;
};

BreadcrumbParts::BreadcrumbParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

BreadcrumbParts::BreadcrumbParts(snull) : DefaultObject(null), mData(null) {
}

BreadcrumbParts::~BreadcrumbParts() = default;

sbool BreadcrumbParts::isNull() const {
   return(!mData);
}

SafePointer<Breadcrumb> BreadcrumbParts::getTrail() const {
   return(mData->dTrail);
}

void BreadcrumbParts::setTrail(SafePointer<Breadcrumb> value) {
   mData->dTrail = value;
}

SafePointer<ListView<String> > BreadcrumbParts::getChildren() const {
   return(mData->dChildren);
}

void BreadcrumbParts::setChildren(SafePointer<ListView<String> > value) {
   mData->dChildren = value;
}

SafePointer<Column> BreadcrumbParts::getHost() const {
   return(mData->dHost);
}

void BreadcrumbParts::setHost(SafePointer<Column> value) {
   mData->dHost = value;
}

SafePointer<Label> BreadcrumbParts::getSummary() const {
   return(mData->dSummary);
}

void BreadcrumbParts::setSummary(SafePointer<Label> value) {
   mData->dSummary = value;
}

DynamicArray<String> BreadcrumbParts::getPath() const {
   return(mData->dPath);
}

void BreadcrumbParts::setPath(DynamicArray<String> value) {
   mData->dPath = value;
}

void BreadcrumbParts::addToPath(const String& name) {
   mData->dPath.add(name);
}
} // namespace com::example::ui::controls
