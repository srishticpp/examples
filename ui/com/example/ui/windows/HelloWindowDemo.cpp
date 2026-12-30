// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: open a window with a label in it.
//
// The smallest complete desktop program: SRISHTI_UI_MAIN starts the event
// loop and runs main on it, and main builds and shows the window. The program
// ends when the window closes.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;

namespace com::example::ui::windows {

class HelloWindowDemo {
public:
   static void main(sunused const Array<String>& args) {
      Window::builder().title("Hello, Srishti"_s)
      .bounds(Rectangle(100.0_sd, 100.0_sd, 420.0_sd, 180.0_sd))
      .content(SafePointer<Label>::create("Hello from one portable desktop UI"_s))
      .build().show();
   }
};
} // namespace com::example::ui::windows

SRISHTI_UI_MAIN(com::example::ui::windows::HelloWindowDemo)
