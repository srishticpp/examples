// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the small table model behind ScenePlayground's Layout tab.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_MODULETABLE_HPP
#define COM_EXAMPLE_UI_GRAPHICS_MODULETABLE_HPP

#include "com/example/ui/graphics/TurnHandle.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::scene;
/// @endcond

/** @brief A table of the framework's modules, to have columns worth carrying, resizing and hiding. */
class ModuleTable final : public AbstractTableModel<String>, public DefaultObject {
public:
   ModuleTable();

   sint rowCount() const override;

   sint columnCount() const override;

   String columnName(sint column) const override;

   String get(sint row, sint column) const override;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_MODULETABLE_HPP
