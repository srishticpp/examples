// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the small table model behind ScenePlayground's Layout tab; implementation.
#include "com/example/ui/graphics/ModuleTable.hpp"

namespace com::example::ui::graphics {

ModuleTable::ModuleTable() : AbstractTableModel<String>(), DefaultObject() {
}

sint ModuleTable::rowCount() const {
   return(6_si);
}

sint ModuleTable::columnCount() const {
   return(3_si);
}

String ModuleTable::columnName(sint column) const {
   return(column == 0_si ? "Module"_s : column == 1_si ? "Depends on"_s : "Files"_s);
}

String ModuleTable::get(sint row, sint column) const {
   static const Array<String> names = Array<String>::of("lang"_s, "io"_s, "time"_s, "net"_s, "http"_s, "ui"_s);
   static const Array<String> needs = Array<String>::of("-"_s, "lang"_s, "unicode"_s, "io"_s, "net"_s,
                                                        "image"_s);

   return(column == 0_si ? names[row] : column == 1_si ? needs[row] : String::valueOf(40_si + row * 37_si));
}
} // namespace com::example::ui::graphics
