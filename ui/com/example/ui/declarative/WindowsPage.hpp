// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: WindowsPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's windows page: dialogs, pop-ups, toasts and workspaces in markup.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_WINDOWSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_WINDOWSPAGE_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The transient UI and workspaces of P8 batch 6 declared in markup. The bar shows each dialog -- a message, an input,
 * a dialog with a body and actions, a wizard, a colour, a font and a progress dialog -- each loaded afresh from a
 * document of its own whose root is the dialog, since a dialog is shown once; a toast loaded the same way; a message
 * dialog defined in the page's `<s:define>` and injected into the controller, shown once; and a pop-up defined there
 * and shown at its button. Below them an MDI area, a docking workspace and a tool bar area stand side by side. Each
 * result a dialog hands its completion handler is logged. The bench switches direction, theme, style sheet, the
 * enabled state and reduced motion, and Reset puts everything back. A static-only class.
 */
class WindowsPage final {
public:
   WindowsPage() = delete;

   /// The page's document: the bar, the workspaces and the event log in a SrishtiWindow.
   static String document();

   /// The document of one dialog the bar shows, by its tag: `MessageDialog`, `InputDialog`, `Dialog`, `Wizard`,
   /// `ColorDialog`, `FontDialog`, `ProgressDialog` or `Toast`.
   static String dialogDocument(const String& tag);

   /// The page's style sheet: the workspaces' colours.
   static String styleSheet();

   /// The size the window asks to open at.
   static Size openingSize();

   /// The smallest size the window may be dragged to, unless it opened smaller on a small screen.
   static Size minimumSize();

   /// Opens the loaded document's window at openingSize(), then holds it to minimumSize() or the size it opened at,
   /// whichever is smaller.
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_WINDOWSPAGE_HPP
