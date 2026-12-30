// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: one Edit menu for every editable control -- the shared undo
// framework. Every control that takes edits keeps them as commands on an
// UndoStack it answers from undoStack(): the text area, the two fields, the
// code view and the diagram here each do, and the Edit menu's Undo and Redo
// are the framework's own commands, acting on the history of whatever is
// focused. The two fields are put on one stack, so a press of undo in either
// walks back through both in the order they were typed. The counter is a
// document of the application's own: its command is written here, pushed on
// a stack the window keeps in an UndoGroup, and the two buttons beside it
// act on the group. The status line reads the focused stack, and Mark saved
// sets its clean point, after which the line says whether the document is
// as it was saved.
#include "com/example/ui/undo/CountStep.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::diagram;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::undo;

namespace com::example::ui::undo {

/** @brief Puts an application command and an editable diagram on the framework undo history. */
class UndoDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Undo"_s);

      shell->setSubtitle("Primary+Z undoes whatever is focused; the Edit menu is the framework's"_s);

      // --- The controls, each with a history of its own ---
      SafePointer<TextArea> notes = SafePointer<TextArea>::create();
      notes->setText("Type here, then undo.\n"_s);
      notes->setLayoutParameters(notes->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<TextField> title = SafePointer<TextField>::create();
      SafePointer<TextField> copy  = SafePointer<TextField>::create();

      title->setPlaceholder("title"_s);
      copy->setPlaceholder("copy -- shares the title's history"_s);
      // One history for the two: an undo in either walks back through both.
      copy->setUndoStack(title->undoStack());

      SafePointer<CodeView> code = SafePointer<CodeView>::create();
      code->setText("{\n  \"name\": \"undo\",\n  \"steps\": 0\n}\n"_s);
      code->setEditable(true);
      code->setLayoutParameters(code->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<DiagramView> picture = buildDiagram();
      picture->setLayoutParameters(picture->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      // --- The application's own document: a counter on its own stack ---
      SafePointer<Label>     count    = SafePointer<Label>::create("0"_s);
      SafePointer<UndoStack> counting = SafePointer<UndoStack>::create();
      SafePointer<UndoGroup> group    = SafePointer<UndoGroup>::create();

      group->setActiveStack(counting);

      SafePointer<Button> countUp = SafePointer<Button>::create("Count up"_s);
      (void)countUp->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>(
                                         [count, counting](SafePointer<Event>) mutable {
            const sint now = Integer::parseInt(count->text());

            // push() applies the command through its redo() and records it.
            (void)counting->push(SafePointer<UndoCommand>(
                                    SafePointer<CountStep>::create(WeakPointer<Label>(count), now, now + 1_si)));
         }));
      SafePointer<Button> countBack = SafePointer<Button>::create("Undo count"_s);
      (void)countBack->addEventListener(EventType::ACTION,
                                        Function<void(SafePointer<Event>)>([group](SafePointer<Event>) mutable {
            (void)group->undo();
         }));
      SafePointer<Button> countAgain = SafePointer<Button>::create("Redo count"_s);
      (void)countAgain->addEventListener(EventType::ACTION,
                                         Function<void(SafePointer<Event>)>([group](SafePointer<Event>) mutable {
            (void)group->redo();
         }));

      // --- The diagram's own buttons: a change routed through the view is a step ---
      SafePointer<Button> rename = SafePointer<Button>::create("Rename selected"_s);
      (void)rename->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([picture](SafePointer<Event>) mutable {
            if (picture->selectedNodeId().isEmpty()) {
               return;
            }
            picture->updateNode(picture->selectedNodeId(), Function<void(SafePointer<DiagramNode>)>(
                                   [](SafePointer<DiagramNode> node) {
               node->setText(node->text() + "!"_s);
               node->setShape(NodeShape::ROUNDED);
            }));
         }));
      SafePointer<Button> pack = SafePointer<Button>::create("Pack"_s);
      (void)pack->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([picture](SafePointer<Event>) mutable {
            picture->packToOrigin();
         }));

      // --- The status line: what the focused control's history holds ---
      SafePointer<Label> status = SafePointer<Label>::create("Focus a control."_s);
      status->setSecondary(true);

      auto refresh = Function<void()>([status]() mutable {
            SafePointer<UndoStack> focused = UndoGroup::focusedStack();

            if (!focused) {
               status->setText("The focused control keeps no history."_s);
               return;
            }
            status->setText(String::format("{} steps, at {}; undo {}, redo {}; {}"_s,
                                           focused->count(), focused->index(),
                                           focused->canUndo() ? "yes"_s : "no"_s,
                                           focused->canRedo() ? "yes"_s : "no"_s,
                                           focused->isClean() ? "as saved"_s : "changed since saved"_s));
         });
      // Told by every stack as it changes, and by every control as it takes focus.
      Function<void(SafePointer<Event>)> focusChanged([refresh](SafePointer<Event>) mutable {
                                                      refresh.apply();
            });
      DynamicArray<SafePointer<Component> > editors;

      editors.add(SafePointer<Component>(notes));
      editors.add(SafePointer<Component>(title));
      editors.add(SafePointer<Component>(copy));
      editors.add(SafePointer<Component>(code));
      editors.add(SafePointer<Component>(picture));
      for (sint i = 0_si; i < editors.size(); ++i) {
         (void)editors[i]->addEventListener(EventType::FOCUS_GAINED, focusChanged);
         UndoGroup::stackOf(editors[i])->onChanged(refresh);
      }

      // --- The menu: the framework's commands, over whatever is focused ---
      SafePointer<MenuBar> bar  = SafePointer<MenuBar>::create();
      SafePointer<Menu>    edit = SafePointer<Menu>::create("Edit"_s);

      edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.undo"_s), UndoGroup::editUndoCommand(),
                                                  KeyGesture("Primary+Z"_s)));
      edit->addItem(SafePointer<MenuItem>::create(UiStrings::of("edit.redo"_s), UndoGroup::editRedoCommand(),
                                                  KeyGesture("Primary+Shift+Z"_s)));
      edit->addSeparator();
      edit->addItem(SafePointer<MenuItem>::create("Mark saved"_s,
                                                  Command("file.save"_s, Function<void()>([refresh]() mutable {
            SafePointer<UndoStack> focused = UndoGroup::focusedStack();

            if (focused) {
               focused->setClean();
               refresh.apply();
            }
         }), Function<sbool()>([]() {
            return(!UndoGroup::focusedStack().isNull());
         })), KeyGesture("Primary+S"_s)));
      bar->addMenu(edit);
      shell->setMenuBar(bar);

      // --- Layout ---
      SafePointer<Row> fields = SafePointer<Row>::create(8.0_sd);
      fields->addChild(SafePointer<Component>(title));
      fields->addChild(SafePointer<Component>(copy));

      SafePointer<Column> left = SafePointer<Column>::create(8.0_sd);
      left->addChild(SafePointer<Component>(fields));
      left->addChild(SafePointer<Component>(notes));
      left->addChild(SafePointer<Component>(code));
      left->setLayoutParameters(left->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Row> tools = SafePointer<Row>::create(8.0_sd);
      tools->addChild(SafePointer<Component>(rename));
      tools->addChild(SafePointer<Component>(pack));
      tools->addChild(SafePointer<Component>(count));
      tools->addChild(SafePointer<Component>(countUp));
      tools->addChild(SafePointer<Component>(countBack));
      tools->addChild(SafePointer<Component>(countAgain));

      SafePointer<Column> right = SafePointer<Column>::create(8.0_sd);
      right->addChild(SafePointer<Component>(tools));
      right->addChild(SafePointer<Component>(picture));
      right->setLayoutParameters(right->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Row> panes = SafePointer<Row>::create(14.0_sd);
      panes->addChild(SafePointer<Component>(left));
      panes->addChild(SafePointer<Component>(right));
      panes->setLayoutParameters(panes->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);
      body->addChild(SafePointer<Component>(panes));
      body->addChild(SafePointer<Component>(status));
      body->setLayoutParameters(body->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                                .withMargin(Insets(14.0_sd)));

      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1000.0_sd, 640.0_sd);
      shell->open();
   }

private:
   /** @brief A diagram of three nodes to drag, join, delete and rename. */
   static SafePointer<DiagramView> buildDiagram() {
      SafePointer<DiagramView> view = SafePointer<DiagramView>::create();
      SafePointer<DiagramNode> plan = SafePointer<DiagramNode>::create("plan"_s, "Plan"_s);
      SafePointer<DiagramNode> make = SafePointer<DiagramNode>::create("make"_s, "Make"_s);
      SafePointer<DiagramNode> ship = SafePointer<DiagramNode>::create("ship"_s, "Ship"_s);

      plan->setPosition(Point(20.0_sd, 30.0_sd));
      make->setPosition(Point(180.0_sd, 30.0_sd));
      ship->setPosition(Point(340.0_sd, 30.0_sd));
      view->addNode(plan);
      view->addNode(make);
      view->addNode(ship);
      (void)view->connect("plan"_s, "make"_s);
      (void)view->connect("make"_s, "ship"_s);
      view->setEditable(true);
      view->setGridShown(true);
      // What was built is the starting picture, not three edits to take back.
      view->undoStack()->clear();
      return(view);
   }
};
} // namespace com::example::ui::undo

SRISHTI_UI_MAIN(com::example::ui::undo::UndoDemo)
