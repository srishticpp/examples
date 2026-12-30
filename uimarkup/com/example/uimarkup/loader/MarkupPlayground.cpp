// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: a window loaded from markup, with its controller, handlers and injections.
//
// The document (PlaygroundWindow.cpp) is the whole view: a SrishtiWindow, buttons, labels and an empty column for
// the event log. It names its controller with s:controller, and each button's onAction names a handler. MarkupLoader checks the
// document against the registry and the controller's reflection before it builds anything, then builds it, injects
// the two components the controller asks for by s:id, connects the handlers and calls the controller's initializer.
// Loading shows nothing; LoadedUi::show() opens the window. The program keeps the LoadedUi for as long as the window
// should work: it owns the controller, and the handlers hold the controller only weakly.
//
// Press the buttons with the mouse or the keyboard (Tab, then Enter or Space). Toggle disables Optional, after which
// pressing it -- with the mouse, the keyboard, fire() from code or an accessible press -- logs nothing; the button in
// the disabled row never does. Reset empties the log. The strip's Sync and Settings, the rail's Home and the status
// areas are put there by property elements (<SrishtiWindow.strip>), which hand each element to the window's slot.
// PlaygroundWindow also holds the registrations and the window's minimum size, which the regression test opens too.
#include "com/example/uimarkup/loader/PlaygroundWindow.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;

namespace com::example::uimarkup::loader {

/// Loads the playground's document and opens its window.
class MarkupPlayground {
public:
   static void main(sunused const Array<String>& args) {
      // Kept for the life of the program: the window works only while its LoadedUi lives.
      static LoadedUi& loaded = StaticObject<LoadedUi>::of(
         MarkupLoader().loadDocument(PlaygroundWindow::document(), "views/playground.xml"_s, MarkupLoadOptions()));

      PlaygroundWindow::open(loaded);
   }
};
} // namespace com::example::uimarkup::loader

SRISHTI_UI_MAIN(com::example::uimarkup::loader::MarkupPlayground)
