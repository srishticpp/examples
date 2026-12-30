// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: reading code, and writing it.
//
// CodeView is the framework's text view for code: line numbers, a gutter, a
// find bar, a context menu, and colouring for the languages it knows. It is
// read-only until it is told otherwise, at which point it is an editor with
// undo and redo behind it. Choose a language above and the view is given that
// language's own sample, so the colouring can be seen rather than described.
// Folding is on in both: press the marker beside a block's first line to fold
// the block away, and the badge after it to open it again.
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::text {

/** @brief A CodeView in each language it colours, read-only or editable, with folding on. */
class CodeViewDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Code"_s);

      shell->setSubtitle("Every language CodeView colours, read-only and editable"_s);

      SafePointer<CodeView> reading = SafePointer<CodeView>::create();
      SafePointer<CodeView> writing = SafePointer<CodeView>::create();

      // A view: nothing here is typed into, so the caret stays away and the
      // text cannot be changed by accident. Folding is off unless asked
      // for, because a column of markers beside a two-line payload is
      // furniture; a sample that nests is worth it.
      reading->setLineNumbered(true);
      reading->setFindEnabled(true);
      reading->setFoldingEnabled(true);

      // An editor: the same control, told it may be written in. Undo and
      // redo, cut and paste, and a context menu carrying all of them come
      // with the flag -- and the folds follow the typing.
      writing->setEditable(true);
      writing->setLineNumbered(true);
      writing->setFindEnabled(true);
      writing->setFoldingEnabled(true);

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(14.0_sd))
                                .withGrow(1.0_sd));
      body->addChild(chooser(shell, reading, writing));
      body->addChild(folds(reading, writing));
      body->addChild(note("Read-only -- setEditable is off, so this is a view"_s));
      body->addChild(grown(reading));
      body->addChild(note("Editable -- type in it; the context menu carries undo, "
                          "redo, cut and paste"_s));
      body->addChild(grown(writing));
      shell->setContent(body);
      shell->setStatusText("Choose a language above; both views take its sample"_s);
      shell->setCentredBounds(940.0_sd, 760.0_sd);
      shell->open();
   }

private:

   /**
    * @brief The language chooser, which fills both views with that language.
    *
    * @details A demo that named the languages and left the views empty would
    * be describing the colouring rather than showing it, so choosing one puts
    * that language's own sample in front of the reader.
    */
   static SafePointer<Component> chooser(SafePointer<SrishtiWindow> shell,
                                         SafePointer<CodeView> reading,
                                         SafePointer<CodeView> writing) {
      DynamicArray<String> namesBuffer(count());

      for (sint i = 0_si; i < count(); ++i) {
         namesBuffer.add(named(i));
      }
      Array<String> names = namesBuffer.releaseAsArray();
      SafePointer<ComboBox<String> > choice = SafePointer<ComboBox<String> >::create(
         SafePointer<StringListModel>::create(names));

      (void)choice->addEventListener(EventType::VALUE_CHANGED,
                                     Function<void(SafePointer<Event>)>(
                                        [shell, reading, writing, choice](SafePointer<Event>) mutable {
            const sint chosen = choice->selectedIndex();

            if (chosen < 0_si) {
               return;
            }
            reading->setLanguage(language(chosen));
            reading->setText(sample(chosen));
            writing->setLanguage(language(chosen));
            writing->setText(sample(chosen));
            shell->setStatusText(named(chosen) +
                                 " -- both views are showing its sample"_s);
         }));

      SafePointer<Row> row = SafePointer<Row>::create(10.0_sd);

      row->addChild(SafePointer<Label>::create("Language"_s));
      row->addChild(choice);
      row->addChild(wrapping(reading, writing));
      // JSON is what a CodeView shows when nobody has chosen: start there, and
      // the views open with something in them.
      choice->selectIndex(1_si);
      reading->setLanguage(CodeLanguage::JSON);
      reading->setText(sample(1_si));
      writing->setLanguage(CodeLanguage::JSON);
      writing->setText(sample(1_si));
      return(row);
   }

   /** @brief Long lines wrapped, or run off the edge and scrolled to. */
   static SafePointer<Component> wrapping(SafePointer<CodeView> reading,
                                          SafePointer<CodeView> writing) {
      SafePointer<CheckBox> wrap = SafePointer<CheckBox>::create("Wrap long lines"_s);

      (void)wrap->addEventListener(EventType::VALUE_CHANGED,
                                   Function<void(SafePointer<Event>)>(
                                      [wrap, reading, writing](SafePointer<Event>) mutable {
            reading->setLineWrapped(wrap->isSelected());
            writing->setLineWrapped(wrap->isSelected());
         }));
      return(wrap);
   }

   /**
    * @brief Folding on or off, and every block folded or opened at once.
    *
    * @details The marker beside a block's first line folds that one block;
    * these reach all of them, the way the context menu's Fold All and
    * Unfold All do.
    */
   static SafePointer<Component> folds(SafePointer<CodeView> reading,
                                       SafePointer<CodeView> writing) {
      SafePointer<CheckBox> folding = SafePointer<CheckBox>::create("Folding"_s);

      folding->setSelected(true);
      (void)folding->addEventListener(EventType::VALUE_CHANGED,
                                      Function<void(SafePointer<Event>)>(
                                         [folding, reading, writing](SafePointer<Event>) mutable {
            reading->setFoldingEnabled(folding->isSelected());
            writing->setFoldingEnabled(folding->isSelected());
         }));

      SafePointer<Button> foldAll = SafePointer<Button>::create("Fold all"_s);

      (void)foldAll->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>(
                                         [reading, writing](SafePointer<Event>) mutable {
            reading->foldAll();
            writing->foldAll();
         }));

      SafePointer<Button> unfoldAll = SafePointer<Button>::create("Unfold all"_s);

      (void)unfoldAll->addEventListener(EventType::ACTION,
                                        Function<void(SafePointer<Event>)>(
                                           [reading, writing](SafePointer<Event>) mutable {
            reading->unfoldAll();
            writing->unfoldAll();
         }));

      SafePointer<Row> row = SafePointer<Row>::create(10.0_sd);

      row->addChild(folding);
      row->addChild(foldAll);
      row->addChild(unfoldAll);
      row->addChild(note("press the marker beside a block to fold it, "
                         "the badge after it to open it"_s));
      return(row);
   }

   static sint count() {
      return(6_si);
   }

   static CodeLanguage language(sint index) {
      switch (index) {
      case 0_si: return(CodeLanguage::PLAIN_TEXT);

      case 2_si: return(CodeLanguage::XML);

      case 3_si: return(CodeLanguage::SQL);

      case 4_si: return(CodeLanguage::JAVA);

      case 5_si: return(CodeLanguage::CPP);

      default:   return(CodeLanguage::JSON);
      }
   }

   static String named(sint index) {
      switch (index) {
      case 0_si: return("Plain text"_s);

      case 2_si: return("XML and HTML"_s);

      case 3_si: return("SQL"_s);

      case 4_si: return("Java"_s);

      case 5_si: return("C++"_s);

      default:   return("JSON"_s);
      }
   }

   /** @brief A few lines of each language, written to show what is coloured. */
   static String sample(sint index) {
      switch (index) {
      case 0_si:
         return("Plain text is drawn exactly as it arrives.\n"
                "No keyword, no string, no comment -- one colour for all of it,\n"
                "which is what a log or a licence file wants.\n"_s);

      case 2_si:
         return("<!-- A document, its tags, and its attributes -->\n"
                "<server name=\"github\" transport=\"streamable-http\">\n"
                "   <endpoint>https://api.example.com/mcp/</endpoint>\n"
                "   <capabilities tools=\"45\" resources=\"4\" prompts=\"2\"/>\n"
                "</server>\n"_s);

      case 3_si:
         return("-- Keywords are matched without regard to case\n"
                "SELECT l.license_id, l.organization, e.valid_until\n"
                "  FROM licenses AS l\n"
                "  JOIN entitlements AS e ON e.license_id = l.license_id\n"
                " WHERE l.status = 'ACTIVE'\n"
                "   AND e.valid_until > CURRENT_TIMESTAMP\n"
                " ORDER BY e.valid_until DESC;\n"_s);

      case 4_si:
         return("// A class, its keywords, its strings and its numbers\n"
                "package com.example.licence;\n\n"
                "public final class Term {\n"
                "   private static final int DAYS = 90;\n\n"
                "   public String describe() {\n"
                "      return \"A term of \" + DAYS + \" days\";\n"
                "   }\n"
                "}\n"_s);

      case 5_si:
         return("// C++, and close enough for C\n"
                "#include \"com/srishticpp/ui/Ui.hpp\"\n\n"
                "namespace {\n"
                "const sint DAYS = 90_si;   /* a term, in days */\n"
                "}\n\n"
                "String describe() {\n"
                "   return(String(\"A term of \") + String::valueOf(DAYS) +\n"
                "          String(\" days\"));\n"
                "}\n"_s);

      default:
         return("{\n"
                "   \"licenseId\": \"SRL-2026-000015\",\n"
                "   \"formatVersion\": 1,\n"
                "   \"entitlement\": {\n"
                "      \"maxMachines\": 5,\n"
                "      \"validUntil\": \"2027-08-22T23:59:00Z\",\n"
                "      \"redistributable\": false\n"
                "   },\n"
                "   \"modules\": [\"lang\", \"io\", \"json\"]\n"
                "}\n"_s);
      }
   }

   static SafePointer<Component> grown(SafePointer<Component> value) {
      value->setLayoutParameters(value->layoutParameters().withGrow(1.0_sd));
      return(value);
   }

   static SafePointer<Component> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }
};
} // namespace com::example::ui::text

SRISHTI_UI_MAIN(com::example::ui::text::CodeViewDemo)
