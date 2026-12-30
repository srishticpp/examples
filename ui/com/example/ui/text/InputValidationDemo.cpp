// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: text that is judged as it is typed, and finished for the reader.
//
// Every edit a text control takes passes one seam, where a validator judges
// the text the edit would leave and a mask fixes its shape. A keystroke that
// could never make a value is refused on the spot; one on the way to a value
// waits; Enter finishes what it can and commits, or marks the field. A
// completer offers the rest of what is being typed. The same rules reach a
// table's cell editor, column by column.
//
// Every validator the module ships is on the form, each on the field that
// shows what it is for: whole numbers and decimals in a range, a decimal in
// scientific notation, a regular expression whose prefix test is derived,
// one whose prefix pattern is supplied, one whose prefix test is a function,
// and a rule written as two functions with a fixup that finishes an
// intermediate text on Enter. The masks show the slot kinds, case
// conversion, optional slots, an escaped mask character and a named blank.
// The completers show the popup, the inline suffix, and both at once, over
// prefix and contains matching.
#include "com/example/ui/text/CityModel.hpp"
#include "com/example/ui/text/EvenNumber.hpp"
#include "com/example/ui/text/StateNames.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::text {

/** @brief A form whose fields judge, mask and complete text as it is typed, and a table whose cells do the same. */
class InputValidationDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Input validation"_s);

      shell->setSubtitle("judged as it is typed, finished on Enter"_s);

      SafePointer<FormLayout> form = SafePointer<FormLayout>::create();
      DynamicArray<SafePointer<TextInputControl> > fields;
      DynamicArray<String> names;

      // ---- Validators ---------------------------------------------------
      form->addHeading("Validators"_s);

      // A port: a whole number in a range. "80000" is refused at the last
      // digit, since nothing typed after it could bring it back; "-" is
      // refused at once, since the range has no negative in it.
      SafePointer<TextField> port = SafePointer<TextField>::create("8080"_s);
      port->setValidator(SafePointer<IntegerValidator>::create(1_sl, 65535_sl));
      form->addRow("Port"_s, port, "IntegerValidator: 1 to 65535"_s);
      fields.add(SafePointer<TextInputControl>(port));
      names.add("Port"_s);

      // A temperature: a decimal with two places, negative allowed. "1."
      // and "-" wait; a third decimal is refused; Enter writes "21.50".
      SafePointer<TextField> temperature = SafePointer<TextField>::create("21.5"_s);
      temperature->setValidator(SafePointer<DoubleValidator>::create(-90.0_sd, 60.0_sd, 2_si));
      form->addRow("Temperature"_s, temperature, "DoubleValidator: -90.00 to 60.00"_s);
      fields.add(SafePointer<TextInputControl>(temperature));
      names.add("Temperature"_s);

      // A reading in scientific notation: "6.02e23" is a value, and "602"
      // waits for the exponent that may yet bring it into range.
      SafePointer<TextField>       reading = SafePointer<TextField>::create("6.02e23"_s);
      SafePointer<DoubleValidator> wide    = SafePointer<DoubleValidator>::create(0.0_sd, 1.0e30_sd, -1_si);
      wide->setScientificAllowed(true);
      reading->setValidator(wide);
      form->addRow("Reading"_s, reading, "DoubleValidator, scientific: 0 to 1e30"_s);
      fields.add(SafePointer<TextInputControl>(reading));
      names.add("Reading"_s);

      // A percentage with one decimal: NumericField judges by a
      // DoubleValidator of its own and clamps when the reader leaves.
      SafePointer<NumericField> percent = SafePointer<NumericField>::create(12.5_sd);
      percent->setRange(0.0_sd, 100.0_sd);
      percent->setDecimals(1_si);
      form->addRow("Share"_s, percent, "NumericField: 0.0 to 100.0, clamped on leave"_s);
      fields.add(SafePointer<TextInputControl>(percent));
      names.add("Share"_s);

      // A regular expression: '#' and six hex digits. The prefix test is
      // derived from the pattern, so "#1a" waits and "#1g" is refused.
      SafePointer<TextField> colour = SafePointer<TextField>::create();
      colour->setValidator(SafePointer<RegexValidator>::create("#[0-9a-fA-F]{6}"_s));
      colour->setPlaceholder("#rrggbb"_s);
      form->addRow("Colour"_s, colour, "RegexValidator, prefix derived: #rrggbb"_s);
      fields.add(SafePointer<TextInputControl>(colour));
      names.add("Colour"_s);

      // A ticket: two capitals and four digits, with the prefix pattern
      // supplied -- the one the caller wants rather than the derived one.
      SafePointer<TextField> ticket = SafePointer<TextField>::create();
      ticket->setValidator(SafePointer<RegexValidator>::create("[A-Z]{2}-[0-9]{4}"_s, 0_si,
                                                               "([A-Z]{1,2}(-[0-9]{0,4})?)?"_s));
      ticket->setPlaceholder("AB-1234"_s);
      form->addRow("Ticket"_s, ticket, "RegexValidator, prefix supplied: AB-1234"_s);
      fields.add(SafePointer<TextInputControl>(ticket));
      names.add("Ticket"_s);

      // A whole word from a list, matched with word boundaries the prefix
      // derivation does not read: a prefix test written as a function says
      // what waits, and without one typing would never be refused at all.
      const Array<String>         animals = Array<String>::of("cat"_s, "cow"_s, "dog"_s, "duck"_s);
      SafePointer<TextField>      animal  = SafePointer<TextField>::create();
      SafePointer<RegexValidator> word    =
         SafePointer<RegexValidator>::create("\\b(cat|cow|dog|duck)\\b"_s);
      word->setPrefixTest(Function<sbool(String)>([animals](String text) {
            for (sint i = 0_si; i < animals.length(); ++i) {
               if (animals[i].startsWith(text)) {
                  return(true);
               }
            }
            return(false);
         }));
      animal->setValidator(word);
      animal->setPlaceholder("cat, cow, dog or duck"_s);
      form->addRow("Animal"_s, animal, "RegexValidator, prefix test a function"_s);
      fields.add(SafePointer<TextInputControl>(animal));
      names.add("Animal"_s);

      // Two functions: the verdict, and the fixup Enter applies to an
      // intermediate text. "7" waits; Enter makes it "8" and commits.
      SafePointer<TextField> even = SafePointer<TextField>::create("4"_s);
      even->setValidator(SafePointer<FunctionValidator>::create(
                            Function<ValidationState(String)>(&EvenNumber::judge),
                            Function<String(String)>(&EvenNumber::finish)));
      form->addRow("Even"_s, even, "FunctionValidator: an odd number is rounded up on Enter"_s);
      fields.add(SafePointer<TextInputControl>(even));
      names.add("Even"_s);

      // ---- Masks --------------------------------------------------------
      form->addHeading("Masks"_s);

      // A mask: the shape is on screen from the start, and typing fills it.
      // ";_" names the blank an empty slot shows, so the shape reads as
      // slots rather than as a bracket, a space and a dash.
      SafePointer<TextField> phone = SafePointer<TextField>::create();
      phone->setInputMask(InputMask("(999) 999-9999;_"_s));
      form->addRow("Phone"_s, phone, "(999) 999-9999: digits, the rest is the mask's"_s);
      fields.add(SafePointer<TextInputControl>(phone));
      names.add("Phone"_s);

      // Letters put in capitals by '>', then digits: a plate typed in
      // lower case comes out "KA-01-AB-1234".
      SafePointer<TextField> plate = SafePointer<TextField>::create();
      plate->setInputMask(InputMask(">AA-99-AA-9999;_"_s));
      form->addRow("Plate"_s, plate, ">AA-99-AA-9999: letters in capitals, then digits"_s);
      fields.add(SafePointer<TextInputControl>(plate));
      names.add("Plate"_s);

      // Required and optional slots: a code of three letters and one to
      // four digits. '0' is a digit that may stay empty, so "ABC-7" is
      // complete and "AB-"_s is not.
      SafePointer<TextField> code = SafePointer<TextField>::create();
      code->setInputMask(InputMask(">AAA-9000;_"_s));
      form->addRow("Code"_s, code, ">AAA-9000: three letters, one to four digits"_s);
      fields.add(SafePointer<TextInputControl>(code));
      names.add("Code"_s);

      // '#' is a mask character (a digit or a sign), so a literal one is
      // escaped; 'H' takes a hex digit in either case, and '<' lowers it.
      SafePointer<TextField> hex = SafePointer<TextField>::create();
      hex->setInputMask(InputMask("\\#<HHHHHH;_"_s));
      form->addRow("Hex"_s, hex, "\\#<HHHHHH: a literal '#', six hex digits in lower case"_s);
      fields.add(SafePointer<TextInputControl>(hex));
      names.add("Hex"_s);

      // Any character but a blank, 'X', and any character at all, 'x': a
      // mask on text that is not letters or digits.
      SafePointer<TextField> pair = SafePointer<TextField>::create();
      pair->setInputMask(InputMask("X/X;_"_s));
      form->addRow("Pair"_s, pair, "X/X: any two characters either side of a slash"_s);
      fields.add(SafePointer<TextInputControl>(pair));
      names.add("Pair"_s);

      // ---- Completion ---------------------------------------------------
      form->addHeading("Completion"_s);

      const Array<String> cityNames = Array<String>::of("Hyderabad"_s, "Hubli"_s, "Mumbai"_s,
                                                        "Mysuru"_s, "Chennai"_s, "Kolkata"_s);

      // A search with suggestions: a popup of the matches and the rest of
      // the first one written inline; Enter takes it and runs the search.
      SafePointer<SearchField> city   = SafePointer<SearchField>::create();
      SafePointer<Completer>   cities = SafePointer<Completer>::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(cityNames)));
      cities->setMode(CompletionMode::POPUP_AND_INLINE);
      city->setCompleter(cities);
      city->setPlaceholder("City"_s);
      form->addRow("City"_s, city, "popup and inline, prefix: type a letter; Tab keeps the rest"_s);
      fields.add(SafePointer<TextInputControl>(city));
      names.add("City"_s);

      // A popup alone, matching anywhere in the name after two letters:
      // "ba" offers Hyderabad and Mumbai; Down and Enter pick one.
      SafePointer<TextField> anywhere = SafePointer<TextField>::create();
      SafePointer<Completer> contains = SafePointer<Completer>::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(cityNames)));
      contains->setMode(CompletionMode::POPUP);
      contains->setMinimumPrefixLength(2_si);
      contains->model()->setFilter(CompletionFilter::CONTAINS);
      anywhere->setCompleter(contains);
      anywhere->setPlaceholder("two letters from anywhere in a city"_s);
      form->addRow("Anywhere"_s, anywhere, "popup, contains, after two letters"_s);
      fields.add(SafePointer<TextInputControl>(anywhere));
      names.add("Anywhere"_s);

      // The inline suffix alone, case-sensitive: "M" offers Mumbai, "m"
      // offers nothing. Tab or Enter keeps it; Backspace drops it.
      SafePointer<TextField> exact  = SafePointer<TextField>::create();
      SafePointer<Completer> suffix = SafePointer<Completer>::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(cityNames)));
      suffix->setMode(CompletionMode::INLINE);
      suffix->model()->setCaseSensitive(true);
      exact->setCompleter(suffix);
      exact->setPlaceholder("a capital letter"_s);
      form->addRow("Exact"_s, exact, "inline, case-sensitive prefix"_s);
      fields.add(SafePointer<TextInputControl>(exact));
      names.add("Exact"_s);

      // ---- A multiline control ------------------------------------------
      form->addHeading("Notes"_s);

      // A text area has no Enter to commit on, so its validator only ever
      // refuses: the eighty-first character does not go in.
      SafePointer<TextArea> notes = SafePointer<TextArea>::create();
      notes->setValidator(SafePointer<FunctionValidator>::create(
                             Function<ValidationState(String)>([](String text) {
            return(text.length() > 80_si ? ValidationState::INVALID : ValidationState::ACCEPTABLE);
         })));
      notes->setPlaceholder("at most eighty characters"_s);
      form->addRow("Notes"_s, notes, "FunctionValidator on a TextArea: refuses, never marks"_s);
      fields.add(SafePointer<TextInputControl>(notes));
      names.add("Notes"_s);

      // ---- The same rules in a table ------------------------------------
      // The share column takes a whole number in range and the phone
      // column the mask; the city column takes anything.
      SafePointer<CityModel>          model = SafePointer<CityModel>::create();
      SafePointer<TableView<String> > table = SafePointer<TableView<String> >::create(
         SafePointer<TableModel<String> >(model));
      table->setEditable(true);
      table->setColumnEditable(0_si, true);
      table->setColumnEditable(1_si, true);
      table->setColumnEditable(2_si, true);
      table->setColumnValidator(1_si, SafePointer<IntegerValidator>::create(0_sl, 100_sl));
      table->setColumnInputMask(2_si, InputMask("(999) 999-9999;_"_s));
      table->setCellCommitHandler(Function<sbool(sint, sint, String)>(
                                     [model](sint row, sint column, String text) mutable {
            return(model->put(row, column, text));
         }));
      // A table standing alone on a form: a press anywhere else drops
      // what was picked, as the reader expects of it here.
      table->setSelectionClearedOnOutsidePress(true);
      table->setLayoutParameters(table->layoutParameters().withGrow(1.0_sd));

      // What each edit and each commit said, in the status line.
      for (sint i = 0_si; i < fields.size(); ++i) {
         SafePointer<TextInputControl> field = fields[i];
         const String name = names[i];

         (void)field->addEventListener(EventType::VALUE_CHANGED,
                                       Function<void(SafePointer<Event>)>(
                                          [shell, field, name](SafePointer<Event>) mutable {
               shell->setStatusText(String::format("{}: {} -- {}"_s, name, field->valueText(),
                                                   StateNames::of(field->validationState())));
            }));
         (void)field->addEventListener(EventType::ACTION,
                                       Function<void(SafePointer<Event>)>(
                                          [shell, field, name](SafePointer<Event> raised) mutable {
               const String command = Class::cast<ActionEvent>(*raised.getPointer()).commandId();

               if (command.equals("commit"_s)) {
                  shell->setStatusText(String::format("{}: committed {}"_s, name, field->valueText()));
               } else if (command.equals("commit.refused"_s)) {
                  shell->setStatusText(String::format("{}: not a value yet, marked: {}"_s, name,
                                                      field->valueText()));
               } else if (command.equals(Completer::ACTIVATE_COMMAND)) {
                  shell->setStatusText(String::format("{}: completed to {}"_s, name, field->valueText()));
               } else if (command.equals("search.run"_s)) {
                  shell->setStatusText(String::format("{}: searching for {}"_s, name, field->valueText()));
               }
            }));
      }

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(14.0_sd))
                                .withGrow(1.0_sd));
      body->addChild(form);
      body->addChild(table);

      // The margin is the body's, and a scroller measures its content
      // without one, so the body goes in through a column that honours it.
      SafePointer<Column> scrolled = SafePointer<Column>::create(0.0_sd);

      scrolled->addChild(SafePointer<Component>(body));

      SafePointer<ScrollView> scroller = SafePointer<ScrollView>::create(SafePointer<Component>(scrolled));
      scroller->setLayoutParameters(scroller->layoutParameters().withGrow(1.0_sd));
      shell->setContent(scroller);
      shell->setStatusText("Type into a field; Enter commits or marks it"_s);
      shell->setCentredBounds(760.0_sd, 820.0_sd);
      shell->open();
   }
};
} // namespace com::example::ui::text

SRISHTI_UI_MAIN(com::example::ui::text::InputValidationDemo)
