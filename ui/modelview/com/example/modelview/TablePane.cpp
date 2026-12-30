// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/TablePane.hpp"

#include "com/example/modelview/SampleStaff.hpp"
#include "com/example/modelview/StaffTable.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;

SafePointer<Component> TablePane::make(EventLog log) {
   SafePointer<StaffTable>         staff = SafePointer<StaffTable>::create();
   SafePointer<TableView<String> > table = SafePointer<TableView<String> >::create(
      SafePointer<TableModel<String> >(staff));
   TableColumn progress(3_si, "Progress"_s);
   TableColumn onsite(4_si, "On site"_s);

   progress.setKind(TableCellKind::PROGRESS);
   onsite.setKind(TableCellKind::CHECK);
   table->addColumn(TableColumn(0_si, "Name"_s));
   table->addColumn(TableColumn(1_si, "Team"_s));
   table->addColumn(TableColumn(2_si, "Role"_s));
   table->addColumn(progress);
   table->addColumn(onsite);
   table->setColumnWidth(0_si, 180.0_sd);
   table->setColumnWidth(1_si, 70.0_sd);
   // The team as its mark, and picked from the three when edited: what a painter and an editor of the
   // application's choosing are for.
   table->setColumnPainter(1_si, SafePointer<TableCellPainter<String> >(
                              SafePointer<IconCellPainter<String> >::create(Function<icon::Icon(String)>(
                                                                               [](String team) {
         return(SampleStaff::personIcon(team));
      }))));
   table->setColumnEditor(1_si, SafePointer<TableCellEditor<String> >(
                             SafePointer<ChoiceCellEditor<String> >::create(SafePointer<ListModel<String> >(
                                                                               SafePointer<StringListModel>::create(
                                                                                  SampleStaff::teams())))));
   for (sint column = 0_si; column < 5_si; ++column) {
      table->setColumnEditable(column, true);
   }
   table->setCellCommitHandler(Function<sbool(sint, sint, String)>(
                                  [staff](sint row, sint column, String value) mutable {
         return(staff->put(row, column, value));
      }));
   table->setRowMoveHandler(Function<sbool(sint, sint)>([staff](sint from, sint before) mutable {
         return(staff->move(from, before));
      }));
   table->setSelectionUnit(TableSelectionUnit::ROW);
   (void)staff->addModelListener(Function<void(TableModelEvent<String>)>(
                                    [log](TableModelEvent<String> change) mutable {
         log.note("Table"_s, change.toString());
      }));

   SafePointer<Button> undo = SafePointer<Button>::create("Undo"_s);
   SafePointer<Button> redo = SafePointer<Button>::create("Redo"_s);

   (void)undo->addEventListener(EventType::ACTION,
                                Function<void(SafePointer<Event>)>([table](SafePointer<Event>) mutable {
         (void)table->undo();
      }));
   (void)redo->addEventListener(EventType::ACTION,
                                Function<void(SafePointer<Event>)>([table](SafePointer<Event>) mutable {
         (void)table->redo();
      }));
   SafePointer<Label> hint = SafePointer<Label>::create(
      "Double-click or F2 to edit -- Team offers a list -- press a tick to turn it over, carry rows to reorder."_s);

   hint->setSecondary(true);
   hint->setLayoutParameters(hint->layoutParameters().withGrow(1.0_sd));
   SafePointer<Row> tools = SafePointer<Row>::create(8.0_sd);

   tools->addChild(SafePointer<Component>(undo));
   tools->addChild(SafePointer<Component>(redo));
   tools->addChild(SafePointer<Component>(hint));
   table->setLayoutParameters(table->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   // A little room under the tab strip, so the pane's first row does not sit against it.
   tools->setLayoutParameters(tools->layoutParameters().withMargin(Insets(8.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

   pane->addChild(SafePointer<Component>(tools));
   pane->addChild(SafePointer<Component>(table));
   return(SafePointer<Component>(pane));
}
} // namespace com::example::modelview
