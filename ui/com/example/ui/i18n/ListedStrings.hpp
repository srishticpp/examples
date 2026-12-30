// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a translation written in code -- the ResourceBundle each
// language of LanguageSwitchDemo is made of.
#pragma once

#ifndef COM_EXAMPLE_UI_I18N_LISTEDSTRINGS_HPP
#define COM_EXAMPLE_UI_I18N_LISTEDSTRINGS_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Pair.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/util/ListResourceBundle.hpp"

namespace com::example::ui::i18n {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::util;
/// @endcond

/**
 * @brief A translation listed in code: the module's keys, and the demo's own.
 *
 * It may hold any subset of the keys; what it lacks falls back to the
 * module's English. Copies share one list of pairs.
 */
class ListedStrings final : public ListResourceBundle {
public:
   /// @brief Creates a bundle answering @p pairs, each a key and its text.
   explicit ListedStrings(Array<Pair<String, String> > pairs);

   /// @brief Creates the null-state bundle.
   ListedStrings(snull);

protected:
   /// @brief The key-and-text pairs this bundle answers.
   Array<Pair<String, String> > getContents() const override;

private:
   struct Data {
      Array<Pair<String, String> > dPairs;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::i18n

#endif // COM_EXAMPLE_UI_I18N_LISTEDSTRINGS_HPP
