// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/assets/StationCatalog.hpp"

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Integer.hpp"

using namespace com::srishticpp::lang;

namespace com::example::assets {

Array<String> StationCatalog::rows(const String& csvText) {
  DynamicArray<String> rows;
  sint highest = Integer::MIN_VALUE;
  String highestName = "none"_s;
  const Array<String> lines = csvText.split("\n"_s);
  // Line 0 is the header row.
  for (sint i = 1_si; i < lines.length(); ++i) {
    const String line = lines[i].trim();
    if (line.isEmpty()) {
      continue;
    }
    const Array<String> fields = line.split(","_s);
    const sint elevation = Integer::parseInt(fields[2]);
    // "München" is 7 characters and 8 UTF-8 bytes. The asset is UTF-8 and so
    // is Srishti's String, so the bytes are used as read, never transcoded.
    rows.add(String::format("row\t{}  {} ({} characters)\t{} m"_s,
                            fields[0], fields[1], fields[1].codePointCount(), elevation));
    if (elevation > highest) {
      highest = elevation;
      highestName = fields[1];
    }
  }
  rows.add(String::format("ok\tHighest\t{} at {} m"_s, highestName, highest));
  return rows.toArray();
}

} // namespace com::example::assets
