// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Portable Srishti code that consumes the asset's text. It neither knows nor
// cares that the text came out of an APK.
#pragma once

#ifndef COM_EXAMPLE_ASSETS_STATIONCATALOG_HPP
#define COM_EXAMPLE_ASSETS_STATIONCATALOG_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::assets {

class StationCatalog final {
public:
  // One screen row per station in `csvText` (a header row, then
  // code,name,elevation), then the highest. Each row is
  // "<kind>\t<label>\t<value>", the format ResultsScreen.java draws.
  static com::srishticpp::lang::Array<com::srishticpp::lang::String> rows(
    const com::srishticpp::lang::String& csvText);

private:
  StationCatalog() = delete;
};

} // namespace com::example::assets

#endif // COM_EXAMPLE_ASSETS_STATIONCATALOG_HPP
