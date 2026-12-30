// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: two revisions of a file compared the way a reviewer reads
// them -- side by side with the changed words emphasised, or unified the
// way a patch prints, with change navigation riding the toolbar. A block
// folds away behind its first line on both sides at once: press the
// marker beside it in either gutter, or the badge after it to open it.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::text {

/** @brief Two revisions of a file compared side by side or unified, with folding and change navigation. */
class DiffViewDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("DiffView"_s);

      shell->setSubtitle("press an arrow beside a change to carry it across"_s);

      SafePointer<DiffView> diff = SafePointer<DiffView>::create(
         original(), modified());
      diff->setLanguage(CodeLanguage::CPP);
      diff->setLayoutParameters(diff->layoutParameters()
                                .withGrow(1.0_sd).withShrink(1.0_sd));

      const DiffModel    summary = diff->model();
      SafePointer<Label> counter = SafePointer<Label>::create(
         String::format(
            "{} changes: +{} -{}"_s,
            diff->changeCount(), summary.addedLineCount(), summary.removedLineCount()));
      counter->setSecondary(true);
      // Carrying a change makes the comparison again, and so does
      // typing in a side that is open for it, so the tally is read
      // back from the view rather than remembered.
      Function<void(SafePointer<Event>)> retally(
         [diff, counter](SafePointer<Event>) mutable {
         const DiffModel now = diff->model();
         counter->setText(String::format(
                             "{} changes: +{} -{}"_s,
                             diff->changeCount(), now.addedLineCount(), now.removedLineCount()));
            });
      (void)diff->addEventListener(EventType::ACTION, retally);
      (void)diff->addEventListener(EventType::VALUE_CHANGED, retally);

      SafePointer<Button> previous =
         SafePointer<Button>::create("Previous"_s);
      (void)previous->addEventListener(EventType::ACTION,
                                       Function<void(SafePointer<Event>)>(
                                          [diff](SafePointer<Event>) mutable {
            diff->previousChange();
         }));
      SafePointer<Button> next = SafePointer<Button>::create("Next"_s);
      (void)next->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>(
                                      [diff](SafePointer<Event>) mutable {
            diff->nextChange();
         }));

      // Which side accepts a change, and so which arrows are offered.
      SafePointer<CheckBox> intoLeft =
         SafePointer<CheckBox>::create("\u2190 into left"_s);
      intoLeft->setSelected(true);
      (void)intoLeft->addEventListener(EventType::VALUE_CHANGED,
                                       Function<void(SafePointer<Event>)>(
                                          [diff, intoLeft](SafePointer<Event>) mutable {
            diff->setCopyToLeftEnabled(intoLeft->isSelected());
         }));
      SafePointer<CheckBox> intoRight =
         SafePointer<CheckBox>::create("into right \u2192"_s);
      intoRight->setSelected(true);
      (void)intoRight->addEventListener(EventType::VALUE_CHANGED,
                                        Function<void(SafePointer<Event>)>(
                                           [diff, intoRight](SafePointer<Event>) mutable {
            diff->setCopyToRightEnabled(intoRight->isSelected());
         }));

      // Which side may be typed in. What the reader types becomes that
      // side's text, so the comparison follows their hand.
      SafePointer<CheckBox> editLeft =
         SafePointer<CheckBox>::create("edit left"_s);
      (void)editLeft->addEventListener(EventType::VALUE_CHANGED,
                                       Function<void(SafePointer<Event>)>(
                                          [diff, editLeft](SafePointer<Event>) mutable {
            diff->setLeftEditable(editLeft->isSelected());
         }));
      SafePointer<CheckBox> editRight =
         SafePointer<CheckBox>::create("edit right"_s);
      (void)editRight->addEventListener(EventType::VALUE_CHANGED,
                                        Function<void(SafePointer<Event>)>(
                                           [diff, editRight](SafePointer<Event>) mutable {
            diff->setRightEditable(editRight->isSelected());
         }));

      // A faint line down each level of indentation, drawn unless the
      // reader would rather read the changes alone.
      SafePointer<CheckBox> guides =
         SafePointer<CheckBox>::create("guides"_s);
      guides->setSelected(true);
      (void)guides->addEventListener(EventType::VALUE_CHANGED,
                                     Function<void(SafePointer<Event>)>(
                                        [diff, guides](SafePointer<Event>) mutable {
            diff->setIndentGuided(guides->isSelected());
         }));

      // Folding, on by default, and every block folded or opened at
      // once; one marker folds one block, on both sides together.
      SafePointer<CheckBox> folding =
         SafePointer<CheckBox>::create("folding"_s);
      folding->setSelected(true);
      (void)folding->addEventListener(EventType::VALUE_CHANGED,
                                      Function<void(SafePointer<Event>)>(
                                         [diff, folding](SafePointer<Event>) mutable {
            diff->setFoldingEnabled(folding->isSelected());
         }));
      SafePointer<Button> foldAll = SafePointer<Button>::create("Fold all"_s);
      (void)foldAll->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>(
                                         [diff](SafePointer<Event>) mutable {
            diff->foldAll();
         }));
      SafePointer<Button> unfoldAll = SafePointer<Button>::create("Unfold all"_s);
      (void)unfoldAll->addEventListener(EventType::ACTION,
                                        Function<void(SafePointer<Event>)>(
                                           [diff](SafePointer<Event>) mutable {
            diff->unfoldAll();
         }));

      SafePointer<CheckBox> unified =
         SafePointer<CheckBox>::create("Unified"_s);
      (void)unified->addEventListener(EventType::VALUE_CHANGED,
                                      Function<void(SafePointer<Event>)>(
                                         [diff, unified](SafePointer<Event>) mutable {
            diff->setMode(unified->isSelected() ? DiffMode::UNIFIED :
                          DiffMode::SIDE_BY_SIDE);
         }));

      SafePointer<Row> toolbar = SafePointer<Row>::create(10.0_sd);
      toolbar->addChild(SafePointer<Component>(previous));
      toolbar->addChild(SafePointer<Component>(next));
      toolbar->addChild(SafePointer<Component>(intoLeft));
      toolbar->addChild(SafePointer<Component>(intoRight));
      toolbar->addChild(SafePointer<Component>(editLeft));
      toolbar->addChild(SafePointer<Component>(editRight));
      toolbar->addChild(SafePointer<Component>(guides));
      toolbar->addChild(SafePointer<Component>(folding));
      toolbar->addChild(SafePointer<Component>(foldAll));
      toolbar->addChild(SafePointer<Component>(unfoldAll));
      toolbar->addChild(SafePointer<Component>(unified));
      toolbar->addChild(SafePointer<Component>(counter));

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);
      body->addChild(SafePointer<Component>(toolbar));
      body->addChild(SafePointer<Component>(diff));
      body->setLayoutParameters(body->layoutParameters()
                                .withGrow(1.0_sd).withShrink(1.0_sd)
                                .withMargin(Insets(14.0_sd)));

      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1060.0_sd, 620.0_sd);
      shell->open();
   }

private:
   /** @brief The older revision of the file the demo compares. */
   static String original() {
      return(
         "#include \"engine.hpp\"\n"
         "#include <cstdio>\n"
         "\n"
         "namespace {\n"
         "const int RETRIES = 3;\n"
         "int launchCount = 4;\n"
         "}\n"
         "\n"
         "bool ignite(Engine& engine) {\n"
         "   if (!engine.fueled()) {\n"
         "      return false;\n"
         "   }\n"
         "   engine.prime();\n"
         "   return engine.start();\n"
         "}\n"
         "\n"
         "int stage(Engine& engine, int index) {\n"
         "   printf(\"stage %d\\n\", index);\n"
         "   engine.advance(index);\n"
         "   return index + 1;\n"
         "}\n"
         "\n"
         "void abortRun(Engine& engine) {\n"
         "   engine.vent();\n"
         "   engine.stop();\n"
         "}\n"
         "\n"
         "void shutdown(Engine& engine) {\n"
         "   engine.stop();\n"
         "}\n"_s);
   }

   /** @brief The newer revision, with telemetry added and abortRun removed. */
   static String modified() {
      return(
         "#include \"engine.hpp\"\n"
         "#include \"telemetry.hpp\"\n"
         "#include <cstdio>\n"
         "\n"
         "namespace {\n"
         "const int RETRIES = 5;\n"
         "const int TIMEOUT = 30;\n"
         "int launchCount = 7;\n"
         "}\n"
         "\n"
         "bool ignite(Engine& engine) {\n"
         "   if (!engine.fueled()) {\n"
         "      telemetry::warn(\"dry ignition\");\n"
         "      return false;\n"
         "   }\n"
         "   engine.prime();\n"
         "   telemetry::mark(\"ignition\");\n"
         "   return engine.start();\n"
         "}\n"
         "\n"
         "int stage(Engine& engine, int index) {\n"
         "   telemetry::mark(\"stage\");\n"
         "   engine.advance(index);\n"
         "   return index + 1;\n"
         "}\n"
         "\n"
         "void shutdown(Engine& engine) {\n"
         "   engine.drain();\n"
         "   engine.stop();\n"
         "}\n"_s);
   }
};
} // namespace com::example::ui::text

SRISHTI_UI_MAIN(com::example::ui::text::DiffViewDemo)
