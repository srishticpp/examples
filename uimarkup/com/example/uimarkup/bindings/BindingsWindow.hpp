// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: BindingsWindow.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The bindings playground's view: its document, the registrations it needs, and how its window opens.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_BINDINGS_BINDINGSWINDOW_HPP
#define COM_EXAMPLE_UIMARKUP_BINDINGS_BINDINGSWINDOW_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::bindings {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The bindings playground's view, shared by the program and its regression test: the document, the registrations
 * it needs before it loads, and how its window opens. Markup has no scroll view yet, so the window opens at a size
 * that shows both columns and may not be dragged smaller than they need. A static-only class.
 */
class BindingsWindow final {
public:
   BindingsWindow() = delete;

   /// Registers the customer model and the two binding converters. Runs
   /// once a process; later calls do nothing.
   static void registerTypes();

   /// The document: two columns, the controls and the event log, in a SrishtiWindow.
   static String document();

   /// The size the window opens at, before the shell fits it to the screen.
   static Size openingSize();

   /// The smallest size the window may be dragged to, unless it opened smaller on a small screen.
   static Size minimumSize();

   /// Opens the loaded document's window at openingSize(), then holds it to minimumSize() -- or to the size it opened
   /// at, if the screen made that smaller. A SrishtiWindow makes its window when it opens: the size it opens at is
   /// the shell's, given before show(), and the limit is the window's, set after.
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::uimarkup::bindings

#endif // COM_EXAMPLE_UIMARKUP_BINDINGS_BINDINGSWINDOW_HPP
