// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the in-code translation bundle LanguageSwitchDemo installs.
#include "com/example/ui/i18n/ListedStrings.hpp"

namespace com::example::ui::i18n {

ListedStrings::ListedStrings(Array<Pair<String, String> > pairs)
   : ListResourceBundle(), mData(SafePointer<Data>::create()) {
   mData->dPairs = pairs;
}

ListedStrings::ListedStrings(snull) : Object(null), ListResourceBundle(null), mData(null) {
}

Array<Pair<String, String> > ListedStrings::getContents() const {
   return(mData->dPairs);
}
} // namespace com::example::ui::i18n
