// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// BannerChipParts: the shared handles of BannerChipDemo's banner, chip row and chips.
#include "com/example/ui/controls/BannerChipParts.hpp"

namespace com::example::ui::controls {

struct BannerChipParts::Data {
   SafePointer<Banner>              dNotice;
   SafePointer<Row>                 dChipRow;
   SafePointer<SearchField>         dAdd;
   SafePointer<Label>               dSummary;
   DynamicArray<SafePointer<Chip> > dChips;
};

BannerChipParts::BannerChipParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

BannerChipParts::BannerChipParts(snull) : DefaultObject(null), mData(null) {
}

BannerChipParts::~BannerChipParts() = default;

sbool BannerChipParts::isNull() const {
   return(!mData);
}

SafePointer<Banner> BannerChipParts::getNotice() const {
   return(mData->dNotice);
}

void BannerChipParts::setNotice(SafePointer<Banner> value) {
   mData->dNotice = value;
}

SafePointer<Row> BannerChipParts::getChipRow() const {
   return(mData->dChipRow);
}

void BannerChipParts::setChipRow(SafePointer<Row> value) {
   mData->dChipRow = value;
}

SafePointer<SearchField> BannerChipParts::getAdd() const {
   return(mData->dAdd);
}

void BannerChipParts::setAdd(SafePointer<SearchField> value) {
   mData->dAdd = value;
}

SafePointer<Label> BannerChipParts::getSummary() const {
   return(mData->dSummary);
}

void BannerChipParts::setSummary(SafePointer<Label> value) {
   mData->dSummary = value;
}

DynamicArray<SafePointer<Chip> > BannerChipParts::getChips() const {
   return(mData->dChips);
}

void BannerChipParts::setChips(DynamicArray<SafePointer<Chip> > value) {
   mData->dChips = value;
}

void BannerChipParts::addChip(SafePointer<Chip> chip) {
   mData->dChips.add(chip);
}
} // namespace com::example::ui::controls
