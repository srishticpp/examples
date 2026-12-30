// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// SmallControlsParts: the shared handles of SmallControlsDemo's search and calculator controls.
#include "com/example/ui/controls/SmallControlsParts.hpp"

namespace com::example::ui::controls {

struct SmallControlsParts::Data {
   SafePointer<SearchField>  dSearch;
   SafePointer<Switch>       dLive;
   SafePointer<Switch>       dClearable;
   SafePointer<Spinner>      dSpinner;
   SafePointer<Label>        dProgress;
   SafePointer<Label>        dSummary;
   SafePointer<Column>       dResults;
   SafePointer<NumericField> dMachines;
   SafePointer<NumericField> dRate;
};

SmallControlsParts::SmallControlsParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

SmallControlsParts::SmallControlsParts(snull) : DefaultObject(null), mData(null) {
}

SmallControlsParts::~SmallControlsParts() = default;

sbool SmallControlsParts::isNull() const {
   return(!mData);
}

SafePointer<SearchField> SmallControlsParts::getSearch() const {
   return(mData->dSearch);
}

void SmallControlsParts::setSearch(SafePointer<SearchField> value) {
   mData->dSearch = value;
}

SafePointer<Switch> SmallControlsParts::getLive() const {
   return(mData->dLive);
}

void SmallControlsParts::setLive(SafePointer<Switch> value) {
   mData->dLive = value;
}

SafePointer<Switch> SmallControlsParts::getClearable() const {
   return(mData->dClearable);
}

void SmallControlsParts::setClearable(SafePointer<Switch> value) {
   mData->dClearable = value;
}

SafePointer<Spinner> SmallControlsParts::getSpinner() const {
   return(mData->dSpinner);
}

void SmallControlsParts::setSpinner(SafePointer<Spinner> value) {
   mData->dSpinner = value;
}

SafePointer<Label> SmallControlsParts::getProgress() const {
   return(mData->dProgress);
}

void SmallControlsParts::setProgress(SafePointer<Label> value) {
   mData->dProgress = value;
}

SafePointer<Label> SmallControlsParts::getSummary() const {
   return(mData->dSummary);
}

void SmallControlsParts::setSummary(SafePointer<Label> value) {
   mData->dSummary = value;
}

SafePointer<Column> SmallControlsParts::getResults() const {
   return(mData->dResults);
}

void SmallControlsParts::setResults(SafePointer<Column> value) {
   mData->dResults = value;
}

SafePointer<NumericField> SmallControlsParts::getMachines() const {
   return(mData->dMachines);
}

void SmallControlsParts::setMachines(SafePointer<NumericField> value) {
   mData->dMachines = value;
}

SafePointer<NumericField> SmallControlsParts::getRate() const {
   return(mData->dRate);
}

void SmallControlsParts::setRate(SafePointer<NumericField> value) {
   mData->dRate = value;
}
} // namespace com::example::ui::controls
