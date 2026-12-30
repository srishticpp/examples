// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the five small controls a real screen keeps needing.
//
// A Switch is a setting rather than a list entry, so it says on or off instead
// of included or not. A SearchField carries its magnifier and its clear mark
// inside its own trailing edge and runs on Enter rather than on every letter.
// A NumericField holds a number -- letters never reach it, the arrows step it,
// and the range is enforced when the field is left rather than per keystroke.
// A Spinner says work is running without claiming to know how far along it is.
// An EmptyState says what is missing and offers the thing that would end it.
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/SmallControlsParts.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief The five small controls a real screen keeps needing. */
class SmallControlsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Small controls"_s);

      shell->setSubtitle("A switch, a search field, a numeric field, a spinner, "
                         "and what to show when nothing is there"_s);

      SmallControlsParts screen;

      // Every control first, then the wiring, then the layout: a listener
      // written before the control it reads from has nothing to read.
      screen.setSearch(SafePointer<SearchField>::create());
      screen.setLive(SafePointer<Switch>::create("Filter as I type"_s));
      screen.setClearable(SafePointer<Switch>::create("Offer a clear mark"_s));
      screen.setSpinner(SafePointer<Spinner>::create());
      screen.setProgress(note("Idle"_s));
      screen.setSummary(note(String::EMPTY));
      screen.setResults(SafePointer<Column>::create(0.0_sd));
      screen.setMachines(SafePointer<NumericField>::create(5.0_sd));
      screen.setRate(SafePointer<NumericField>::create(2.5_sd));

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(searchBar(screen));
      body->addChild(progressLine(screen));
      screen.getResults()->setLayoutParameters(
         screen.getResults()->layoutParameters().withGrow(1.0_sd));
      body->addChild(SafePointer<Component>(screen.getResults()));
      body->addChild(settings(screen));
      body->addChild(SafePointer<Component>(screen.getSummary()));

      showResults(screen, catalogue());
      describe(screen);
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("Enter runs the search; the switch makes it run as you "
                           "type instead"_s);
      shell->setCentredBounds(880.0_sd, 720.0_sd);
      shell->open();
   }

private:
   /** @brief The search field and the two switches that change how it behaves. */
   static SafePointer<Component> searchBar(SmallControlsParts screen) {
      SafePointer<Row> row = SafePointer<Row>::create(10.0_sd);

      screen.getSearch()->setPlaceholder("Search modules..."_s);
      screen.getSearch()->setLayoutParameters(
         screen.getSearch()->layoutParameters().withGrow(1.0_sd));
      // Enter reports itself as an action: a search that costs something -- a
      // query, a scan -- should not run on every letter unless it is asked to.
      auto onEnter = Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            runSearch(screen);
         });

      (void)screen.getSearch()->addEventListener(EventType::ACTION, onEnter);
      auto onTyped = Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            if (screen.getLive()->isSelected()) {
               // After the keystroke has reached the text, not before it.
               EventQueue::current().invokeLater(Function<void()>([screen]() mutable {
                  runSearch(screen);
               }));
            }
         });

      (void)screen.getSearch()->addEventListener(EventType::TEXT_INPUT, onTyped);
      row->addChild(SafePointer<Component>(screen.getSearch()));

      (void)screen.getLive()->addEventListener(EventType::ACTION,
                                               Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            describe(screen);
            if (screen.getLive()->isSelected()) {
               runSearch(screen);
            }
         }));
      row->addChild(SafePointer<Component>(screen.getLive()));

      // Set rather than fired: the switch starts on because the field does,
      // and nobody is told a gesture happened.
      screen.getClearable()->setSelected(true);
      auto onClearable = Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            screen.getSearch()->setClearable(screen.getClearable()->isSelected());
            describe(screen);
         });

      (void)screen.getClearable()->addEventListener(EventType::ACTION, onClearable);
      row->addChild(SafePointer<Component>(screen.getClearable()));
      return(SafePointer<Component>(row));
   }

   /** @brief The spinner and the line beside it, shown only while work runs. */
   static SafePointer<Component> progressLine(SmallControlsParts screen) {
      SafePointer<Row> row = SafePointer<Row>::create(8.0_sd);

      screen.getSpinner()->setDiameter(16.0_sd);
      // Stopped and hidden until there is something to say: a spinner that
      // turns with nothing behind it is a lie the reader learns to ignore.
      screen.getSpinner()->setSpinning(false);
      screen.getSpinner()->setVisible(false);
      row->addChild(SafePointer<Component>(screen.getSpinner()));
      row->addChild(SafePointer<Component>(screen.getProgress()));
      return(SafePointer<Component>(row));
   }

   /** @brief Two numbers, held to their ranges and written to their precision. */
   static SafePointer<Component> settings(SmallControlsParts screen) {
      SafePointer<FormLayout> form = SafePointer<FormLayout>::create();

      form->setNameWidth(150.0_sd);
      form->setFieldWidth(320.0_sd);
      form->addHeading("Settings"_s);

      // Whole machines only, from one upwards: a licence for half a machine is
      // not a licence, and the field never holds one.
      screen.getMachines()->setRange(1.0_sd, 500.0_sd);
      screen.getMachines()->setStep(1.0_sd);
      auto onMachines = Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            describe(screen);
         });

      (void)screen.getMachines()->addEventListener(EventType::VALUE_CHANGED, onMachines);
      form->addRow("Maximum machines"_s, SafePointer<Component>(screen.getMachines()),
                   "Arrow keys step by one, Page keys by ten"_s, true);

      screen.getRate()->setRange(0.0_sd, 999.99_sd);
      screen.getRate()->setDecimals(2_si);
      screen.getRate()->setStep(0.25_sd);
      (void)screen.getRate()->addEventListener(EventType::VALUE_CHANGED,
                                               Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            describe(screen);
         }));
      form->addRow("Rate per seat"_s, SafePointer<Component>(screen.getRate()),
                   "Two decimals, a quarter to a step"_s);

      SafePointer<Row>    steps = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> up    = SafePointer<Button>::create("Add ten machines"_s);

      (void)up->addEventListener(EventType::ACTION,
                                 Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            // Stepped past the top, the field stops at the top rather than
            // holding a number it would refuse from the keyboard.
            screen.getMachines()->stepBy(10_si);
            describe(screen);
         }));
      steps->addChild(SafePointer<Component>(up));

      SafePointer<Button> down = SafePointer<Button>::create("Take ten away"_s);

      (void)down->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
            screen.getMachines()->stepBy(-10_si);
            describe(screen);
         }));
      steps->addChild(SafePointer<Component>(down));
      form->addSpanning(SafePointer<Component>(steps));
      return(SafePointer<Component>(form));
   }

   /** @brief How long the stood-in search takes before its answer arrives. */
   static constexpr slong SEARCH_MILLIS = 450_sl;

   /** @brief What the search runs over. */
   static Array<String> catalogue() {
      return(Array<String>::of("audio"_s, "cache"_s, "compute"_s,
                               "httpclient"_s, "httpgateway"_s, "httpserver"_s,
                               "image"_s, "json"_s, "ldapclient"_s,
                               "math"_s, "mcpclient"_s, "mcpserver"_s,
                               "memory"_s, "plugin"_s, "postgres"_s,
                               "sftpclient"_s, "smtpclient"_s, "ssh"_s,
                               "templates"_s, "ui"_s, "unicode"_s,
                               "video"_s, "workflow"_s, "xml"_s));
   }

   /** @brief The entries of @p values whose name holds @p needle. */
   static Array<String> matching(const Array<String>& values, const String& needle) {
      const String wanted = needle.trim().toLowerCase();

      if (wanted.isEmpty()) {
         return(values);
      }
      DynamicArray<String> kept;

      for (sint i = 0_si; i < values.length(); ++i) {
         if (values[i].toLowerCase().contains(wanted)) {
            kept.add(values[i]);
         }
      }
      return(kept.toArray());
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief The line under everything, so each control's state is readable. */
   static void describe(SmallControlsParts screen) {
      screen.getSummary()->setText(String::format(
                                      "Machines {} ({}-{}), rate {}, live filter {}, clear mark {}"_s,
                                      screen.getMachines()->value(), screen.getMachines()->minimum(),
                                      screen.getMachines()->maximum(), screen.getRate()->text(),
                                      String(screen.getLive()->isSelected() ? "on" : "off"),
                                      String(screen.getClearable()->isSelected() ? "offered" : "withheld")));
   }

   /** @brief Shows @p found, or what to do about there being none of it. */
   static void showResults(SmallControlsParts screen, Array<String> found) {
      screen.getResults()->clearChildren();
      if (found.length() == 0_si) {
         SafePointer<EmptyState> empty = SafePointer<EmptyState>::create(
            "No modules matched"_s,
            "Nothing in the catalogue holds \""_s + screen.getSearch()->text().trim() +
            "\". Clear the search to see all of them again."_s);
         SafePointer<Button> clear = SafePointer<Button>::create("Clear the search"_s);

         // An empty state that only says a thing is missing leaves the reader to
         // find the way out of it; this one offers the way out.
         (void)clear->addEventListener(EventType::ACTION,
                                       Function<void(SafePointer<Event>)>([screen](SafePointer<Event>) mutable {
               screen.getSearch()->setText(String::EMPTY);
               runSearch(screen);
            }));
         empty->setAction(SafePointer<Component>(clear));
         empty->setLayoutParameters(empty->layoutParameters().withGrow(1.0_sd));
         screen.getResults()->addChild(SafePointer<Component>(empty));
         return;
      }
      SafePointer<ListView<String> > list = SafePointer<ListView<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(found)));

      list->setLayoutParameters(list->layoutParameters().withGrow(1.0_sd));
      screen.getResults()->addChild(SafePointer<Component>(list));
   }

   /** @brief Runs the search: the spinner turns, and the answer arrives after it. */
   static void runSearch(SmallControlsParts screen) {
      const String needle = screen.getSearch()->text();

      screen.getSpinner()->setVisible(true);
      screen.getSpinner()->setSpinning(true);
      screen.getProgress()->setText("Searching..."_s);
      // Stood in for here, because a demo has nothing slow to wait on: the point
      // is that the spinner turns while something else is happening and stops
      // when it is done, not that searching a list of names takes time.
      EventQueue::current().invokeLater(Function<void()>([screen, needle]() mutable {
            const Array<String> found = matching(catalogue(), needle);

            screen.getSpinner()->setSpinning(false);
            screen.getSpinner()->setVisible(false);
            screen.getProgress()->setText(found.length() == 0_si ?
                                          "Nothing matched"_s  : String::format(
                                             "{} of {} modules"_s,
                                             found.length(), catalogue().length()));
            showResults(screen, found);
         }), Duration::ofMillis(SEARCH_MILLIS));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::SmallControlsDemo)
