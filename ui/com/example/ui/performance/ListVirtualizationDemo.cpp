// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: show a million-row list without building a million widgets.
//
// The list asks a model for the rows it is about to display, so memory and
// startup cost track the visible window rather than the data size.
#include "com/example/ui/performance/MillionRows.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;

namespace com::example::ui::performance {

/** @brief Shows a million-row list whose rows are made only as they scroll into view. */
class ListVirtualizationDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<ListView<String> > list = SafePointer<ListView<String> >::create(
         SafePointer<MillionRows>::create());

      Window::builder().title("One million virtual rows"_s).bounds(
         Rectangle(220.0_sd, 220.0_sd, 480.0_sd, 560.0_sd)).content(list).build().show();
   }
};
} // namespace com::example::ui::performance

SRISHTI_UI_MAIN(com::example::ui::performance::ListVirtualizationDemo)
