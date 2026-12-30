/*
 * Opens the Model/View Playground's window: the List, Table and Tree tabs beside the event log.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_PLAYGROUNDWINDOW_HPP
#define COM_EXAMPLE_MODELVIEW_PLAYGROUNDWINDOW_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Opens the Model/View Playground: the List, Table and Tree tabs, and
 *        beside them the log of every change their models fire.
 *
 * @details A static-only utility, called once from the function
 * `Application::run` is given.
 *
 * @par Usage
 * @code
 *   // in the application's main, which SRISHTI_UI_MAIN runs on the UI thread
 *   PlaygroundWindow::open(args);
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundWindow final {
public:

   /**
    * @brief Builds the window and opens it, on the tab @p arguments name first.
    * @details Call on the UI thread; the window stays open until it is closed.
    * @param arguments The program's arguments: "table" or "tree" first opens
    *        that tab, anything else the List.
    * @par Usage
    * @code
    *   PlaygroundWindow::open(Array<String>::of("tree"_s));
    * @endcode
    */
   static void open(Array<String> arguments);

private:
   PlaygroundWindow() = delete;
};
} // namespace com::example::modelview

#endif
