// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/pdfplayground/PlaygroundWindow.hpp"

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/example/pdfplayground/PlaygroundView.hpp"
#include "com/example/pdfplayground/SampleDocument.hpp"
#include "com/example/pdfplayground/Session.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/PdfDocumentInfo.hpp"
#include "com/srishticpp/pdf/PdfLoadOptions.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/PdfPassword.hpp"
#include "com/srishticpp/pdf/PdfPasswordException.hpp"
#include "com/srishticpp/pdf/parser/PdfParseOptions.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::io;
using namespace com::srishticpp::pdf;
using namespace com::srishticpp::pdf::parser;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace {
/// The subtitle while the document is as it was opened or last saved.
const String SUBTITLE = "What the pdf module reads of a document, page by page"_s;
/// The subtitle while the document has edits not yet saved.
const String EDITED_SUBTITLE = "Edited: not yet saved"_s;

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

/// A menu item running @p action, with @p keys as its shortcut.
SafePointer<MenuItem> item(const String& text, const String& id, Function<void()> action, const String& keys) {
   return(SafePointer<MenuItem>::create(text, Command(id, action), KeyGesture(keys)));
}

/// A menu item that acts on the view, offered only while a document is open and @p when holds.
SafePointer<MenuItem> viewItem(const WeakPointer<PlaygroundView>& weak, const String& text, const String& id,
                               Function<void(SafePointer<PlaygroundView>)> action, const String& keys,
                               Function<sbool(SafePointer<PlaygroundView>)> when =
                               Function<sbool(SafePointer<PlaygroundView>)>(null)) {
   return(SafePointer<MenuItem>::create(text, Command(id, Function<void()>([weak, action]() mutable {
            if (SafePointer<PlaygroundView> view = weak.lock()) {
               action.apply(view);
            }
         }), Function<sbool()>([weak, when]() mutable {
            SafePointer<PlaygroundView> view = weak.lock();

            return (view && !view->document().isNull() && (when.isNull() || when.apply(view)));
         })), KeyGesture(keys)));
}

void say(const WeakPointer<SrishtiWindow>& weakShell, const String& text) {
   if (SafePointer<SrishtiWindow> shell = weakShell.lock()) {
      shell->setStatusText(text);
   }
}

/// Says what was done, and shows in the subtitle that the document now differs from the file.
void edited(const WeakPointer<SrishtiWindow>& weakShell, const String& text) {
   if (SafePointer<SrishtiWindow> shell = weakShell.lock()) {
      shell->setStatusText(text);
      shell->setSubtitle(EDITED_SUBTITLE);
   }
}

/// Puts the subtitle back, once the document and its file agree.
void settled(const WeakPointer<SrishtiWindow>& weakShell) {
   if (SafePointer<SrishtiWindow> shell = weakShell.lock()) {
      shell->setSubtitle(SUBTITLE);
   }
}

void openFile(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
              SafePointer<Session> session, const File& file, const String& password);

/// Asks for the password an encrypted file wants, and opens the file again with it.
void askPassword(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
                 SafePointer<Session> session, const File& file, sbool again) {
   SafePointer<SrishtiWindow> shell = weakShell.lock();

   if (!shell) {
      return;
   }
   InputDialog dialog("Open PDF"_s, again ? "That password did not open "_s + file.getName() + ". Password:"_s
                                           : file.getName() + " is encrypted. Password:"_s, String::EMPTY);

   dialog.setMasked(true);
   whenDone(dialog.show(shell->window()), Function<void(InputDialogResult)>(
               [weak, weakShell, session, file](InputDialogResult result) {
            if (result.isAccepted()) {
               openFile(weak, weakShell, session, file, result.text());
            } else {
               say(weakShell, file.getName() + " was not opened: it needs a password"_s);
            }
         }));
}

/**
 * Reads and parses @p file on a thread of its own -- a large file or a slow
 * disk would otherwise hold every event behind it -- and hands the document
 * to the view on the UI thread. Repair is allowed, so a damaged
 * cross-reference table is rebuilt rather than refused. An encrypted file is
 * tried with @p password, and asks for one when that is empty or wrong.
 */
/// Parses @p bytes for what the tabs and navigator describe, and hands it to the view; or says why it could not.
void readForTabs(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
                 SafePointer<Session> session, const File& file, const String& password, Array<subyte> bytes,
                 sint generation) {
   EventQueue          owner   = EventQueue::current();
   SafePointer<Thread> reading = Thread::of([weak, weakShell, session, file, password, bytes, owner, generation]() mutable {
            PdfDocument document(null);
            String message;
            sbool encrypted = false;

            try {
               PdfLoadOptions options = PdfLoadOptions().withParseOptions(PdfParseOptions().withRepairAllowed(true));

               if (!password.isEmpty()) {
                  options = options.withPassword(PdfPassword::of(password));
               }
               document = PdfDocument::load(bytes, options);
               message  = String::format("Opened {}: {} pages, {:,d} bytes"_s, file.getName(),
                                         document.pages().size(), bytes.length());
            } catch (const PdfPasswordException&) {
               encrypted = true;
            } catch (const Throwable& refused) {
               message = String::format("Could not open {}: {}"_s, file.getName(), refused.getMessage());
            }
            owner.invokeLater(Function<void()>([weak, weakShell, session, file, password, document, message, bytes,
                                                encrypted, generation]() mutable {
               if (session->openGeneration() != generation) {
                  return;   // a later open has superseded this one, password prompt and all
               }
               if (encrypted) {
                  askPassword(weak, weakShell, session, file, !password.isEmpty());
                  return;
               }
               if (SafePointer<PlaygroundView> view = weak.lock()) {
                  if (!document.isNull()) {
                     view->setDocument(document, file.getAbsolutePath(), bytes.length());
                     session->setFile(file);
                     settled(weakShell);
                  }
               }
               say(weakShell, message);
            }));
         });

   reading->start();
   reading->detach();
}

void openFile(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
              SafePointer<Session> session, const File& file, const String& password) {
   say(weakShell, "Reading "_s + file.getName() + "..."_s);
   const sint          generation = session->beginOpen();
   EventQueue          owner      = EventQueue::current();
   SafePointer<Thread> reading    = Thread::of([weak, weakShell, session, file, password, owner, generation]() mutable {
            Array<subyte> bytes;
            String refusal;

            try {
               bytes = Files::readAllBytes(file);
            } catch (const Throwable& refused) {
               refusal = String::format("Could not open {}: {}"_s, file.getName(), refused.getMessage());
            }
            owner.invokeLater(Function<void()>([weak, weakShell, session, file, password, bytes, refusal,
                                                generation]() mutable {
               if (session->openGeneration() != generation) {
                  return;
               }
               SafePointer<PlaygroundView> view = weak.lock();

               if (!refusal.isEmpty() || !view) {
                  say(weakShell, refusal);
                  return;
               }
               // The pages first, since a reader is waiting to see them. The tabs read the file next rather than
               // beside the viewer: two parses at once took each of them twice as long on a large file.
               view->loadPages(bytes, password, Function<void()>([weak, weakShell, session, file, password, bytes,
                                                                  generation]() {
                  readForTabs(weak, weakShell, session, file, password, bytes, generation);
               }));
            }));
         });

   reading->start();
   reading->detach();
}

/// Makes the sample document again and shows it. On the UI thread, where the printer paints its pages.
void openSample(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
                SafePointer<Session> session) {
   SafePointer<PlaygroundView> view = weak.lock();

   if (!view) {
      return;
   }
   (void)session->beginOpen();   // a file still being read must not land on top of the sample
   try {
      const Array<subyte> bytes = SampleDocument::bytes();

      const String origin = "The sample document, made by the playground"_s;
      view->setDocument(PdfDocument::load(bytes), origin, bytes.length(), bytes);
      session->setFile(File(null));   // Save asks where, as the sample came from no file
      settled(weakShell);
      say(weakShell, String::format("The sample document: {} pages, {:,d} bytes, made by PdfPrinter and the pdf "
                                    "module"_s, view->pageCount(), bytes.length()));
   } catch (const Throwable& refused) {
      say(weakShell, "The sample document could not be made: "_s + refused.getMessage());
   }
}

/// Asks for a file and opens it.
void openDialog(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
                SafePointer<Session> session) {
   SafePointer<SrishtiWindow> shell = weakShell.lock();

   if (!shell) {
      return;
   }
   const FileDialogRequest request(FileDialogMode::OPEN_FILE, "Open PDF"_s, File(null), String::EMPTY,
                                   Array<FileDialogFilter>::of(FileDialogFilter("PDF documents"_s,
                                                                                Array<String>::of("pdf"_s))));

   whenDone(FileDialog::show(shell->window(), request), Function<void(FileDialogResult)>(
               [weak, weakShell, session](FileDialogResult result) {
            if (result.isAccepted() && result.files().length() > 0_si) {
               openFile(weak, weakShell, session, result.files()[0_si], String::EMPTY);
            }
         }));
}

/// Writes the document to @p file through PdfDocument::save(), and says where it went.
void saveTo(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
            SafePointer<Session> session, const File& file) {
   SafePointer<PlaygroundView> view = weak.lock();

   if (!view || view->document().isNull()) {
      return;
   }
   try {
      const slong written = view->saveTo(file);

      session->setFile(file);
      settled(weakShell);
      say(weakShell, String::format("Saved {}: {:,d} bytes"_s, file.getAbsolutePath(), written));
   } catch (const Throwable& refused) {
      say(weakShell, String::format("Could not save {}: {}"_s, file.getName(), refused.getMessage()));
   }
}

/// Asks where to save, and saves there.
void saveDialog(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
                SafePointer<Session> session) {
   SafePointer<SrishtiWindow>  shell = weakShell.lock();
   SafePointer<PlaygroundView> view  = weak.lock();

   if (!shell || !view || view->document().isNull()) {
      return;
   }
   const String            suggested = session->file().isNull() ? "playground.pdf"_s : session->file().getName();
   const FileDialogRequest request(FileDialogMode::SAVE_FILE, "Save PDF As"_s, File(null), suggested,
                                   Array<FileDialogFilter>::of(FileDialogFilter("PDF documents"_s,
                                                                                Array<String>::of("pdf"_s))));

   whenDone(FileDialog::show(shell->window(), request), Function<void(FileDialogResult)>(
               [weak, weakShell, session](FileDialogResult result) {
            if (!result.isAccepted() || result.files().length() == 0_si) {
               return;
            }
            File chosen = result.files()[0_si];

            if (!chosen.getName().toLowerCase().endsWith(".pdf"_s)) {
               chosen = File(chosen.getPath() + ".pdf"_s);
            }
            saveTo(weak, weakShell, session, chosen);
         }));
}

/// Saves to the file the document came from, or asks where when it came from none.
void save(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell,
          SafePointer<Session> session) {
   if (session->file().isNull()) {
      saveDialog(weak, weakShell, session);
   } else {
      saveTo(weak, weakShell, session, session->file());
   }
}

/// A field of the information dialog, opening on what the document says.
SafePointer<TextField> field(const Optional<String>& value) {
   SafePointer<TextField> made = SafePointer<TextField>::create(value.orElse(String::EMPTY));

   made->setLayoutParameters(made->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   return(made);
}

/// Shows the information dialog: title, author, subject and keywords, written back when Save is chosen.
void informationDialog(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell) {
   SafePointer<SrishtiWindow>  shell = weakShell.lock();
   SafePointer<PlaygroundView> view  = weak.lock();

   if (!shell || !view || view->document().isNull()) {
      return;
   }
   Optional<PdfDocumentInfo> info = Optional<PdfDocumentInfo>::empty();

   try {
      info = view->currentDocument().findInfo();
   } catch (const Throwable&) {
      // An unreadable dictionary: the fields open empty, and Save writes a fresh one.
   }
   const Optional<String>       none     = Optional<String>::empty();
   const SafePointer<TextField> title    = field(info.isPresent() ? info.get().title() : none);
   const SafePointer<TextField> author   = field(info.isPresent() ? info.get().author() : none);
   const SafePointer<TextField> subject  = field(info.isPresent() ? info.get().subject() : none);
   const SafePointer<TextField> keywords = field(info.isPresent() ? info.get().keywords() : none);
   SafePointer<FormLayout>      form     = SafePointer<FormLayout>::create();

   form->addRow("Title"_s, SafePointer<Component>(title));
   form->addRow("Author"_s, SafePointer<Component>(author));
   form->addRow("Subject"_s, SafePointer<Component>(subject));
   form->addRow("Keywords"_s, SafePointer<Component>(keywords), "Written as one string"_s);
   Dialog dialog("Document Information"_s, SafePointer<Component>(form),
                 Array<DialogAction>::of(DialogAction("save"_s, "Save"_s, true, false),
                                         DialogAction("cancel"_s, "Cancel"_s, false, true)));

   dialog.setPreferredSize(Size(520.0_sd, 0.0_sd));
   whenDone(dialog.show(shell->window()), Function<void(DialogResult)>(
               [weak, weakShell, title, author, subject, keywords](DialogResult result) {
            SafePointer<PlaygroundView> held = weak.lock();

            if (!held || !result.isAccepted() || !result.actionId().equals("save"_s)) {
               return;
            }
            try {
               held->setInformation(title->text(), author->text(), subject->text(), keywords->text());
               edited(weakShell, "Information dictionary written: /Title, /Author, /Subject, /Keywords, /ModDate"_s);
            } catch (const Throwable& refused) {
               say(weakShell, "The information could not be written: "_s + refused.getMessage());
            }
         }));
}

/// Asks before removing the page shown, then removes it.
void removePageDialog(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell) {
   SafePointer<SrishtiWindow>  shell = weakShell.lock();
   SafePointer<PlaygroundView> view  = weak.lock();

   if (!shell || !view || view->document().isNull()) {
      return;
   }
   if (view->pageCount() == 1_si) {
      say(weakShell, "The only page stays: a PDF must have a page"_s);
      return;
   }
   const sint          number   = view->pageIndex() + 1_si;
   SafePointer<Column> words    = SafePointer<Column>::create(6.0_sd);
   SafePointer<Label>  question = SafePointer<Label>::create(String::format("Remove page {} of {}?"_s, number,
                                                                            view->pageCount()));
   SafePointer<Label> aside = SafePointer<Label>::create("The page leaves the document, but a save appends to the "
                                                         "file: its content can still be recovered from the bytes."_s);

   aside->setSecondary(true);
   words->addChild(SafePointer<Component>(question));
   words->addChild(SafePointer<Component>(aside));
   Dialog dialog("Remove Page"_s, SafePointer<Component>(words),
                 Array<DialogAction>::of(DialogAction("remove"_s, "Remove"_s, true, false),
                                         DialogAction("cancel"_s, "Cancel"_s, false, true)));

   whenDone(dialog.show(shell->window()), Function<void(DialogResult)>([weak, weakShell, number](DialogResult result) {
            SafePointer<PlaygroundView> held = weak.lock();

            if (!held || !result.isAccepted() || !result.actionId().equals("remove"_s)) {
               return;
            }
            try {
               held->removePage();
               edited(weakShell, String::format("Page {} removed through PdfPages::removeAt(); {} pages remain"_s,
                                                number, held->pageCount()));
            } catch (const Throwable& refused) {
               say(weakShell, "The page could not be removed: "_s + refused.getMessage());
            }
         }));
}

/// Asks for a note's text, and adds the note where the reader last clicked.
void addNoteDialog(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell) {
   SafePointer<SrishtiWindow> shell = weakShell.lock();

   if (!shell) {
      return;
   }
   InputDialog dialog("Add Note"_s, "Note, placed where you last clicked on the page:"_s, String::EMPTY);

   whenDone(dialog.show(shell->window()), Function<void(InputDialogResult)>(
               [weak, weakShell](InputDialogResult result) {
            SafePointer<PlaygroundView> held = weak.lock();

            if (!held || !result.isAccepted()) {
               return;
            }
            try {
               held->addNote(result.text());
               edited(weakShell, "A /Text annotation was added to the page's /Annots"_s);
            } catch (const Throwable& refused) {
               say(weakShell, "The note could not be added: "_s + refused.getMessage());
            }
         }));
}

/// Rotates the page shown, saying so.
void rotate(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell, sint quarterTurns) {
   if (SafePointer<PlaygroundView> view = weak.lock()) {
      try {
         view->rotatePage(quarterTurns);
         edited(weakShell, String::format("Page {} turned {}: its /Rotate entry was set"_s, view->pageIndex() + 1_si,
                                          quarterTurns > 0_si ? "clockwise"_s : "anticlockwise"_s));
      } catch (const Throwable& refused) {
         say(weakShell, "The page could not be turned: "_s + refused.getMessage());
      }
   }
}

/// Removes the annotation selected on the Page tab, saying so.
void removeAnnotation(const WeakPointer<PlaygroundView>& weak, const WeakPointer<SrishtiWindow>& weakShell) {
   if (SafePointer<PlaygroundView> view = weak.lock()) {
      if (view->selectedAnnotation() < 0_si) {
         say(weakShell, "Click an annotation on the Page tab first"_s);
         return;
      }
      try {
         view->removeSelectedAnnotation();
         edited(weakShell, "The annotation was taken out of the page's /Annots"_s);
      } catch (const Throwable& refused) {
         say(weakShell, "The annotation could not be removed: "_s + refused.getMessage());
      }
   }
}
} // namespace

SafePointer<SrishtiWindow> PlaygroundWindow::open(Array<String> arguments) {
   SafePointer<SrishtiWindow>  shell   = SafePointer<SrishtiWindow>::create("PDF Playground"_s);
   SafePointer<PlaygroundView> view    = SafePointer<PlaygroundView>::create();
   SafePointer<Session>        session = SafePointer<Session>::create();

   shell->setSubtitle(SUBTITLE);
   view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                             .withMargin(Insets(14.0_sd)));
   const WeakPointer<PlaygroundView> weak(view);
   const WeakPointer<SrishtiWindow>  weakShell(shell);

   // File: a PDF of the reader's own, the sample again, and the document written back.
   SafePointer<MenuBar> bar  = SafePointer<MenuBar>::create();
   SafePointer<Menu>    file = SafePointer<Menu>::create("File"_s);

   file->addItem(item("Open PDF..."_s, "file.open"_s, Function<void()>([weak, weakShell, session]() {
         openDialog(weak, weakShell, session);
      }), "Primary+O"_s));
   file->addItem(item("Sample Document"_s, "file.sample"_s, Function<void()>([weak, weakShell, session]() {
         openSample(weak, weakShell, session);
      }), "Primary+N"_s));
   file->addSeparator();
   file->addItem(viewItem(weak, "Save"_s, "file.save"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell, session](
                                                                         SafePointer<PlaygroundView>) {
         save(weak, weakShell, session);
      }), "Primary+S"_s));
   file->addItem(viewItem(weak, "Save As..."_s, "file.saveAs"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell, session](
                                                                         SafePointer<PlaygroundView>) {
         saveDialog(weak, weakShell, session);
      }), "Primary+Shift+S"_s));

   // Edit: what the pdf module writes -- the information dictionary, a page's rotation and presence, annotations.
   SafePointer<Menu> edit = SafePointer<Menu>::create("Edit"_s);
   edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.undo"_s), undo::UndoGroup::editUndoCommand(),
                                               KeyGesture("Primary+Z"_s)));
   edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.redo"_s), undo::UndoGroup::editRedoCommand(),
                                               KeyGesture("Primary+Shift+Z"_s)));
   edit->addSeparator();

   edit->addItem(viewItem(weak, "Document Information..."_s, "edit.information"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell](SafePointer<PlaygroundView>) {
         informationDialog(weak, weakShell);
      }), "Primary+I"_s));
   edit->addSeparator();
   edit->addItem(viewItem(weak, "Rotate Page Clockwise"_s, "edit.rotateClockwise"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell](SafePointer<PlaygroundView>) {
         rotate(weak, weakShell, 1_si);
      }), "Primary+R"_s));
   edit->addItem(viewItem(weak, "Rotate Page Anticlockwise"_s, "edit.rotateAnticlockwise"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell](SafePointer<PlaygroundView>) {
         rotate(weak, weakShell, -1_si);
      }), "Primary+Shift+R"_s));
   edit->addItem(viewItem(weak, "Remove Page..."_s, "edit.removePage"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell](SafePointer<PlaygroundView>) {
         removePageDialog(weak, weakShell);
      }), "Primary+Shift+Delete"_s,
                          Function<sbool(SafePointer<PlaygroundView>)>([](SafePointer<PlaygroundView> v) {
         return(v->pageCount() > 1_si);
      })));
   edit->addSeparator();
   edit->addItem(viewItem(weak, "Add Note..."_s, "edit.addNote"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell](SafePointer<PlaygroundView>) {
         addNoteDialog(weak, weakShell);
      }), "Primary+T"_s));
   edit->addItem(viewItem(weak, "Remove Selected Annotation"_s, "edit.removeAnnotation"_s,
                          Function<void(SafePointer<PlaygroundView>)>([weak, weakShell](SafePointer<PlaygroundView>) {
         removeAnnotation(weak, weakShell);
      }), "Primary+Delete"_s,
                          Function<sbool(SafePointer<PlaygroundView>)>([](SafePointer<PlaygroundView> v) {
         return(v->selectedAnnotation() >= 0_si);
      })));

   // View: the six tabs by Primary and their place, the pages, and the zoom.
   SafePointer<Menu>   viewMenu = SafePointer<Menu>::create("View"_s);
   const Array<String> tabIds   = Array<String>::of(PlaygroundView::PAGE_TAB, PlaygroundView::TEXT_TAB,
                                                    PlaygroundView::CONTENT_TAB, PlaygroundView::OBJECTS_TAB,
                                                    PlaygroundView::ANNOTATIONS_TAB, PlaygroundView::DOCUMENT_TAB);
   const Array<String> tabNames = Array<String>::of("Page"_s, "Text"_s, "Content Stream"_s, "Objects"_s,
                                                    "Annotations"_s, "Document"_s);

   for (sint i = 0_si; i < tabIds.length(); ++i) {
      const String id = tabIds[i];

      viewMenu->addItem(item(tabNames[i], "view.tab."_s + id, Function<void()>([weak, id]() {
            if (SafePointer<PlaygroundView> held = weak.lock()) {
               held->showTab(id);
            }
         }), String::format("Primary+{}"_s, i + 1_si)));
   }
   viewMenu->addSeparator();
   viewMenu->addItem(viewItem(weak, "Next Page"_s, "view.nextPage"_s,
                              Function<void(SafePointer<PlaygroundView>)>([](SafePointer<PlaygroundView> v) {
         v->nextPage();
      }), "Primary+]"_s));
   viewMenu->addItem(viewItem(weak, "Previous Page"_s, "view.previousPage"_s,
                              Function<void(SafePointer<PlaygroundView>)>([](SafePointer<PlaygroundView> v) {
         v->previousPage();
      }), "Primary+["_s));
   viewMenu->addSeparator();
   viewMenu->addItem(viewItem(weak, "Zoom In"_s, "view.zoomIn"_s,
                              Function<void(SafePointer<PlaygroundView>)>([](SafePointer<PlaygroundView> v) {
         v->zoomIn();
      }), "Primary+="_s));
   viewMenu->addItem(viewItem(weak, "Zoom Out"_s, "view.zoomOut"_s,
                              Function<void(SafePointer<PlaygroundView>)>([](SafePointer<PlaygroundView> v) {
         v->zoomOut();
      }), "Primary+-"_s));
   viewMenu->addItem(viewItem(weak, "Fit Width"_s, "view.fitWidth"_s,
                              Function<void(SafePointer<PlaygroundView>)>([](SafePointer<PlaygroundView> v) {
         v->fitWidth();
      }), "Primary+0"_s));
   bar->addMenu(file);
   bar->addMenu(edit);
   bar->addMenu(viewMenu);
   shell->setMenuBar(bar);

   shell->addStatusItem(SafePointer<Component>(view->pageStatus()));
   shell->addTrailingStatusItem(SafePointer<Component>(view->notice()));
   shell->setContentScrollPolicy(ScrollBarPolicy::NEVER, ScrollBarPolicy::NEVER);
   shell->setContent(SafePointer<Component>(view));
   shell->setCentredBounds(1240.0_sd, 840.0_sd);
   shell->open();
   // The shortcuts the menus show work from the first keystroke, not from the first time a menu is opened.
   bar->installCommands(shell->window());
   // The dialogs open over the window, which exists only once it is open; it
   // is let go as it closes, since it holds the view that holds it.
   view->setOwner(shell->window());
   shell->setCloseRequestHandler(Function<sbool()>([weak]() {
         if (SafePointer<PlaygroundView> held = weak.lock()) {
            held->setOwner(Window(null));
         }
         return(true);
      }));
   // As in Java, the arguments are the user's alone: the first names a file; with none, the sample opens.
   if (arguments.length() > 0_si) {
      openFile(weak, weakShell, session, File(arguments[0_si]), String::EMPTY);
   } else {
      openSample(weak, weakShell, session);
   }
   return(shell);
}
} // namespace com::example::pdfplayground
