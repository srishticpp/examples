// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a rich text field in a form.
//
// SrishtiRichTextEditor is to formatted text what TextArea is to plain text:
// a field a form places, labels and reads back. It sits here between a
// title field and a plain notes area. Tab moves through the three as through
// any form; Alt+F10 in the description moves into its toolbar, the arrows
// walk the toolbar, and Escape goes back. Narrow the window and the toolbar
// keeps what fits, the rest behind its More button. The controls along the
// bottom change the preset, the rows, whether it may be edited and whether
// the toolbar shows, and Read back shows what an application gets out of it.
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/unicode/boundary/grapheme/GraphemeText.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::richtext::format;
using namespace com::srishticpp::ui::undo;
using com::srishticpp::unicode::boundary::grapheme::GraphemeText;

namespace com::example::ui::richtext {

/** @brief Shows the single-field rich text control with each toolbar preset. */
class RichTextFieldDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Rich text field"_s);

      shell->setSubtitle("a formatted description in a form, beside a title field and a plain notes area"_s);

      // The form: a plain field, the rich text field, and a plain area, one Tab stop each.
      SafePointer<TextField>             title       = SafePointer<TextField>::create();
      SafePointer<SrishtiRichTextEditor> description = SafePointer<SrishtiRichTextEditor>::create();
      SafePointer<TextArea> notes = SafePointer<TextArea>::create();

      title->setPlaceholder("Product name"_s);
      description->setPlaceholder("Enter a description..."_s);
      description->editor()->setAccessibleName("Description"_s);
      notes->setPlaceholder("Internal notes, plain text"_s);

      SafePointer<FormLayout> form = SafePointer<FormLayout>::create();

      // The names of the two tall fields level with their first rows, as desktop forms set them.
      form->setNameTopAligned(true);

      form->addRow("Title"_s, SafePointer<Component>(title), String::EMPTY, true);
      form->addRow("Description"_s, SafePointer<Component>(description),
                   "Bold, lists and links are kept; Alt+F10 reaches the toolbar"_s);
      form->addRow("Notes"_s, SafePointer<Component>(notes));

      // Every change of the description, as a form hears it: the plain text before and after.
      SafePointer<Label> heard = SafePointer<Label>::create("No changes yet"_s);

      heard->setSecondary(true);
      (void)description->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                             [heard](SafePointer<Event> event) mutable {
            ValueEvent *change = Class::tryCast<ValueEvent>(event.getPointer());

            if (change != null) {
               // Characters as a reader counts them -- graphemes -- not the bytes of the text.
               heard->setText(String::format("Changed: {} characters of plain text"_s,
                                             GraphemeText::count(change->newValue())));
            }
         }));

      // What an application reads back: the plain words, and Markdown through its own adapter.
      SafePointer<CodeView> readBack = SafePointer<CodeView>::create(String::EMPTY);

      readBack->setLayoutParameters(readBack->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      SafePointer<Button> read = SafePointer<Button>::create("Read back"_s);

      (void)read->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [description, readBack](SafePointer<Event>) mutable {
            readBack->setText(String::format("text():\n{}\n\nMarkdown:\n{}"_s, description->text(),
                                             MarkdownFormat().write(description->document(), LossPolicy::ALLOW)));
         }));

      // The field's settings.
      SafePointer<ComboBox<String> > preset = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                            Array<String>::of("Full"_s, "Standard"_s, "Compact"_s, "Minimal"_s,
                                                              "None"_s))));

      preset->selectIndex(1_si);
      preset->setAccessibleName("Toolbar preset"_s);
      // Each setting is read from the control the event came from: a listener that
      // held its own control would keep it alive for ever.
      (void)preset->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                        [description](SafePointer<Event> event) mutable {
            ComboBox<String> *chosen = Class::tryCast<ComboBox<String> >(event->currentTarget().getPointer());

            if (chosen != null && chosen->selectedIndex() >= 0_si) {
               description->setToolbarPreset(presets()[chosen->selectedIndex()]);
            }
         }));
      SafePointer<Label>  rowsShown = SafePointer<Label>::create("6 rows"_s);
      SafePointer<Button> fewer     = SafePointer<Button>::create("Fewer rows"_s);
      SafePointer<Button> more      = SafePointer<Button>::create("More rows"_s);
      auto step = [description, rowsShown](sint by) mutable {
                     description->setRows(Math::max(1_si, description->rows() + by));
                     rowsShown->setText(String::format("{} rows"_s, description->rows()));
                  };

      (void)fewer->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                       [step](SafePointer<Event>) mutable {
            step(-1_si);
         }));
      (void)more->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [step](SafePointer<Event>) mutable {
            step(1_si);
         }));
      SafePointer<Switch> editable = SafePointer<Switch>::create("Editable"_s);
      SafePointer<Switch> toolbar  = SafePointer<Switch>::create("Toolbar"_s);

      editable->setSelected(true);
      toolbar->setSelected(true);
      (void)editable->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                          [description](SafePointer<Event> event) mutable {
            Switch *on = Class::tryCast<Switch>(event->currentTarget().getPointer());

            if (on != null) {
               description->setEditable(on->isSelected());
            }
         }));
      (void)toolbar->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                         [description](SafePointer<Event> event) mutable {
            Switch *on = Class::tryCast<Switch>(event->currentTarget().getPointer());

            if (on != null) {
               description->setToolbarVisible(on->isSelected());
            }
         }));
      SafePointer<Row> settings = SafePointer<Row>::create(10.0_sd);

      settings->addChild(SafePointer<Component>(preset));
      settings->addChild(SafePointer<Component>(fewer));
      settings->addChild(SafePointer<Component>(rowsShown));
      settings->addChild(SafePointer<Component>(more));
      settings->addChild(SafePointer<Component>(editable));
      settings->addChild(SafePointer<Component>(toolbar));
      settings->addChild(SafePointer<Component>(read));

      // The framework's Edit menu reaches the focused field's history, the description's included.
      SafePointer<MenuBar> bar  = SafePointer<MenuBar>::create();
      SafePointer<Menu>    edit = SafePointer<Menu>::create("Edit"_s);

      edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.undo"_s), UndoGroup::editUndoCommand(),
                                                  KeyGesture("Primary+Z"_s)));
      edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.redo"_s), UndoGroup::editRedoCommand(),
                                                  KeyGesture("Primary+Shift+Z"_s)));
      bar->addMenu(edit);
      shell->setMenuBar(bar);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->addChild(SafePointer<Component>(form));
      body->addChild(SafePointer<Component>(heard));
      body->addChild(SafePointer<Component>(settings));
      body->addChild(SafePointer<Component>(readBack));
      body->setLayoutParameters(body->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                                .withMargin(Insets(16.0_sd)));

      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(920.0_sd, 760.0_sd);
      shell->open();
   }

private:
   /** The presets the chooser offers, in its order. */
   static Array<RichTextToolbarPreset> presets() {
      return(Array<RichTextToolbarPreset>::of(RichTextToolbarPreset::FULL, RichTextToolbarPreset::STANDARD,
                                              RichTextToolbarPreset::COMPACT, RichTextToolbarPreset::MINIMAL,
                                              RichTextToolbarPreset::NONE));
   }
};
} // namespace com::example::ui::richtext

SRISHTI_UI_MAIN(com::example::ui::richtext::RichTextFieldDemo)
