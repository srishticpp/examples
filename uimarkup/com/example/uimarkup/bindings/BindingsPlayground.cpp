// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: bindings, declared in markup and kept by the loader.
//
// Every attribute of the document (BindingsWindow.cpp) written ${...} is a binding to a property of the controller,
// found by name: ${name} is the controller's nameProperty(). ${name} follows one way -- the label shows the controller's value, and its setter
// refuses while it is bound -- and ${name, twoWay} keeps both in step, the control taking the controller's value first.
// ${volume, converter=percent} goes through a binding converter the program registers; ${customer.name} steps
// through the customer the controller holds now, and shows nothing while it holds none.
//
// Type in the field, drag the slider, tick the check boxes: the controller's values change and every label bound to
// them follows, and each change is written to the event log. The buttons set values from code, swap the customer,
// try a C++ write to a bound label (refused), take the name label out of the window -- unbound there, so a write is
// accepted -- and put it back, bound again, and reset everything. A field bound one way reads as read-only.
//
// The document, the registrations and the window's sizes are in BindingsWindow, which the playground's regression test
// opens too.
#include "com/example/uimarkup/bindings/BindingsWindow.hpp"
#include "com/srishticpp/lang/StaticObject.hpp"
#include "com/srishticpp/ui/UiMain.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;

namespace com::example::uimarkup::bindings {

/// Registers the controller, the model and the two converters, loads the document and opens its window.
class BindingsPlayground {
public:
   static void main(sunused const Array<String>& args) {
      BindingsWindow::registerTypes();
      // Kept for the life of the program: the bindings, like the window, work only while their LoadedUi lives.
      static LoadedUi& loaded = StaticObject<LoadedUi>::of(
         MarkupLoader().loadDocument(BindingsWindow::document(), "views/bindings.xml"_s, MarkupLoadOptions()));

      BindingsWindow::open(loaded);
   }
};
} // namespace com::example::uimarkup::bindings

SRISHTI_UI_MAIN(com::example::uimarkup::bindings::BindingsPlayground)
