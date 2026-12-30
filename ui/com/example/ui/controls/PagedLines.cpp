// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of PagedLines; PagedLines.hpp says what it is for.
#include "com/example/ui/controls/PagedLines.hpp"

namespace com::example::ui::controls {

PagedLines::PagedLines(Log log) : DefaultObject(), mData(SafePointer<Data>::create()) {
   mData->dLog = log;
}

sint PagedLines::size() const {
   return(mData->dLines.size());
}

String PagedLines::get(sint index) const {
   return(mData->dLines[index]);
}

sbool PagedLines::canFetchMore() const {
   return(mData->dLines.size() < 500_si);
}

void PagedLines::fetchMore() {
   const sint first = mData->dLines.size();

   for (sint i = 0_si; i < 20_si; ++i) {
      mData->dLines.add(String::format("Line {}"_s, first + i + 1_si));
   }
   fireInserted(first, 20_si);
   mData->dLog.note(String::format("List: fetched to {}"_s, mData->dLines.size()));
}
} // namespace com::example::ui::controls
