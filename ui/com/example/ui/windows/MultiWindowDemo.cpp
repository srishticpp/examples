// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: manage several windows in one application.
//
// Windows are independent; the application exits on its own terms rather
// than when any particular window closes.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;

namespace com::example::ui::windows {

class MultiWindowDemo {
public:
   static void main(sunused const Array<String>& args) {
      Window::builder().title("Primary window"_s).bounds(
         Rectangle(100.0_sd, 100.0_sd, 420.0_sd, 260.0_sd))
      .content(SafePointer<Label>::create("Close both windows to exit"_s)).build().show();
      Window::builder().title("Second window"_s).bounds(
         Rectangle(560.0_sd, 160.0_sd, 360.0_sd, 220.0_sd))
      .content(SafePointer<Label>::create("Application retains shown windows"_s)).build().show();
   }
};
} // namespace com::example::ui::windows

SRISHTI_UI_MAIN(com::example::ui::windows::MultiWindowDemo)
