// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundWindow.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The markup playground's view: its document, the registrations it needs, and how its window opens.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_LOADER_PLAYGROUNDWINDOW_HPP
#define COM_EXAMPLE_UIMARKUP_LOADER_PLAYGROUNDWINDOW_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::loader {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The markup playground's view, shared by the program and its regression test: the document, the registrations it
 * needs before it loads, and how its window opens. Markup has no scroll view yet, so the window may not be dragged
 * smaller than its content needs. A static-only class.
 */
class PlaygroundWindow final {
public:
   PlaygroundWindow() = delete;

   /// The document: buttons, labels and the event log in a SrishtiWindow, with items in its strip, rail and status.
   static String document();

   /// The smallest size the window may be dragged to, unless it opened smaller on a small screen: the button row and
   /// eight log lines.
   static Size minimumSize();

   /// Opens the loaded document's window at the platform's size, then holds it to minimumSize() -- or to the size it
   /// opened at, if the screen made that smaller. A SrishtiWindow makes its window when it opens, so the limit is set
   /// after show().
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::uimarkup::loader

#endif // COM_EXAMPLE_UIMARKUP_LOADER_PLAYGROUNDWINDOW_HPP
