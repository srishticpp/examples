// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/FormPane.hpp"

#include "com/example/modelview/StaffTable.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;

namespace {
/** Where @p table shows the model's row @p modelRow -- its position among the table's rows -- or -1 for nowhere. */
sint viewRowOf(const SafePointer<TableView<String> >& table, sint modelRow) {
   for (sint row = 0_si; modelRow >= 0_si && row < table->rowCount(); ++row) {
      if (table->modelRowAt(row) == modelRow) {
         return(row);
      }
   }
   return(-1_si);
}

using Mapper = DataWidgetMapper<String>;

/** Maps @p field to @p column of @p mapper; a field that is @p required may not be left empty. */
void mapField(const SafePointer<Mapper>& mapper, sint column, const SafePointer<TextField>& field, sbool required,
              const String& missing) {
   const WeakPointer<TextField> held(field);   // weakly: the mapper must not keep the form alive
   SafePointer<Mapper>          target = mapper;

   target->addMapping(column, SafePointer<Component>(field),
                      Function<void(String)>([held](String value) {
            SafePointer<TextField> shown = held.lock();

            if (shown) {
               shown->setText(value);
            }
         }),
                      Function<Result<String, String>()>([held, required, missing]() {
            SafePointer<TextField> shown = held.lock();
            const String text            = shown ? shown->text().trim() : String::EMPTY;

            return(required && text.isEmpty() ? Result<String, String>::failure(missing) :
                   Result<String, String>::success(text));
         }));
}
} // namespace

SafePointer<Component> FormPane::make(EventLog log) {
   SafePointer<StaffTable>         staff = SafePointer<StaffTable>::create();
   SafePointer<TableView<String> > table = SafePointer<TableView<String> >::create(
      SafePointer<TableModel<String> >(staff));

   table->addColumn(TableColumn(0_si, "Name"_s));
   table->addColumn(TableColumn(1_si, "Team"_s));
   table->addColumn(TableColumn(2_si, "Role"_s));
   table->setSelectionUnit(TableSelectionUnit::ROW);
   (void)staff->addModelListener(Function<void(TableModelEvent<String>)>(
                                    [log](TableModelEvent<String> change) mutable {
         log.note("Form"_s, change.toString());
      }));

   SafePointer<TextField> name   = SafePointer<TextField>::create(String::EMPTY);
   SafePointer<TextField> team   = SafePointer<TextField>::create(String::EMPTY);
   SafePointer<TextField> role   = SafePointer<TextField>::create(String::EMPTY);
   SafePointer<Mapper>    mapper = Mapper::of(SafePointer<TableModel<String> >(staff));

   mapper->setCommitHandler(Function<sbool(sint, sint, String)>([staff](sint row, sint column, String value) mutable {
         return(staff->put(row, column, value));
      }));
   mapField(mapper, 0_si, name, true, "A name is needed"_s);
   mapField(mapper, 1_si, team, true, "A team is needed"_s);
   mapField(mapper, 2_si, role, false, String::EMPTY);

   SafePointer<Label>       where  = SafePointer<Label>::create(String::EMPTY);
   SafePointer<Label>       status = SafePointer<Label>::create(String::EMPTY);
   const WeakPointer<Label> whereHeld(where);
   const WeakPointer<Label> statusHeld(status);
   const WeakPointer<TableView<String> > tableHeld(table);
   const WeakPointer<Mapper>             mapperHeld(mapper);

   where->setSecondary(true);
   // The record the form is on is said beside the buttons and picked out in the table.
   mapper->setCurrentIndexListener(Function<void(sint)>([whereHeld, tableHeld, mapperHeld, statusHeld](sint row) {
         SafePointer<Label>              label  = whereHeld.lock();
         SafePointer<TableView<String> > shown  = tableHeld.lock();
         SafePointer<Mapper>             self   = mapperHeld.lock();
         SafePointer<Label>              errors = statusHeld.lock();

         if (label && self) {
            label->setText(row < 0_si ? "No record"_s :
                           String::format("Record {} of {}"_s, row + 1_si, self->model()->rowCount()));
         }
         // The form counts the model's rows and the table its own, which a sort puts in another order: the
         // record is picked out where the table shows it.
         const sint at = shown ? viewRowOf(shown, row) : -1_si;

         if (at >= 0_si) {
            shown->selectRow(at);
         }
         if (errors) {
            errors->setText(String::EMPTY);
         }
      }));
   // And the other way: a row picked in the table is the record in the form. Where the form may not leave its
   // record -- a field it cannot write -- the table is put back on the row the form still shows.
   (void)table->rowList()->addEventListener(EventType::SELECTION_CHANGED, Function<void(SafePointer<Event>)>(
                                               [tableHeld, mapperHeld](SafePointer<Event>) {
         SafePointer<TableView<String> > shown = tableHeld.lock();
         SafePointer<Mapper>             self  = mapperHeld.lock();
         const sint seen = shown ? shown->rowList()->selectionModel().selectedIndex() : -1_si;
         // The row as the model counts it: a sorted table shows its rows in another order.
         const sint picked = seen >= 0_si ? shown->modelRowAt(seen) : -1_si;

         if (!self || picked < 0_si || picked == self->currentIndex()) {
            return;
         }
         if (!self->setCurrentIndex(picked) && self->currentIndex() >= 0_si) {
            const sint back = viewRowOf(shown, self->currentIndex());

            if (back >= 0_si) {
               shown->selectRow(back);
            }
         }
      }));
   mapper->setErrorListener(Function<void(Array<String>)>([statusHeld](Array<String> errors) {
         SafePointer<Label> label = statusHeld.lock();
         StringBuilder said;

         for (sint i = 0_si; i < errors.length(); ++i) {
            said.append(i > 0_si ? "  "_s : String::EMPTY).append(errors[i]).append('.');
         }
         if (label) {
            label->setText(said.toString());
         }
      }));

   SafePointer<Button>         previous = SafePointer<Button>::create("Previous"_s);
   SafePointer<Button>         next     = SafePointer<Button>::create("Next"_s);
   SafePointer<Button>         submit   = SafePointer<Button>::create("Submit"_s);
   SafePointer<Button>         revert   = SafePointer<Button>::create("Revert"_s);
   SafePointer<CheckBox>       asIGo    = SafePointer<CheckBox>::create("Write as I go"_s);
   const WeakPointer<CheckBox> asIGoHeld(asIGo);

   asIGo->setSelected(true);
   (void)previous->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                       [mapper](SafePointer<Event>) mutable {
         (void)mapper->toPrevious();
      }));
   (void)next->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                   [mapper](SafePointer<Event>) mutable {
         (void)mapper->toNext();
      }));
   (void)submit->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                     [mapper, statusHeld](SafePointer<Event>) mutable {
         SafePointer<Label> label = statusHeld.lock();

         if (mapper->submit() && label) {
            label->setText("Written."_s);
         }
      }));
   (void)revert->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                     [mapper, statusHeld](SafePointer<Event>) mutable {
         SafePointer<Label> label = statusHeld.lock();

         mapper->revert();
         if (label) {
            label->setText("Put back as the table has it."_s);
         }
      }));
   (void)asIGo->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                    [mapper, asIGoHeld](SafePointer<Event>) mutable {
         SafePointer<CheckBox> box = asIGoHeld.lock();

         if (box) {
            mapper->setSubmitPolicy(box->isSelected() ? Mapper::SubmitPolicy::AUTO : Mapper::SubmitPolicy::MANUAL);
         }
      }));

   SafePointer<FormLayout> fields = SafePointer<FormLayout>::create();

   fields->addRow("Name"_s, SafePointer<Component>(name));
   fields->addRow("Team"_s, SafePointer<Component>(team));
   fields->addRow("Role"_s, SafePointer<Component>(role));
   SafePointer<WrapLayout> moves = SafePointer<WrapLayout>::create(8.0_sd, 6.0_sd);

   moves->addChild(SafePointer<Component>(previous));
   moves->addChild(SafePointer<Component>(next));
   moves->addChild(SafePointer<Component>(where));
   SafePointer<WrapLayout> writes = SafePointer<WrapLayout>::create(8.0_sd, 6.0_sd);

   writes->addChild(SafePointer<Component>(submit));
   writes->addChild(SafePointer<Component>(revert));
   writes->addChild(SafePointer<Component>(asIGo));
   SafePointer<Label> hint = SafePointer<Label>::create(
      "Change a field and leave it: the table has the value. An empty name is refused."_s);
   SafePointer<Label> hintManual = SafePointer<Label>::create(
      "With \"Write as I go\" off, nothing is written until Submit."_s);

   hint->setSecondary(true);
   hintManual->setSecondary(true);
   SafePointer<Card> form = SafePointer<Card>::create();

   form->setTitle("One record"_s);
   form->body()->addChild(SafePointer<Component>(moves));
   form->body()->addChild(SafePointer<Component>(fields));
   form->body()->addChild(SafePointer<Component>(writes));
   form->body()->addChild(SafePointer<Component>(status));
   form->body()->addChild(SafePointer<Component>(hint));
   form->body()->addChild(SafePointer<Component>(hintManual));
   // The card keeps the mapper for as long as it lives: held by a listener on the card itself, it would be
   // gone with this function, and the form would map nothing.
   (void)form->addEventListener(EventType::POINTER_ENTER, Function<void(SafePointer<Event>)>(
                                   [mapper](SafePointer<Event>) {
         (void)mapper;
      }));
   table->setLayoutParameters(table->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   form->setLayoutParameters(form->layoutParameters().withMargin(Insets(8.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

   pane->addChild(SafePointer<Component>(form));
   pane->addChild(SafePointer<Component>(table));
   (void)mapper->toFirst();
   return(SafePointer<Component>(pane));
}
} // namespace com::example::modelview
