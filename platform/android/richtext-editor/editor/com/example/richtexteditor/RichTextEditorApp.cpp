// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the Rich Text Editor. The framework's RichTextToolbar over the
// document, FULL and wrapping -- font family from FontManager, size, grow and
// shrink, bold to subscript, text colour and highlight, paragraph style and
// alignment, each control showing what the selection is, mixed where it is
// mixed, and tables -- links, followed with Primary and a click, and a sample
// table to begin with: Tab walks its cells, and rows, columns and its header
// row come from the toolbar and the context menu. Beside the document, its Markdown, under a notice of
// what Markdown leaves out; View hides it. Copy and paste keep the formatting,
// within the application and to and from other programs as HTML.
// Each class is a header and a source side by side in its package folder,
// com/example/richtexteditor/, as a Java class is.
#include "com/example/richtexteditor/EditorWindow.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;

namespace com::example::richtexteditor {

/// The playground's entry point: opens its window.
class RichTextEditorApp {
public:
   static void main(sunused const Array<String>& args) {
      EditorWindow::open();
   }
};
} // namespace com::example::richtexteditor

SRISHTI_UI_MAIN(com::example::richtexteditor::RichTextEditorApp)
