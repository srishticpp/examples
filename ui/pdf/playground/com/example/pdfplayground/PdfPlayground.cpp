// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the PDF Playground. What the pdf module reads of a document,
// page by page: native page appearance on Windows, extracted words on other
// platforms, under the rectangles of its
// annotations; the page's text; its content stream one operation to a line;
// the dictionaries behind it; its annotations and the form's fields; and the
// document's own facts -- version, information dictionary, metadata,
// bookmarks, parser issues. The pages and bookmarks beside it choose the
// page. It opens on a three-page guide it makes itself: painted through the
// ui module's PdfPrinter, then given its title, its bookmarks and three
// annotations by the pdf module. Open PDF reads a file of your own (or run
// it with one's path), and Save As writes the document back through
// PdfDocument::save().
// Each class is a header and a source side by side in its package folder,
// com/example/pdfplayground/, as a Java class is.
#include "com/example/pdfplayground/PlaygroundWindow.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/ui/Application.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;

namespace com::example::pdfplayground {

/// The playground's entry point: opens its window.
class PdfPlayground {
public:
   static void main(const Array<String>& args) {
      // The visible window retains shell state, but the menus need the shell
      // object itself to remain available through their weak handles.
      SafePointer<control::SrishtiWindow> window;

      Application::run(args, Function<void()>([args, &window]() {
            window = PlaygroundWindow::open(args);
         }));
   }
};
} // namespace com::example::pdfplayground

SRISHTI_MAIN(com::example::pdfplayground::PdfPlayground)
