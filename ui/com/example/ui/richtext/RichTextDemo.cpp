// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a rich text editor -- styled runs in paragraphs, edited with
// the keys and the pointer, formatted from a toolbar, undone from the
// framework's Edit menu, and written out as Markdown beside it.
//
// The document is a value: every edit makes a new one, which is how the
// history keeps the one before. A run of typing is one step and a
// formatting of the selection is one step. With nothing selected, a toggle
// applies to what is typed next. Primary+B, I and U format from the
// keyboard; Primary+Z and Primary+Shift+Z walk the history.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::richtext::format;
using namespace com::srishticpp::ui::undo;

namespace com::example::ui::richtext {

/** @brief Edits a Markdown document in the rich text editor on a shared undo history. */
class RichTextDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Rich text"_s);

      shell->setSubtitle("type, select, format; the Markdown follows"_s);

      SafePointer<RichTextEditor> editor =
         SafePointer<RichTextEditor>::create(MarkdownFormat().read(START));
      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(editor));

      scroller->setLayoutParameters(scroller->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      // The Markdown the document would be saved as, read back on every change.
      // ALLOW: a preview shows what Markdown keeps; an export would ask first.
      const String          saved    = MarkdownFormat().write(editor->document(), LossPolicy::ALLOW);
      SafePointer<CodeView> markdown = SafePointer<CodeView>::create(saved);

      markdown->setLayoutParameters(markdown->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      (void)editor->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                        [editor, markdown](SafePointer<Event>) mutable {
            markdown->setText(MarkdownFormat().write(editor->document(), LossPolicy::ALLOW));
         }));

      // The character toolbar: each button formats the selection, or what is typed next.
      SafePointer<Row> characters = SafePointer<Row>::create(6.0_sd);
      auto             tool = [characters](const String& caption, Function<void()> action) mutable {
                                 SafePointer<Button> button = SafePointer<Button>::create(caption);

                                 (void)button->addEventListener(EventType::ACTION,
                                                                Function<void(SafePointer<Event>)>(
                                                                   [action](SafePointer<Event>) mutable {
               action.apply();
            }));
                                 characters->addChild(SafePointer<Component>(button));
                              };

      tool("Bold"_s, Function<void()>([editor]() mutable {
            editor->toggleBold();
         }));
      tool("Italic"_s, Function<void()>([editor]() mutable {
            editor->toggleItalic();
         }));
      tool("Underline"_s, Function<void()>([editor]() mutable {
            editor->toggleUnderline();
         }));
      tool("Strike"_s, Function<void()>([editor]() mutable {
            editor->toggleStrike();
         }));
      tool("Code"_s, Function<void()>([editor]() mutable {
            editor->toggleCode();
         }));
      tool("Link"_s, Function<void()>([editor]() mutable {
            editor->setLink(editor->styleAtCursor().link().isEmpty() ? "https://example.org"_s : String::EMPTY);
         }));

      // The paragraph toolbar: the kind of the paragraphs the selection touches.
      SafePointer<Row> paragraphs = SafePointer<Row>::create(6.0_sd);
      auto             kind = [paragraphs, editor](const String& caption, ParagraphStyle::Kind value) mutable {
                                 SafePointer<Button> button = SafePointer<Button>::create(caption);

                                 (void)button->addEventListener(EventType::ACTION,
                                                                Function<void(SafePointer<Event>)>(
                                                                   [editor, value](SafePointer<Event>) mutable {
               editor->setParagraphKind(value);
            }));
                                 paragraphs->addChild(SafePointer<Component>(button));
                              };

      kind("Body"_s, ParagraphStyle::Kind::BODY);
      kind("H1"_s, ParagraphStyle::Kind::HEADING_1);
      kind("H2"_s, ParagraphStyle::Kind::HEADING_2);
      kind("Bullets"_s, ParagraphStyle::Kind::BULLET);
      kind("Numbers"_s, ParagraphStyle::Kind::NUMBERED);
      kind("Quote"_s, ParagraphStyle::Kind::QUOTE);
      kind("Code block"_s, ParagraphStyle::Kind::CODE);

      // The framework's Edit menu: it acts on the focused control's history, the editor's here.
      SafePointer<MenuBar> bar  = SafePointer<MenuBar>::create();
      SafePointer<Menu>    edit = SafePointer<Menu>::create("Edit"_s);

      edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.undo"_s), UndoGroup::editUndoCommand(),
                                                  KeyGesture("Primary+Z"_s)));
      edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.redo"_s), UndoGroup::editRedoCommand(),
                                                  KeyGesture("Primary+Shift+Z"_s)));
      bar->addMenu(edit);
      shell->setMenuBar(bar);

      SafePointer<Row> panes = SafePointer<Row>::create(14.0_sd);
      panes->addChild(SafePointer<Component>(scroller));
      panes->addChild(SafePointer<Component>(markdown));
      panes->setLayoutParameters(panes->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Column> body = SafePointer<Column>::create(8.0_sd);
      body->addChild(SafePointer<Component>(characters));
      body->addChild(SafePointer<Component>(paragraphs));
      body->addChild(SafePointer<Component>(panes));
      body->setLayoutParameters(body->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                                .withMargin(Insets(14.0_sd)));

      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1040.0_sd, 640.0_sd);
      shell->open();
   }

private:
   static inline const String START = String(
      "# Release notes\n\n"
      "This build brings **shared undo**, *static SVG* and rich text.\n\n"
      "- Every editable control keeps one history\n"
      "- The Edit menu acts on whatever is focused\n\n"
      "> Select some words and press **B**.\n\n"
      "```\neditor->toggleBold();\n```\n");
};
} // namespace com::example::ui::richtext

SRISHTI_UI_MAIN(com::example::ui::richtext::RichTextDemo)
