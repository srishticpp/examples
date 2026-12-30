// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of ModuleModel; ModuleModel.hpp says what it is for.
#include "com/example/ui/controls/ModuleModel.hpp"

#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Objects.hpp"

namespace com::example::ui::controls {

ModuleModel::ModuleModel() : mData(SafePointer<Data>::create()) {
   static const Array<String> owners = Array<String>::of("raji"_s, "meera"_s, "arun"_s, "kavya"_s,
                                                         "raji"_s, "arun"_s, "meera"_s, "kavya"_s,
                                                         "arun"_s, "raji"_s, "meera"_s, "kavya"_s);

   for (sint i = 0_si; i < 12_si; ++i) {
      mData->dOwners.add(owners[i]);
      // The model's own order, which is what a carried row rearranges: a
      // table shows an order and does not own one.
      mData->dOrder.add(i);
   }
}

Array<String> ModuleModel::states() {
   return(Array<String>::of("failing"_s, "flaky"_s, "slow"_s, "green"_s));
}

ModuleModel::ModuleModel(snull) : Object(null), mData(null) {
}

sint ModuleModel::rowCount() const {
   // What the table shows, which is what the reader has left after making
   // rows and taking them away.
   return(mData->dOrder.size());
}

sint ModuleModel::columnCount() const {
   return(7_si);
}

String ModuleModel::columnName(sint column) const {
   static const Array<String> names = Array<String>::of("Module"_s, "Tests"_s, "State"_s,
                                                        "Last run"_s, "Owner"_s, "Shipped"_s,
                                                        "Coverage"_s);

   return(names[column]);
}

sbool ModuleModel::insert(sint at) {
   if (at < 0_si || at > mData->dOrder.size()) {
      return(false);
   }
   mData->dOrder.insert(at, mData->dNext);
   ++mData->dNext;
   return(true);
}

sbool ModuleModel::remove(sint at) {
   if (at < 0_si || at >= mData->dOrder.size()) {
      return(false);
   }
   mData->dOrder.removeAt(at);
   return(true);
}

sbool ModuleModel::move(sint from, sint before) {
   if (from < 0_si || from >= mData->dOrder.size() || before < 0_si ||
       before > mData->dOrder.size()) {
      return(false);
   }
   const sint carried = mData->dOrder[from];
   const sint landing = before > from ? before - 1_si : before;

   mData->dOrder.removeAt(from);
   mData->dOrder.insert(landing, carried);
   return(true);
}

sbool ModuleModel::setOwner(sint row, const String& value) {
   const sint at = row >= 0_si && row < mData->dOrder.size() ? mData->dOrder[row] : row;

   if (value.trim().isEmpty() || at < 0_si || at >= mData->dOwners.size()) {
      return(false);
   }
   (void)mData->dOwners.set(at, value.trim());
   return(true);
}

sbool ModuleModel::set(sint row, sint column, const String& value) {
   if (column == 4_si) {
      return(setOwner(row, value));
   }
   if (column < 0_si || (column > 3_si && column != 5_si)) {
      return(false);
   }
   const String text = value.trim();

   if (column == 1_si && (text.isEmpty() || Integer::parseIntOrDefault(text, -1_si) < 0_si)) {
      return(false);
   }
   if (column == 2_si) {
      sbool known = false;

      for (sint i = 0_si; i < 4_si; ++i) {
         known = known || text.equalsIgnoreCase(states()[i]);
      }
      if (!known) {
         return(false);
      }
   }
   const sint at = row >= 0_si && row < mData->dOrder.size() ? mData->dOrder[row] : row;

   while (mData->dEdits.size() <= at * 6_si + 5_si) {
      mData->dEdits.add(String::EMPTY);
      mData->dEdited.add(false);
   }
   (void)mData->dEdits.set(at * 6_si + column, column == 2_si ? text.toLowerCase() : text);
   (void)mData->dEdited.set(at * 6_si + column, true);
   return(true);
}

String ModuleModel::get(sint row, sint column) const {
   static const Array<String> modules = Array<String>::of("httpserver"_s, "unicode"_s, "math"_s,
                                                          "ui"_s, "json"_s, "audio"_s, "video"_s,
                                                          "cache"_s, "plugin"_s, "memory"_s,
                                                          "templates"_s, "workflow"_s);
   // Nine and ninety and nine hundred, so a text sort reads visibly wrong.
   static const Array<String> tests = Array<String>::of("412"_s, "9"_s, "1508"_s, "97"_s, "63"_s,
                                                        "74"_s, "73"_s, "60"_s, "31"_s, "130"_s,
                                                        "114"_s, "28"_s);
   static const Array<String> states = Array<String>::of("green"_s, "green"_s, "flaky"_s,
                                                         "green"_s, "slow"_s, "green"_s,
                                                         "failing"_s, "green"_s, "green"_s,
                                                         "flaky"_s, "green"_s, "slow"_s);
   static const Array<String> runs = Array<String>::of("2026-08-21"_s, "2026-08-19"_s,
                                                       "2026-08-22"_s, "2026-08-22"_s,
                                                       "2026-08-14"_s, "2026-07-30"_s,
                                                       "2026-08-02"_s, "2026-08-11"_s,
                                                       "2026-08-09"_s, "2026-07-31"_s,
                                                       "2026-08-18"_s, "2026-08-05"_s);

   // A yes-or-no and a proportion, which a table draws rather than spells:
   // "true" is slower to read than a mark, and "0.62" than a bar.
   static const Array<String> shipped = Array<String>::of("true"_s, "false"_s, "true"_s,
                                                          "true"_s, "false"_s, "true"_s,
                                                          "false"_s, "true"_s, "true"_s,
                                                          "false"_s, "true"_s, "true"_s);
   static const Array<String> coverage = Array<String>::of("0.92"_s, "0.71"_s, "0.44"_s, "0.86"_s,
                                                           "0.58"_s, "0.77"_s, "0.31"_s, "0.95"_s,
                                                           "0.63"_s, "0.49"_s, "0.88"_s, "0.22"_s);

   const sint at = row >= 0_si && row < mData->dOrder.size() ? mData->dOrder[row] : row;

   if (at >= 12_si) {
      // A record the reader made: it holds only what has been typed into
      // it, and the modules the demo came with are not among its values.
      return(column >= 0_si && column <= 5_si && column != 4_si &&
             at * 6_si + column < mData->dEdits.size() &&
             mData->dEdited[at * 6_si + column] ?
             mData->dEdits[at * 6_si + column] : String::EMPTY);
   }
   if (column == 4_si) {
      return(mData->dOwners[at]);
   }
   if (column >= 0_si && column <= 5_si && column != 4_si &&
       at * 6_si + column < mData->dEdits.size() && mData->dEdited[at * 6_si + column]) {
      // What the reader typed -- or ticked -- over the value the module
      // came with.
      return(mData->dEdits[at * 6_si + column]);
   }
   if (column == 5_si) {
      return(shipped[at]);
   }
   if (column == 6_si) {
      return(coverage[at]);
   }
   return(column == 0_si ? modules[at] :
          column == 1_si ? tests[at] : column == 2_si ? states[at] : runs[at]);
}

sbool ModuleModel::equals(const Object& other) const {
   const ModuleModel *that = Objects::getEqualsPointer(this, other);

   return(that != null && mData.equals(that->mData));
}

HashCode ModuleModel::hashCode() const {
   if (isNull()) {
      return(HashCode::ZERO);
   }
   return(mData.hashCode());
}

sbool ModuleModel::isNull() const {
   return(!mData);
}

String ModuleModel::toString() const {
   return(isNull() ? String::NULLSTR : "ModuleModel"_s);
}
} // namespace com::example::ui::controls
