/*
 * The editor's File menu: New, Open, Save and Save As, as a Srishti Document by default.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_DOCUMENTFILES_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_DOCUMENTFILES_HPP

#include "com/example/richtexteditor/EditorView.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/Menu.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using com::srishticpp::io::File;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief The editor's File menu: New, Open, Save and Save As, with the
 *        window's title naming the file and marking unsaved changes.
 *
 * @details A document is kept in a Srishti Document, `.sdoc`, through the
 * framework's `SrishtiDocumentFormat`: it holds everything the editor does,
 * so Open and Save default to it and ask nothing. Save As also writes Markdown
 * (`.md`), plain text (`.txt`) and HTML (`.html`) -- the public
 * `MarkdownFormat` and `PlainTextFormat`, and the HTML a copy carries -- and
 * Open reads Markdown and plain text as well. Markdown and plain text hold only part of a document, so a
 * save to them that would leave formatting out says which and asks first; HTML
 * is an export, which leaves the document's own file as it was. A file's kind
 * is its extension, and a name with none is given `.sdoc`.
 * Unsaved changes are the editor's history away from where it was opened or
 * last saved: New, Open and closing the window ask to save them first. While
 * there are any, a recovery copy (`RecoveryCopy`) is written as a Srishti
 * Document under `~/.srishti/recovery/` -- or `-Drichtexteditor.recoveryDir` --
 * once editing pauses for two seconds, and removed only once they are saved,
 * let go when asked, or the window closes with none; a copy a session left
 * behind is offered when the editor next opens and restored as an unsaved
 * document, and until the reader answers nothing writes over it or removes
 * it. One that cannot be read is set aside under another name, not removed. A
 * static-only utility; what it keeps lives in the menu's commands and the
 * window's close handler, so it lives as long as the window.
 *
 * @par Usage
 * @code
 *   bar->addMenu(DocumentFiles::install(shell, view));
 * @endcode
 *
 * @since SCPP1.0
 */
class DocumentFiles final {
public:
   DocumentFiles() = delete;

   /**
    * @brief Builds the File menu for @p view in @p shell, sets the title, and
    *        guards the window's close against unsaved changes.
    * @param shell The editor's window, held weakly.
    * @param view The editor's view, held weakly.
    * @return The File menu, for the menu bar.
    * @par Usage
    * @code
    *   bar->addMenu(DocumentFiles::install(shell, view));
    * @endcode
    */
   static SafePointer<Menu> install(SafePointer<SrishtiWindow> shell, SafePointer<EditorView> view);

private:
   struct State;

   /// Sets the window's title from the file's name and whether there are unsaved changes.
   static void retitle(const SafePointer<State>& state);

   /// Runs @p then once unsaved changes are saved or let go; nothing if the reader cancels.
   static void unlessUnsaved(SafePointer<State> state, Function<void()> then);

   /// Opens a document the reader chooses, unsaved changes asked about first.
   static void open(SafePointer<State> state);

   /// Saves to the document's file, or asks for one; then runs @p then.
   static void save(SafePointer<State> state, Function<void()> then);

   /// Asks for a file and saves to it; then runs @p then.
   static void saveAs(SafePointer<State> state, Function<void()> then);

   /// Asks for a file and writes the document's pages to it as a PDF, text as text; the document is unchanged.
   static void savePdf(SafePointer<State> state);

   /// Writes the document to @p file in the format its extension names, asking first if formatting would be lost.
   static void write(SafePointer<State> state, File file, Function<void()> then);

   /// Whether the document has changes no file holds: its history away from clean, or restored from a copy.
   static sbool hasUnsaved(const SafePointer<State>& state);

   /// Writes the recovery copy once editing pauses while there are unsaved changes.
   static void keepRecovery(SafePointer<State> state);

   /// The document's changes are in a file or let go: no copy of this session's, none pending, nothing restored.
   static void settle(SafePointer<State> state);

   /// Offers the recovery copy a session left behind, and restores it as an unsaved document.
   static void offerRecovery(SafePointer<State> state);

   /// Says @p message in a dialog over the window.
   static void tell(const SafePointer<State>& state, const String& title, const String& message);
};
} // namespace com::example::richtexteditor

#endif
