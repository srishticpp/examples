// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a list model ControlsPlayground loads twenty lines at a time, as the reader scrolls to its end.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_PAGEDLINES_HPP
#define COM_EXAMPLE_UI_CONTROLS_PAGEDLINES_HPP

#include "com/example/ui/controls/Log.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/** @brief Numbered lines served twenty at a time, up to five hundred. */
class PagedLines final : public AbstractListModel<String>, public DefaultObject {
public:
   /// Makes an empty list that notes each page it loads in @p log.
   explicit PagedLines(Log log);

   /// The lines loaded so far.
   sint size() const override;

   /// The line at @p index.
   String get(sint index) const override;

   /// Whether fewer than five hundred lines are loaded.
   sbool canFetchMore() const override;

   /// Loads the next twenty lines and announces them.
   void fetchMore() override;

private:
   struct Data {
      Log                  dLog{ null };
      DynamicArray<String> dLines;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_PAGEDLINES_HPP
