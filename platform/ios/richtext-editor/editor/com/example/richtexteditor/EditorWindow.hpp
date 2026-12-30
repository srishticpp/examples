/*
 * Opens the Rich Text Editor's window: the editor view, its menus and its status line.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_EDITORWINDOW_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_EDITORWINDOW_HPP

namespace com::example::richtexteditor {
/**
 * @brief Opens the Rich Text Editor: the sample document in an editor view,
 *        the Edit, Format and View menus, and the status line.
 *
 * @details A static-only utility, called once from the function
 * `Application::run` is given.
 *
 * @par Usage
 * @code
 *   // in the application's main, which SRISHTI_UI_MAIN runs on the UI thread
 *   EditorWindow::open();
 * @endcode
 *
 * @since SCPP1.0
 */
class EditorWindow final {
public:

   /**
    * @brief Builds the window and opens it.
    * @details Call on the UI thread; the window stays open until it is closed.
    * @par Usage
    * @code
    *   EditorWindow::open();
    * @endcode
    */
   static void open();

private:
   EditorWindow() = delete;
};
} // namespace com::example::richtexteditor

#endif
