// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: SlotsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's slots and images page.
 */

#include "com/example/ui/declarative/SlotsController.hpp"
#include "com/example/ui/declarative/SlotsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/ui/control/ToggleButton.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::control::ToggleButton;

SlotsController::SlotsController() : PlaygroundBench(SlotsPage::styleSheet()) {
}

void SlotsController::imageClicked() {
   append("Image clicked: the fitted badge"_s);
}

void SlotsController::record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) {
   SafePointer<ToggleButton> toggle = Class::tryCast<ToggleButton>(component);

   if (toggle) {
      const sbool selected = toggle->isSelected();

      out.add(Function<void()>([toggle, selected]() mutable {
            toggle->setSelected(selected);
         }));
   }
}
} // namespace com::example::ui::declarative
