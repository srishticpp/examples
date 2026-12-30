// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/EditorWindow.hpp"

#include "com/example/richtexteditor/DocumentFiles.hpp"
#include "com/example/richtexteditor/EditorView.hpp"
#include "com/example/richtexteditor/SampleDocument.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::undo;

namespace {
/**
 * A menu item that runs @p action on the editor, then hands the focus back to
 * the document; offered only while @p may says the editor can take it there,
 * when it is given -- no picture or table goes in a caption, say.
 */
SafePointer<MenuItem> formatItem(const WeakPointer<EditorView>& weak, const String& text, const String& id,
                                 Function<void(SafePointer<RichTextEditor>)> action,
                                 KeyGesture shortcut = KeyGesture(),
                                 Function<sbool(SafePointer<RichTextEditor>)> may =
                                 Function<sbool(SafePointer<RichTextEditor>)>(null)) {
   return(SafePointer<MenuItem>::create(text, Command(id, Function<void()>([weak, action]() mutable {
            if (SafePointer<EditorView> view = weak.lock()) {
               action.apply(view->editor());
               view->focusDocument();
            }
         }), Function<sbool()>([weak, may]() mutable {
            SafePointer<EditorView> view = weak.lock();

            return (view && (may.isNull() || may.apply(view->editor())));
         })), shortcut));
}

/**
 * Asks for a picture and puts its bytes in at the caret: the document then
 * carries the picture itself, so it shows, copies and undoes with no file
 * behind it. The dialog answers on its own schedule, so a thread waits for it,
 * reads the file, and hands the image back to the UI thread. Offered are the
 * formats the ui module decodes.
 */
void insertPicture(const WeakPointer<EditorView>& weak, const WeakPointer<SrishtiWindow>& shell) {
   SafePointer<SrishtiWindow> owner = shell.lock();

   if (!owner) {
      return;
   }
   const Array<String>     decoded = Array<String>::of("png"_s, "jpg"_s, "jpeg"_s, "webp"_s, "bmp"_s);
   const FileDialogRequest request(FileDialogMode::OPEN_FILE, "Insert an image"_s, File(null), String::EMPTY,
                                   Array<FileDialogFilter>::of(FileDialogFilter("Images"_s, decoded)));
   CompletableFuture<FileDialogResult> chosen = FileDialog::show(owner->window(), request);
   EventQueue          queue   = EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([chosen, queue, weak]() mutable {
            FileDialogResult result(null);

            try {
               result = chosen.get();
            } catch (const Throwable&) {
               return;   // a dialog that could not be shown chose nothing
            }
            if (!result.isAccepted() || result.files().length() == 0_si) {
               return;
            }
            const File file = result.files()[0_si];
            // Read here, off the UI thread: a large picture or a slow disk would
            // otherwise hold every event behind it. Only the edit goes back.
            RichTextImage image(null);

            try {
               image = RichTextImage::embedded(Files::readAllBytes(file)).withAlt(file.getName());
            } catch (const Throwable&) {
               return;   // unreadable: nothing is put in
            }
            queue.invokeLater(Function<void()>([weak, image]() {
               if (SafePointer<EditorView> view = weak.lock()) {
                  view->editor()->insertImage(image);
                  view->focusDocument();
               }
            }));
         });

   waiting->start();
   waiting->detach();
}
} // namespace

void EditorWindow::open() {
   SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Rich Text Editor"_s);
   SafePointer<EditorView>    view  = SafePointer<EditorView>::create(SampleDocument::create());

   view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                             .withMargin(Insets(14.0_sd)));
   const WeakPointer<EditorView> weak(view);

   // Edit: the framework's history commands act on whatever is focused.
   SafePointer<MenuBar> bar  = SafePointer<MenuBar>::create();
   SafePointer<Menu>    edit = SafePointer<Menu>::create("Edit"_s);

   edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.undo"_s), UndoGroup::editUndoCommand(),
                                               KeyGesture("Primary+Z"_s)));
   edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.redo"_s), UndoGroup::editRedoCommand(),
                                               KeyGesture("Primary+Shift+Z"_s)));
   edit->addSeparator();
   edit->addItem(formatItem(weak, "Select All"_s, "editor.selectAll"_s,
                            Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->selectAll();
      })));

   // Format: the keys a word processor has for what the ribbon does.
   SafePointer<Menu> format = SafePointer<Menu>::create("Format"_s);

   format->addItem(formatItem(weak, "Strikethrough"_s, "editor.strike"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->toggleStrike();
      }), KeyGesture("Primary+Shift+X"_s)));
   format->addItem(formatItem(weak, "Superscript"_s, "editor.superscript"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->toggleSuperscript();
      }), KeyGesture("Primary+Shift+P"_s)));
   format->addItem(formatItem(weak, "Subscript"_s, "editor.subscript"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->toggleSubscript();
      }), KeyGesture("Primary+Shift+B"_s)));
   format->addSeparator();
   format->addItem(formatItem(weak, "Grow Font"_s, "editor.grow"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->growFont();
      }), KeyGesture("Primary+Shift+G"_s)));
   format->addItem(formatItem(weak, "Shrink Font"_s, "editor.shrink"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->shrinkFont();
      }), KeyGesture("Primary+Shift+H"_s)));
   format->addSeparator();
   format->addItem(formatItem(weak, "Increase Indent"_s, "editor.indentIn"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->increaseIndent();
      }), KeyGesture("Primary+]"_s), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canIncreaseIndent());
      })));
   format->addItem(formatItem(weak, "Decrease Indent"_s, "editor.indentOut"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->decreaseIndent();
      }), KeyGesture("Primary+["_s), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canDecreaseIndent());
      })));
   format->addItem(formatItem(weak, "Check or Uncheck"_s, "editor.check"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->toggleChecked();
      }), KeyGesture("Primary+Enter"_s)));
   format->addItem(formatItem(weak, "Paragraph..."_s, "editor.paragraph"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->showParagraphDialog();
      }), KeyGesture(), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canChangeParagraphKind());
      })));

   // Insert: a picture from a file, embedded in the document, and a rule
   // between paragraphs. The shell is reached weakly: the window holds the
   // menu that holds this.
   SafePointer<Menu> insert = SafePointer<Menu>::create("Insert"_s);
   const WeakPointer<SrishtiWindow> weakShell(shell);

   insert->addItem(SafePointer<MenuItem>::create("Image..."_s, Command("editor.insertImage"_s,
                                                                       Function<void()>([weak, weakShell]() {
         insertPicture(weak, weakShell);
      }), Function<sbool()>([weak]() {
         SafePointer<EditorView> view = weak.lock();

         return(view && view->editor()->canInsertImage());
      }))));
   insert->addItem(formatItem(weak, "Horizontal Rule"_s, "editor.insertRule"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->insertHorizontalRule();
      }), KeyGesture(), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canInsertHorizontalRule());
      })));
   // The headings to the third level, listed where the caret is and kept up to date as they change.
   insert->addItem(formatItem(weak, "Table of Contents"_s, "editor.insertContents"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->insertTableOfContents(3_si);
      }), KeyGesture(), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canInsertTableOfContents());
      })));
   // Primary+Enter in the document does it too; not a menu shortcut, which would
   // take Primary+Enter from a checklist item, where it checks the item.
   insert->addItem(formatItem(weak, "Page Break"_s, "editor.insertPageBreak"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->insertPageBreak();
      }), KeyGesture(), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canInsertPageBreak());
      })));
   // A formula as LaTeX -- mathematics, a chemical equation, a quantity with
   // units -- typeset in the line, and a symbol typed as ordinary text.
   insert->addItem(formatItem(weak, "Equation..."_s, "editor.insertEquation"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->showFormulaDialog();
      }), KeyGesture("Primary+Shift+M"_s),
                              Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canInsertFormula());
      })));
   // A heading's words or a named equation's number, kept up to date as they change; Primary and a click
   // on one goes to what it names.
   insert->addItem(formatItem(weak, "Cross-reference..."_s, "editor.insertReference"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->showReferenceDialog();
      }), KeyGesture(), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canInsertReference());
      })));
   // A note's mark where the caret is, its words written in a dialog: footnotes at the foot of the page, endnotes
   // after the last paragraph. Double-click a mark to change its note.
   insert->addItem(formatItem(weak, "Footnote..."_s, "editor.insertFootnote"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->showNoteDialog(true);
      }), KeyGesture("Primary+Alt+F"_s),
                              Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canInsertNote());
      })));
   insert->addItem(formatItem(weak, "Endnote..."_s, "editor.insertEndnote"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->showNoteDialog(false);
      }), KeyGesture("Primary+Alt+D"_s),
                              Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         return(e->canInsertNote());
      })));
   insert->addItem(formatItem(weak, "Symbol..."_s, "editor.insertSymbol"_s,
                              Function<void(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
         e->showSymbolDialog();
      })));
   // A callout of each kind: a note, tip, warning or important point set apart, its words its own.
   insert->addSeparator();
   const Array<RichTextCalloutKind> kinds = Array<RichTextCalloutKind>::of(
      RichTextCalloutKind::NOTE, RichTextCalloutKind::TIP, RichTextCalloutKind::WARNING,
      RichTextCalloutKind::IMPORTANT);
   const Array<String> kindNames = Array<String>::of("Note Callout"_s, "Tip Callout"_s, "Warning Callout"_s,
                                                     "Important Callout"_s);

   for (sint i = 0_si; i < kinds.length(); ++i) {
      const RichTextCalloutKind kind = kinds[i];

      insert->addItem(formatItem(weak, kindNames[i], "editor.insertCallout."_s + String::valueOf(i),
                                 Function<void(SafePointer<RichTextEditor>)>([kind](SafePointer<RichTextEditor> e) {
            e->insertCallout(kind);
         }), KeyGesture(), Function<sbool(SafePointer<RichTextEditor>)>([](SafePointer<RichTextEditor> e) {
            return(e->canInsertCallout());
         })));
   }

   // View: the five tabs, by name or by Primary and their place.
   SafePointer<Menu>   viewMenu = SafePointer<Menu>::create("View"_s);
   const Array<String> tabIds   = Array<String>::of(EditorView::HOME_TAB, EditorView::VIEW_TAB,
                                                    EditorView::SDOC_TAB, EditorView::MARKDOWN_TAB,
                                                    EditorView::HTML_TAB);
   const Array<String> tabNames = Array<String>::of("Home"_s, "View"_s, "SrishtiDoc Source"_s, "Markdown Source"_s,
                                                    "HTML Source"_s);

   for (sint i = 0_si; i < tabIds.length(); ++i) {
      const String id = tabIds[i];

      viewMenu->addItem(SafePointer<MenuItem>::create(tabNames[i], Command("view.tab."_s + id, Function<void()>(
                                                                              [weak, id]() {
            if (SafePointer<EditorView> held = weak.lock()) {
               held->showTab(id);
            }
         })), KeyGesture(String::format("Primary+{}"_s, i + 1_si))));
   }

   // The document outline beside the document, as the View tab's check box shows it.
   viewMenu->addSeparator();
   viewMenu->addItem(SafePointer<MenuItem>::create("Outline"_s, Command("view.outline"_s, Function<void()>([weak]() {
         if (SafePointer<EditorView> held = weak.lock()) {
            held->setOutlineShown(!held->isOutlineShown());
         }
      })), KeyGesture("Primary+Shift+O"_s)));
   viewMenu->addItem(SafePointer<MenuItem>::create("Page Layout"_s, Command("view.pageLayout"_s, Function<void()>(
                                                                               [weak]() {
         if (SafePointer<EditorView> held = weak.lock()) {
            held->setPageLayout(!held->isPageLayout());
         }
      })), KeyGesture("Primary+Shift+L"_s)));

   // File: New, Open, Save and Save As, and the guard on closing with unsaved changes.
   bar->addMenu(DocumentFiles::install(shell, view));
   bar->addMenu(edit);
   bar->addMenu(format);
   bar->addMenu(insert);
   bar->addMenu(viewMenu);
   shell->setMenuBar(bar);

   shell->addStatusItem(SafePointer<Component>(view->positionStatus()));
   shell->addTrailingStatusItem(SafePointer<Component>(view->wordStatus()));
   shell->setContentScrollPolicy(ScrollBarPolicy::NEVER, ScrollBarPolicy::NEVER);
   shell->setContent(SafePointer<Component>(view));
   shell->setCentredBounds(1295.0_sd, 820.0_sd);   // wide enough for the ribbon on one row
   shell->open();
   view->setOwner(shell->window());
   view->focusDocument();
}
} // namespace com::example::richtexteditor
