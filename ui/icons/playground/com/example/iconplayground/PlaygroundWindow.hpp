/*
 * Opens the Icon Playground's window.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_PLAYGROUNDWINDOW_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_PLAYGROUNDWINDOW_HPP

namespace com::example::iconplayground {
/**
 * @brief Opens the Icon Playground: registers its icons, then shows them in
 *        a window of their own.
 *
 * @details A static-only utility, called once from the function
 * `Application::run` is given.
 *
 * @par Usage
 * @code
 *   // in the application's main, which SRISHTI_UI_MAIN runs on the UI thread
 *   PlaygroundWindow::open();
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundWindow final {
public:

   /**
    * @brief Registers the playground's icons, builds the window and opens it.
    * @details Call on the UI thread; the window stays open until it is closed.
    * @par Usage
    * @code
    *   PlaygroundWindow::open();
    * @endcode
    */
   static void open();

private:
   PlaygroundWindow() = delete;
};
} // namespace com::example::iconplayground

#endif
