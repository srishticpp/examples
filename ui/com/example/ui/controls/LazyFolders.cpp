// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of LazyFolders; LazyFolders.hpp says what it is for.
#include "com/example/ui/controls/LazyFolders.hpp"

namespace com::example::ui::controls {

LazyFolders::LazyFolders(Log log) : DefaultObject(), mData(SafePointer<Data>::create()) {
   mData->dLog = log;
}

String LazyFolders::root() const {
   return("Library"_s);
}

sint LazyFolders::childCount(String item) const {
   if (item.equals("Library"_s)) {
      return(5_si);
   }
   return(listed(item));
}

String LazyFolders::childAt(String item, sint index) const {
   if (item.equals("Library"_s)) {
      return(String::format("Folder {}"_s, index + 1_si));
   }
   return(item + String::format(" / item {}"_s, index + 1_si));
}

sbool LazyFolders::isLeaf(String item) const {
   return(item.contains(" / "_s));   // the library and its folders hold items; an item holds nothing
}

sbool LazyFolders::canFetchMore(String parent) const {
   return(parent.startsWith("Folder"_s) && !parent.contains(" / "_s) && listed(parent) < 30_si);
}

void LazyFolders::fetchMore(String parent) {
   const sint           before = listed(parent);
   DynamicArray<sint>   indices(10_si);
   DynamicArray<String> children(10_si);

   for (sint i = 0_si; i < 10_si; ++i) {
      indices.add(before + i);
      children.add(childAt(parent, before + i));
   }
   setListed(parent, before + 10_si);
   fireInserted(parent, indices.releaseAsArray(), children.releaseAsArray());
   mData->dLog.note(String::format("Tree: {} has {} items"_s, parent, before + 10_si));
}

sint LazyFolders::listed(const String& folder) const {
   for (sint i = 0_si; i < mData->dFolders.size(); ++i) {
      if (mData->dFolders[i].equals(folder)) {
         return(mData->dCounts[i]);
      }
   }
   return(0_si);
}

void LazyFolders::setListed(const String& folder, sint count) {
   for (sint i = 0_si; i < mData->dFolders.size(); ++i) {
      if (mData->dFolders[i].equals(folder)) {
         mData->dCounts[i] = count;
         return;
      }
   }
   mData->dFolders.add(folder);
   mData->dCounts.add(count);
}
} // namespace com::example::ui::controls
