// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: moving a control to another place without its leaving the window.
//
// Container::moveChild() reorders a control among its container's children,
// or adopts it from another container of the same window, in one step: the
// control keeps the keyboard, a half-typed composition, a popup it opened and
// what it is bound to, and its parent is told once. The playground moves three
// controls -- a field bound both ways, a field bound one way and a choice --
// between two group boxes and a form, into a hidden box and a disabled box
// (which costs the focus, as hiding where it stood would), and the old way,
// removing and adding, for comparison. Every telling goes to the log.
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::layout {

/** @brief Moves bound and focused controls between containers, with an event log and a reset. */
class ContainerMovePlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Moving controls"_s);

      shell->setSubtitle("moveChild() keeps the keyboard, the composition and the bindings"_s);

      SafePointer<GroupBox>   left     = SafePointer<GroupBox>::create("Left"_s);
      SafePointer<GroupBox>   right    = SafePointer<GroupBox>::create("Right"_s);
      SafePointer<GroupBox>   hidden   = SafePointer<GroupBox>::create("Hidden box"_s);
      SafePointer<GroupBox>   disabled = SafePointer<GroupBox>::create("Disabled box"_s);
      SafePointer<GroupBox>   formBox  = SafePointer<GroupBox>::create("Form"_s);
      SafePointer<FormLayout> form     = SafePointer<FormLayout>::create();
      SafePointer<TextArea>   log      = SafePointer<TextArea>::create();
      SafePointer<Label>      model    = SafePointer<Label>::create();

      formBox->setContent(SafePointer<Component>(form));
      form->setNameWidth(90.0_sd);
      form->addRow("Fixed"_s, SafePointer<Component>(SafePointer<TextField>::create("Stays here"_s)));
      log->setEditable(false);
      log->setLayoutParameters(log->layoutParameters().withMargin(Insets(0.0_sd)));

      // The model the fields are bound to: one both ways, one one way, so it reads as read-only.
      Property<String>               name("Ada"_s);
      SafePointer<TextField>         twoWay = SafePointer<TextField>::create();
      SafePointer<TextField>         oneWay = SafePointer<TextField>::create();
      SafePointer<ComboBox<String> > choice = SafePointer<ComboBox<String> >::create(
         SafePointer<StringListModel>::create(Array<String>::of("Small"_s, "Medium"_s, "Large"_s)));

      (void)twoWay->textProperty().bindBidirectional(name);
      (void)oneWay->textProperty().bind(name);
      (void)model->textProperty().bind(ReadOnlyProperty<String>(name), Function<String(String)>([](String now) {
            return("Model: "_s + now);
         }));
      twoWay->setAccessibleName("Bound both ways"_s);
      oneWay->setAccessibleName("Bound one way"_s);
      choice->setAccessibleName("Choice"_s);
      choice->selectIndex(0_si);

      Array<SafePointer<Component> > movable = Array<SafePointer<Component> >::of(
         SafePointer<Component>(twoWay), SafePointer<Component>(oneWay), SafePointer<Component>(choice));
      const Array<String> names = Array<String>::of("both-ways"_s, "one-way"_s, "choice"_s);
      SafePointer<DynamicArray<String> > lines = SafePointer<DynamicArray<String> >::create();
      SafePointer<sint>      target            = SafePointer<sint>::create(0_si);
      Function<void(String)> note = Function<void(String)>([log, lines](String line) mutable {
            lines->add(line);
            while (lines->size() > 16_si) {
               (void)lines->removeAt(0_si);
            }
            StringBuilder text;

            for (sint i = 0_si; i < lines->size(); ++i) {
               text.append(lines.get()[i]).append('\n');
            }
            log->setText(text.toString());
         });

      // Every telling goes to the log: a move through moveChild() is told once, removing and adding twice.
      for (sint i = 0_si; i < movable.length(); ++i) {
         const String label = names[i];

         (void)movable[i]->parentProperty().observe(Function<void(WeakPointer<Container>)>(
                                                       [note, label](WeakPointer<Container> now) mutable {
               note.apply(label + ": parent told, "_s + (now.lock() ? "placed"_s : "none"_s));
            }));
         (void)movable[i]->addEventListener(EventType::FOCUS_GAINED, Function<void(SafePointer<Event>)>(
                                               [note, label, target, i](SafePointer<Event>) mutable {
               target.get() = i;
               note.apply(label + ": focus gained"_s);
            }));
         (void)movable[i]->addEventListener(EventType::FOCUS_LOST, Function<void(SafePointer<Event>)>(
                                               [note, label](SafePointer<Event>) mutable {
               note.apply(label + ": FOCUS_LOST"_s);
            }));
      }
      hidden->setVisible(false);
      disabled->setEnabled(false);
      disabled->content()->addChild(SafePointer<Component>(SafePointer<Label>::create("Out of reach"_s)));

      Function<void()> reset = Function<void()>([left, hidden, movable, name, lines, log, target, choice]() mutable {
            for (sint i = 0_si; i < movable.length(); ++i) {
               SafePointer<Container> at = movable[i]->parent();

               if (at) {
                  (void)at->removeChild(movable[i]);
               }
               movable[i]->setLayoutParameters(LayoutParameters());
               left->content()->addChild(movable[i]);
            }
            hidden->setVisible(false);
            Property<String> source = name;

            source.set("Ada"_s);
            lines->clear();
            log->setText(String::EMPTY);
            choice->selectIndex(0_si);
            target.get() = 0_si;
         });
      // The control the buttons move: the one that last had the focus. The buttons do not take the focus, so a
      // move leaves it where it is. An adoption goes to the end of its new container.
      const auto moveTo = [movable, names, target, note](const String& where,
                                                         Function<SafePointer<Container>()> into) {
                             return(Function<void()>([movable, names, target, note, where, into]() mutable {
               const SafePointer<Component> child = movable[target.get()];
               SafePointer<Container>       destination = into.apply();

               try {
                  destination->moveChild(child, destination->childCount());
                  note.apply(names[target.get()] + " moved "_s + where);
               } catch (const Throwable& refused) {
                  note.apply(names[target.get()] + " not moved: "_s + refused.getMessage());
               }
            }));
                          };
      // A reorder to the first or the last place in the container it is in: in the form, the row goes with it.
      const auto reorder = [movable, names, target, note](sbool last) {
                              return(Function<void()>([movable, names, target, note, last]() mutable {
               const SafePointer<Component> child = movable[target.get()];
               SafePointer<Container>       at = child->parent();
               sint from = 0_si;

               while (at->childAt(from).getPointer() != child.getPointer()) {
                  ++from;
               }
               const sint to = last ? at->childCount() - 1_si : 0_si;

               at->moveChild(child, to);
               note.apply(String::format("{} reordered {} -> {}"_s, names[target.get()], from, to));
            }));
                           };
      SafePointer<Column>     page    = SafePointer<Column>::create(12.0_sd);
      SafePointer<Row>        boxes   = SafePointer<Row>::create(12.0_sd);
      SafePointer<WrapLayout> actions = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);

      boxes->addChild(SafePointer<Component>(left));
      boxes->addChild(SafePointer<Component>(right));
      boxes->addChild(SafePointer<Component>(formBox));
      boxes->addChild(SafePointer<Component>(hidden));
      boxes->addChild(SafePointer<Component>(disabled));
      addAction(actions, "First"_s, reorder(false));
      addAction(actions, "Last"_s, reorder(true));
      addAction(actions, "To left"_s, moveTo("to the left"_s, Function<SafePointer<Container>()>([left]() mutable {
            return(SafePointer<Container>(left->content()));
         })));
      addAction(actions, "To right"_s, moveTo("to the right"_s, Function<SafePointer<Container>()>([right]() mutable {
            return(SafePointer<Container>(right->content()));
         })));
      addAction(actions, "To form"_s, moveTo("into the form"_s, Function<SafePointer<Container>()>([form]() {
            return(SafePointer<Container>(form));
         })));
      addAction(actions, "Into hidden box"_s, moveTo("into the hidden box"_s,
                                                     Function<SafePointer<Container>()>([hidden]() mutable {
            return(SafePointer<Container>(hidden->content()));
         })));
      addAction(actions, "Into disabled box"_s, moveTo("into the disabled box"_s,
                                                       Function<SafePointer<Container>()>([disabled]() mutable {
            return(SafePointer<Container>(disabled->content()));
         })));
      // Time to open the choice's list or start a composition first: a press on a button would close the list.
      addAction(actions, "Swap side in 2 s"_s, Function<void()>([movable, names, target, left, right, note]() mutable {
            const sint picked = target.get();

            note.apply(names[picked] + " will swap sides in 2 s"_s);
            EventQueue::current().invokeLater(Function<void()>([movable, names, picked, left, right, note]() mutable {
               const SafePointer<Component> child = movable[picked];
               SafePointer<Container>       into  = child->parent().getPointer() == left->content().getPointer() ?
                                                    SafePointer<Container>(right->content()) :
                                                    SafePointer<Container>(left->content());

               try {
                  into->moveChild(child, into->childCount());
                  note.apply(names[picked] + " swapped sides"_s);
               } catch (const Throwable& refused) {
                  note.apply(names[picked] + " not moved: "_s + refused.getMessage());
               }
            }), Duration::ofSeconds(2_sl));
         }));
      addAction(actions, "Remove + add to right"_s, Function<void()>([movable, names, target, right, note]() mutable {
            const SafePointer<Component> child = movable[target.get()];
            SafePointer<Container>       at    = child->parent();

            (void)at->removeChild(child);
            right->content()->addChild(child);
            note.apply(names[target.get()] + " removed and added (the old way)"_s);
         }));
      addAction(actions, "Show hidden box"_s, Function<void()>([hidden, note]() mutable {
            hidden->setVisible(!hidden->isVisible());
            note.apply(hidden->isVisible() ? "hidden box shown"_s : "hidden box hidden"_s);
         }));
      addAction(actions, "Change model"_s, Function<void()>([name, note]() mutable {
            Property<String> source = name;

            source.set(source.get().equals("Ada"_s) ? "Grace"_s : "Ada"_s);
            note.apply("model set to "_s + source.get());
         }));
      addAction(actions, "Reset"_s, reset);
      reset.apply();

      page->setLayoutParameters(page->layoutParameters().withMargin(Insets(16.0_sd)));
      page->addChild(explanation("Click a control to pick it, then move it: the keyboard stays in it. Press Swap side "
                                 "in 2 s, then open the choice's list or start typing before it moves, or move a "
                                 "control into the hidden or disabled box to see the focus leave."_s));
      page->addChild(SafePointer<Component>(boxes));
      page->addChild(SafePointer<Component>(model));
      page->addChild(SafePointer<Component>(actions));
      page->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(page));
      shell->setCentredBounds(1040.0_sd, 680.0_sd);
      shell->open();
   }

private:
   /** @brief A button that does @p action without taking the keyboard from the control being moved. */
   static void addAction(SafePointer<WrapLayout> actions, const String& caption, Function<void()> action) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      button->setRequestFocusEnabled(false);
      (void)button->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                        [action](SafePointer<Event>) mutable {
            action.apply();
         }));
      actions->addChild(SafePointer<Component>(button));
   }

   static SafePointer<Component> explanation(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      label->setOverflow(Label::Overflow::WRAP);
      return(SafePointer<Component>(label));
   }
};
} // namespace com::example::ui::layout

SRISHTI_UI_MAIN(com::example::ui::layout::ContainerMovePlayground)
