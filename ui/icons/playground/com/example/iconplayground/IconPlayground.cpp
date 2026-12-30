// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the Icon Playground. Every icon an application registers and
// every glyph the toolkit draws, as a gallery of tiles drawn the way a control
// draws its icon -- Icon::named() resolved through IconRegistry at each paint,
// never parsed or rasterised on the side. Choose a size from 12 to 64 pixels
// and every tile follows; switch the theme and the monochrome icons, written
// in currentColor, take the new ink while the logo swaps to its dark art. The
// selected icon is shown at the chosen size beside what the registry resolves
// it to now, and at every size side by side.
// Each class is a header and a source side by side in its package folder,
// com/example/iconplayground/, as a Java class is.
#include "com/example/iconplayground/PlaygroundWindow.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;

namespace com::example::iconplayground {

/// The playground's entry point: opens its window.
class IconPlayground {
public:
   static void main(sunused const Array<String>& args) {
      PlaygroundWindow::open();
   }
};
} // namespace com::example::iconplayground

SRISHTI_UI_MAIN(com::example::iconplayground::IconPlayground)
