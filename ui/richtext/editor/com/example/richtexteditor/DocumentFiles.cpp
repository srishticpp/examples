// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/DocumentFiles.hpp"

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/example/richtexteditor/Kind.hpp"
#include "com/example/richtexteditor/RecoveryCopy.hpp"
#include "com/example/richtexteditor/StyleReport.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/richtext/format/SrishtiDocumentFormat.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::io;
using com::srishticpp::time::Duration;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::richtext::format;

struct DocumentFiles::State {
   WeakPointer<SrishtiWindow> dShell;
   /// The shell kept alive while its window is open: nothing else holds it
   /// once open() returns, and every weak handle to it would come back empty.
   /// Let go when the window closes, which ends the cycle through its menu.
   SafePointer<SrishtiWindow> dKeep{ null };
   WeakPointer<EditorView>    dView;
   /// The file the document was opened from or last saved to; null-state for one never saved.
   File                       dFile{ null };
   /// Set once the reader has answered for unsaved changes, so the close that follows goes through.
   sbool                      dClosing = false;
   /// The document was restored from a recovery copy: unsaved, though its history is clean.
   sbool                      dRecovered = false;
   /// The recovery copy waiting for a pause in editing; null-state when none is.
   ScheduledTask              dPending{ null };
   /// This session's recovery copy, or an earlier one's waiting for the reader's answer.
   RecoveryCopy               dRecovery{ null };
};

namespace {
/// The window's own name, after the document's.
const String APPLICATION = "Rich Text Editor"_s;

/**
 * How long editing pauses before the recovery copy is written. A function, not
 * a namespace-scope constant: building a Duration at static initialization
 * reaches another library's statics before they exist, and aborted the
 * program before main().
 */
Duration recoveryPause() {
   return(Duration::ofSeconds(2_sl));
}

/** What @p file is: a name with no extension we know is a Srishti Document. */
Kind kindOf(const File& file) {
   const String name = file.getName().toLowerCase();

   if (name.endsWith(".md"_s) || name.endsWith(".markdown"_s)) {
      return(Kind::MARKDOWN);
   }
   if (name.endsWith(".txt"_s)) {
      return(Kind::TEXT);
   }
   if (name.endsWith(".html"_s) || name.endsWith(".htm"_s)) {
      return(Kind::HTML);
   }
   return(Kind::SRISHTI);
}

/** @p file with `.sdoc` after a name that has no extension of a kind it can be written as. */
File withExtension(const File& file) {
   const String name  = file.getName().toLowerCase();
   const sbool  known = name.endsWith("."_s + SrishtiDocumentFormat::EXTENSION) || name.endsWith(".md"_s) ||
                        name.endsWith(".markdown"_s) || name.endsWith(".txt"_s) || name.endsWith(".html"_s) ||
                        name.endsWith(".htm"_s);

   return(known ? file : File(file.getPath() + "."_s + SrishtiDocumentFormat::EXTENSION));
}

/// What Open offers: a Srishti Document first, then what can be read as one.
Array<FileDialogFilter> openFilters() {
   return(Array<FileDialogFilter>::of(
             FileDialogFilter("Srishti Document"_s, Array<String>::of(SrishtiDocumentFormat::EXTENSION)),
             FileDialogFilter("Markdown"_s, Array<String>::of("md"_s, "markdown"_s)),
             FileDialogFilter("Plain text"_s, Array<String>::of("txt"_s))));
}

/// What Save As offers: a Srishti Document first, then Markdown, plain text and HTML.
Array<FileDialogFilter> saveFilters() {
   return(Array<FileDialogFilter>::of(
             FileDialogFilter("Srishti Document"_s, Array<String>::of(SrishtiDocumentFormat::EXTENSION)),
             FileDialogFilter("Markdown"_s, Array<String>::of("md"_s, "markdown"_s)),
             FileDialogFilter("Plain text"_s, Array<String>::of("txt"_s)),
             FileDialogFilter("HTML"_s, Array<String>::of("html"_s, "htm"_s))));
}

/// The text format @p kind is read and written in: Markdown or plain text.
SafePointer<RichTextFormat> formatOf(Kind kind) {
   if (kind == Kind::TEXT) {
      return(SafePointer<RichTextFormat>(SafePointer<PlainTextFormat>::create()));
   }
   return(SafePointer<RichTextFormat>(SafePointer<MarkdownFormat>::create()));
}

/// Waits off the UI thread for @p pending, and hands its value back to the UI thread.
template<typename T>
void whenDone(CompletableFuture<T> pending, Function<void(T)> then) {
   EventQueue          owner   = EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([pending, then, owner]() mutable {
            T value(null);

            try {
               value = pending.get();
            } catch (const Throwable&) {
               return;   // the dialog could not be shown: there is no answer to hand back
            }
            owner.invokeLater(Function<void()>([then, value]() mutable {
               then.apply(value);
            }));
         });

   waiting->start();
   waiting->detach();
}

/// A menu item running @p action.
SafePointer<MenuItem> item(const String& text, const String& id, Function<void()> action, const String& keys) {
   return(SafePointer<MenuItem>::create(text, Command(id, action), KeyGesture(keys)));
}
} // namespace

SafePointer<Menu> DocumentFiles::install(SafePointer<SrishtiWindow> shell, SafePointer<EditorView> view) {
   shell.requireNonNull("shell");
   view.requireNonNull("view");
   SafePointer<State> state = SafePointer<State>::create();

   state->dShell    = WeakPointer<SrishtiWindow>(shell);
   state->dRecovery = RecoveryCopy(RecoveryCopy::defaultDirectory(), "UiRichTextEditor"_s);
   state->dKeep     = shell;
   state->dView     = WeakPointer<EditorView>(view);
   // The sample the editor opens with is a document never saved, and nothing in it is a change yet.
   view->editor()->undoStack()->setClean();
   view->editor()->undoStack()->onCleanChanged(Function<void(sbool)>([state](sbool) {
         retitle(state);
      }));
   // One answer to "may this close", for the button, the desktop and a call alike.
   shell->setCloseRequestHandler(Function<sbool()>([state]() mutable {
         SafePointer<EditorView> held = state->dView.lock();

         if (state->dClosing || !held || !hasUnsaved(state)) {
            settle(state);   // nothing unsaved is left behind: no copy of this session's to offer next time
            // The view lets the window go first, since it holds the view that
            // holds it, and the state lets the shell go.
            if (held) {
               held->setOwner(Window(null));
            }
            state->dKeep = SafePointer<SrishtiWindow>(null);
            return(true);
         }
         unlessUnsaved(state, Function<void()>([state]() mutable {
            state->dClosing = true;
            if (SafePointer<SrishtiWindow> window = state->dShell.lock()) {
               (void)window->requestClose();
            }
         }));
         return(false);
      }));

   SafePointer<Menu> file = SafePointer<Menu>::create("File"_s);

   file->addItem(item("New"_s, "file.new"_s, Function<void()>([state]() {
         unlessUnsaved(state, Function<void()>([state]() mutable {
            if (SafePointer<EditorView> held = state->dView.lock()) {
               // A new document on the page its reader's region prints on, kept with it when saved.
               held->editor()->setDocument(RichTextDocument().withPageSetup(
                                              RichTextPageSetup::defaultFor(Locale::getDefault())));
               held->editor()->undoStack()->setClean();
               settle(state);
               state->dFile = File(null);
               held->showTab(EditorView::HOME_TAB);
               held->focusDocument();
               retitle(state);
            }
         }));
      }), "Primary+N"_s));
   file->addItem(item("Open..."_s, "file.open"_s, Function<void()>([state]() {
         open(state);
      }), "Primary+O"_s));
   file->addSeparator();
   file->addItem(item("Save"_s, "file.save"_s, Function<void()>([state]() {
         save(state, Function<void()>());
      }), "Primary+S"_s));
   file->addItem(item("Save As..."_s, "file.saveAs"_s, Function<void()>([state]() {
         saveAs(state, Function<void()>());
      }), "Primary+Shift+S"_s));
   file->addSeparator();
   // The document as pages on a printer, through the platform's print panel; off where the platform does not print.
   file->addItem(SafePointer<MenuItem>::create("Print..."_s, Command("file.print"_s, Function<void()>([state]() {
         if (SafePointer<EditorView> held = state->dView.lock()) {
            (void)held->editor()->print();   // a cancelled panel or a refusal needs no answer here
         }
      }), Function<sbool()>([state]() {
         SafePointer<EditorView> held = state->dView.lock();

         return(held && held->editor()->canPrint());
      })), KeyGesture("Primary+P"_s)));
   // The same pages shown first, in the framework's preview, with Print going on to the panel.
   file->addItem(SafePointer<MenuItem>::create("Print Preview..."_s, Command("file.printPreview"_s,
                                                                             Function<void()>([state]() {
         SafePointer<EditorView>    held  = state->dView.lock();
         SafePointer<SrishtiWindow> shell = state->dShell.lock();

         if (held && shell) {
            (void)print::Printer::showPrintPreview(shell->window(), held->editor()->printJob(shell->window().title()));
         }
      }), Function<sbool()>([state]() {
         SafePointer<EditorView> held = state->dView.lock();

         return(held && held->editor()->canPrint());
      }))));
   // The same pages as a PDF, text as text, wherever the reader chooses.
   file->addItem(SafePointer<MenuItem>::create("Save as PDF..."_s, Command("file.savePdf"_s, Function<void()>(
                                                                              [state]() {
         savePdf(state);
      }))));
   // No shortcut, as in Word: Primary+Shift+P is Format > Superscript here.
   file->addItem(SafePointer<MenuItem>::create("Page Setup..."_s, Command("file.pageSetup"_s, Function<void()>(
                                                                             [state]() {
         if (SafePointer<EditorView> held = state->dView.lock()) {
            held->editor()->showPageSetupDialog();
         }
      }))));
   // A recovery copy while the document has unsaved changes, written once
   // editing pauses; gone once it has none.
   (void)view->editor()->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                             [state](SafePointer<Event>) {
         keepRecovery(state);
      }));
   retitle(state);
   // A copy left behind is a session that ended with unsaved changes: offered
   // once the window is up.
   if (state->dRecovery.isInherited()) {
      EventQueue::current().invokeLater(Function<void()>([state]() {
            offerRecovery(state);
         }));
   }
   return(file);
}

void DocumentFiles::retitle(const SafePointer<State>& state) {
   SafePointer<SrishtiWindow> shell = state->dShell.lock();
   SafePointer<EditorView>    view  = state->dView.lock();

   if (!shell || !view) {
      return;
   }
   const sbool unsaved = hasUnsaved(state);
   // The application alone for the sample untouched; the document's name
   // before it otherwise, a dot before that while it has unsaved changes.
   const String name = state->dFile.isNull() ? "Untitled"_s : state->dFile.getName();

   shell->setTitle(state->dFile.isNull() && !unsaved ? APPLICATION :
                   String::format(u8"{}{} — {}"_s, unsaved ? u8"• "_s : String::EMPTY, name, APPLICATION));
}

void DocumentFiles::unlessUnsaved(SafePointer<State> state, Function<void()> then) {
   SafePointer<EditorView>    view  = state->dView.lock();
   SafePointer<SrishtiWindow> shell = state->dShell.lock();

   if (!view || !shell) {
      return;
   }
   if (!hasUnsaved(state)) {
      then.apply();
      return;
   }
   const String  name = state->dFile.isNull() ? "this document"_s : state->dFile.getName();
   MessageDialog question(MessageType::QUESTION, "Save changes?"_s,
                          String::format("Save the changes to {} first? Not saving loses them."_s, name),
                          Array<String>(), Array<MessageDialogButton>::of(MessageDialogButton::YES,
                                                                          MessageDialogButton::NO,
                                                                          MessageDialogButton::CANCEL));

   whenDone(question.show(shell->window()), Function<void(DialogResult)>([state, then](DialogResult answer) {
         if (answer.actionId().equals("yes"_s)) {
            save(state, then);   // then only once it is saved
         } else if (answer.actionId().equals("no"_s)) {
            Function<void()> go = then;

            go.apply();
         }
      }));
}

void DocumentFiles::open(SafePointer<State> state) {
   unlessUnsaved(state, Function<void()>([state]() mutable {
         SafePointer<SrishtiWindow> shell = state->dShell.lock();

         if (!shell) {
            return;
         }
         const FileDialogRequest request(FileDialogMode::OPEN_FILE, "Open a document"_s, File(null), String::EMPTY,
                                         openFilters());

         whenDone(FileDialog::show(shell->window(), request), Function<void(FileDialogResult)>(
                     [state](FileDialogResult chosen) mutable {
            SafePointer<EditorView> view = state->dView.lock();

            if (!view || !chosen.isAccepted() || chosen.files().length() == 0_si) {
               return;
            }
            const File file = chosen.files()[0_si];
            RichTextDocument document(null);

            try {
               document = kindOf(file) == Kind::SRISHTI ? SrishtiDocumentFormat::read(file) :
                          formatOf(kindOf(file))->read(Files::readString(file));
            } catch (const Throwable&) {
               tell(state, "Could not open"_s, String::format("{} could not be read."_s, file.getName()));
               return;
            }
            view->editor()->setDocument(document);
            view->editor()->undoStack()->setClean();
            settle(state);
            state->dFile = file;
            view->showTab(EditorView::HOME_TAB);
            view->focusDocument();
            retitle(state);
         }));
      }));
}

void DocumentFiles::save(SafePointer<State> state, Function<void()> then) {
   if (state->dFile.isNull()) {
      saveAs(state, then);
   } else {
      write(state, state->dFile, then);
   }
}

void DocumentFiles::saveAs(SafePointer<State> state, Function<void()> then) {
   SafePointer<SrishtiWindow> shell = state->dShell.lock();

   if (!shell) {
      return;
   }
   const String suggested = state->dFile.isNull() ? "document."_s + SrishtiDocumentFormat::EXTENSION :
                            state->dFile.getName();
   const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Save the document"_s, File(null), suggested,
                                   saveFilters());

   whenDone(FileDialog::show(shell->window(), request), Function<void(FileDialogResult)>(
               [state, then](FileDialogResult chosen) {
         if (chosen.isAccepted() && chosen.files().length() > 0_si) {
            write(state, withExtension(chosen.files()[0_si]), then);
         }
      }));
}

void DocumentFiles::savePdf(SafePointer<State> state) {
   SafePointer<SrishtiWindow> shell = state->dShell.lock();

   if (!shell) {
      return;
   }
   // Named after the document's file, as a PDF; the document itself is not touched, nor which file is its own.
   const String            name = state->dFile.isNull() ? "document"_s : state->dFile.getName();
   const sint              dot  = name.lastIndexOf("."_s);
   const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Save as PDF"_s, File(null),
                                   (dot > 0_si ? name.substring(0_si, dot) : name) + ".pdf"_s,
                                   Array<FileDialogFilter>::of(FileDialogFilter("PDF"_s, Array<String>::of("pdf"_s))));

   whenDone(FileDialog::show(shell->window(), request), Function<void(FileDialogResult)>(
               [state](FileDialogResult chosen) {
         SafePointer<EditorView>    view  = state->dView.lock();
         SafePointer<SrishtiWindow> shell = state->dShell.lock();

         if (!chosen.isAccepted() || chosen.files().length() == 0_si || !view || !shell) {
            return;
         }
         const File given = chosen.files()[0_si];
         const File file  = given.getName().toLowerCase().endsWith(".pdf"_s) ? given :
                            File(given.getPath() + ".pdf"_s);

         // The pages print() would send, written with their text as text, on the UI thread where they are laid out.
         try {
            print::PdfPrinter::write(view->editor()->printJob(shell->window().title()), file);
         } catch (const Throwable&) {
            tell(state, "Could not save"_s, String::format("{} could not be written."_s, file.getName()));
            return;
         }
         // Good news, not an error: an information notice.
         MessageDialog saved(MessageType::INFORMATION, "Saved as PDF"_s,
                             String::format("{} holds the document's pages, text as text. Save the document itself "
                                            "to keep it."_s, file.getName()),
                             Array<String>(), Array<MessageDialogButton>::of(MessageDialogButton::OK));

         (void)saved.show(shell->window());
      }));
}

void DocumentFiles::write(SafePointer<State> state, File file, Function<void()> then) {
   SafePointer<EditorView>    view  = state->dView.lock();
   SafePointer<SrishtiWindow> shell = state->dShell.lock();

   if (!view || !shell) {
      return;
   }
   const RichTextDocument document = view->editor()->document();
   const Kind             kind     = kindOf(file);

   if (kind == Kind::HTML) {
      // An export: the HTML a copy carries, which holds all the document does, but is not read back here --
      // the document's own file, and whether it has unsaved changes, are as they were.
      try {
         Files::writeString(file, RichTextEditor::clipboardHtmlOf(document));
      } catch (const Throwable&) {
         tell(state, "Could not save"_s, String::format("{} could not be written."_s, file.getName()));
         return;
      }
      // Not the save a New, an Open or a close was waiting on: HTML is not opened here, so the document is still
      // unsaved, and going on would lose it. What waited stays undone until the document itself is saved.
      if (!then.isNull()) {
         tell(state, "Exported as HTML"_s,
              String::format("{} holds a copy to open elsewhere. Save the document itself to keep it."_s,
                             file.getName()));
      }
      return;
   }
   if (kind == Kind::SRISHTI) {
      // The document whole: nothing to ask, and the file it is kept in from now on.
      try {
         SrishtiDocumentFormat::write(document, file);
      } catch (const Throwable&) {
         tell(state, "Could not save"_s, String::format("{} could not be written."_s, file.getName()));
         return;
      }
      state->dFile = file;
      view->editor()->undoStack()->setClean();
      settle(state);
      retitle(state);
      if (!then.isNull()) {
         Function<void()> go = then;

         go.apply();
      }
      return;
   }
   const SafePointer<RichTextFormat> format = formatOf(kind);
   // Saved, the file is the document's and its history clean: the title loses its dot.
   const String failed = String::format("{} could not be written."_s, file.getName());
   const Function<void(LossPolicy)> store([state, file, document, format, then, failed](LossPolicy policy) mutable {
                                          try {
                                             Files::writeString(file, format->write(document, policy));
                                          } catch (const Throwable&) {
                                             tell(state, "Could not save"_s, failed);
                                             return;
                                          }
                                          state->dFile = file;
                                          if (SafePointer<EditorView> held = state->dView.lock()) {
                                             held->editor()->undoStack()->setClean();
                                             settle(state);
                                          }
                                          retitle(state);
                                          if (!then.isNull()) {
                                             then.apply();
                                          }
         });
   const Array<FormatLoss> lost = format->losses(document);

   if (lost.length() == 0_si) {
      Function<void(LossPolicy)> go = store;

      go.apply(LossPolicy::REFUSE);   // nothing to lose
      return;
   }
   // The format cannot hold all of it: say what it leaves out, and ask.
   DynamicArray<String> names(lost.length());

   for (sint i = 0_si; i < lost.length(); ++i) {
      names.add(String::format("No {} in the file"_s, StyleReport::lossName(lost[i])));
   }
   MessageDialog question(MessageType::WARNING, "Save loses formatting"_s,
                          String::format("{} cannot hold some of this document's formatting. The document in the "
                                         "editor keeps it; the file would not. Save anyway?"_s, format->name()),
                          names.releaseAsArray(), Array<MessageDialogButton>::of(MessageDialogButton::YES,
                                                                                 MessageDialogButton::CANCEL));

   whenDone(question.show(shell->window()), Function<void(DialogResult)>([store](DialogResult answer) {
         if (answer.isAccepted()) {
            Function<void(LossPolicy)> go = store;

            go.apply(LossPolicy::ALLOW);
         }
      }));
}

sbool DocumentFiles::hasUnsaved(const SafePointer<State>& state) {
   SafePointer<EditorView> view = state->dView.lock();

   return(view && (state->dRecovered || !view->editor()->undoStack()->isClean()));
}

void DocumentFiles::keepRecovery(SafePointer<State> state) {
   if (!state->dPending.isNull()) {
      (void)state->dPending.cancel();
      state->dPending = ScheduledTask(null);
   }
   // Back to what the file holds, the last copy stays until a save or a close lets it go: work is kept
   // on disk longer than it needs to be, never shorter.
   if (!hasUnsaved(state)) {
      return;
   }
   state->dPending = EventQueue::current().schedule(Function<void()>([state]() mutable {
         state->dPending = ScheduledTask(null);
         SafePointer<EditorView> view = state->dView.lock();

         if (!view || !hasUnsaved(state)) {
            return;
         }
         try {
            // Nothing while an earlier session's copy waits for its answer: that is written over by no one.
            (void)state->dRecovery.write(view->editor()->document());
         } catch (const Throwable&) {
            // A copy that cannot be written costs the safety net, never the work in the editor.
         }
      }), recoveryPause());
}

void DocumentFiles::settle(SafePointer<State> state) {
   state->dRecovered = false;
   if (!state->dPending.isNull()) {
      (void)state->dPending.cancel();
      state->dPending = ScheduledTask(null);
   }
   try {
      // This session's copy only: one an earlier session left, still unanswered for, stays.
      (void)state->dRecovery.release();
   } catch (const Throwable&) {
      // A copy that cannot be removed is offered again next time, which the reader can decline.
   }
}

void DocumentFiles::offerRecovery(SafePointer<State> state) {
   SafePointer<SrishtiWindow> shell = state->dShell.lock();

   if (!shell) {
      return;
   }
   MessageDialog question(MessageType::QUESTION, "Restore unsaved work?"_s,
                          "The Rich Text Editor last closed with unsaved changes. Restore that document? Not "
                          "restoring discards it."_s, Array<String>(),
                          Array<MessageDialogButton>::of(MessageDialogButton::YES, MessageDialogButton::NO));

   whenDone(question.show(shell->window()), Function<void(DialogResult)>([state](DialogResult answer) mutable {
         SafePointer<EditorView> view = state->dView.lock();

         if (!view) {
            return;
         }
         if (!answer.actionId().equals("yes"_s)) {
            // The reader let it go; this session's own work, if any came meanwhile, is kept from now on.
            try {
               state->dRecovery.discard();
            } catch (const Throwable&) {
               // Offered again next time.
            }
            keepRecovery(state);
            return;
         }
         try {
            const RichTextDocument recovered = state->dRecovery.restore();

            // Unsaved before it is in place: setDocument() tells of the change,
            // and a document with nothing unsaved would have its copy removed
            // there -- before anything else holds the work it is.
            state->dRecovered = true;
            state->dFile      = File(null);
            view->editor()->setDocument(recovered);
            view->editor()->undoStack()->setClean();
            view->showTab(EditorView::HOME_TAB);
            view->focusDocument();
            retitle(state);
         } catch (const Throwable&) {
            // Unreadable here is not worthless: it is moved out of the way, never removed.
            String kept = "where it was"_s;

            try {
               kept = state->dRecovery.setAside().getPath();
            } catch (const Throwable&) {
               // Left where it is, and offered again next time.
            }
            tell(state, "Could not restore"_s,
                 String::format("The recovery copy could not be read. It is kept at {}."_s, kept));
            keepRecovery(state);
         }
      }));
}

void DocumentFiles::tell(const SafePointer<State>& state, const String& title, const String& message) {
   SafePointer<SrishtiWindow> shell = state->dShell.lock();

   if (!shell) {
      return;
   }
   MessageDialog notice(MessageType::ERROR, title, message, Array<String>(),
                        Array<MessageDialogButton>::of(MessageDialogButton::OK));

   (void)notice.show(shell->window());
}
} // namespace com::example::richtexteditor
