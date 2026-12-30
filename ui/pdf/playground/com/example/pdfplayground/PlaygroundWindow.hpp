/*
 * Opens the PDF Playground's window: the view, its File and View menus, and its status line.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_PLAYGROUNDWINDOW_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_PLAYGROUNDWINDOW_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Opens the PDF Playground: the view with the sample document or the
 *        file named on the command line, the File, Edit and View menus, and
 *        the status line.
 *
 * @details File opens a PDF through the platform's file dialog, makes the
 * sample document again, and saves the open document back through
 * `PdfDocument::save()` -- Save to the file it came from, Save As elsewhere.
 * Edit writes through the pdf module: the information dictionary from a
 * form, the page's rotation, the page's removal after asking, a sticky note
 * where the reader last clicked on the Page tab, and the removal of the
 * annotation clicked there; the subtitle says while the document differs
 * from its file. View chooses a tab, steps through the pages, and zooms the
 * drawn page. A file is read and parsed off the UI thread; an encrypted
 * file asks for its password, and a file that cannot be opened -- no PDF,
 * or damaged past repair -- is said in the status line and changes nothing.
 * A static-only utility, called once from the function `Application::run`
 * is given.
 *
 * @par Usage
 * @code
 *   SafePointer<control::SrishtiWindow> window;
 *   Application::run(args, Function<void()>([args, &window]() {
 *      window = PlaygroundWindow::open(args);
 *   }));
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundWindow final {
public:

   /**
    * @brief Builds the window and opens it.
    * @details Call on the UI thread; the window stays open until it is closed.
    * @param arguments The program's arguments: the first, if any, names a PDF to open.
    * @return The shell handle; retain it while the application runs so menu actions can reach it weakly.
    * @par Usage
    * @code
    *   auto window = PlaygroundWindow::open(Array<String>::of("report.pdf"_s));
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::control::SrishtiWindow> open(Array<String> arguments);

private:
   PlaygroundWindow() = delete;
};
} // namespace com::example::pdfplayground

#endif
