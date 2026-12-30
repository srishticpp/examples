// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a table whose columns can be sorted, sized, dragged, and edited.
//
// A TableView reads its values from a TableModel and never writes to it, so
// sorting reorders what is shown rather than what is held: a row snapshot
// still carries the index the model knows the row by, and modelRowAt() says
// which model row is being shown where. A column keeps the width it is given
// and the rest share what is left, whether the width came from a caller or
// from a drag on the column's edge. Values sort as numbers when they read as
// numbers, as text when they do not, and however a comparator of the column's
// own says to. A column marked editable opens an editor over the cell that
// was pressed twice -- or over the selected row on F2 -- and what the reader
// types goes to the model only if the model will take it.
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Objects.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/example/ui/controls/ModuleModel.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief A table whose columns can be sorted, sized, dragged, and edited. */
class TableColumnsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Tables"_s);

      shell->setSubtitle("Sorting that leaves the model alone, and columns that "
                         "keep the width they are given"_s);

      SafePointer<ModuleModel>        model = SafePointer<ModuleModel>::create();
      SafePointer<TableView<String> > table = SafePointer<TableView<String> >::create(
         SafePointer<TableModel<String> >(model));
      SafePointer<Label> state = note(String::EMPTY);
      // A line of its own, because what was saved outlives the answer to
      // what is selected: the two would otherwise overwrite each other.
      SafePointer<Label> saved = note(String::EMPTY);
      // The line under the table follows the pointer and the keyboard,
      // which is what makes a block of picked cells legible while it is
      // still being drawn out. Held weakly: the table holds the listener.
      WeakPointer<TableView<String> > watched =
         WeakPointer<TableView<String> >::tryFromSharedObject(table.get());

      (void)table->addEventListener(EventType::POINTER_UP,
                                    Function<void(SafePointer<Event>)>([watched, state](SafePointer<Event>) mutable {
            SafePointer<TableView<String> > held = watched.lock();

            if (held) {
               describe(held, state);
            }
         }));
      (void)table->addEventListener(EventType::KEY_UP,
                                    Function<void(SafePointer<Event>)>([watched, state](SafePointer<Event>) mutable {
            SafePointer<TableView<String> > held = watched.lock();

            if (held) {
               describe(held, state);
            }
         }));

      // Columns declared rather than taken from the model: the model says
      // what the values are, and these say how they are shown -- what the
      // heading reads, how wide the column may be, which way its text
      // sits, and whether it may be sorted or resized at all.
      TableColumn module(0_si, "Module"_s);
      TableColumn tests(1_si, "Tests"_s);
      TableColumn health(2_si, "State"_s);
      TableColumn ran(3_si, "Last run"_s);
      TableColumn owner(4_si, "Owner"_s);

      module.setMinimumWidth(120.0_sd);
      // Numbers read down their right-hand edge, where the digits line up
      // and the magnitudes can be compared at a glance.
      tests.setAlignment(LayoutParameters::Alignment::END);
      tests.setWidth(90.0_sd);
      tests.setMaximumWidth(140.0_sd);
      health.setAlignment(LayoutParameters::Alignment::CENTER);
      // A date is the same width in every row, so there is nothing to
      // gain by dragging this one and something to lose. It does say how
      // narrow it may go: a date column too narrow to show a date is worth
      // nothing to anybody, and past that the table scrolls sideways
      // rather than crushing it.
      ran.setResizable(false);
      ran.setMinimumWidth(110.0_sd);
      owner.setMinimumWidth(80.0_sd);
      health.setMinimumWidth(70.0_sd);
      // Sorting by owner would say nothing this table is for.
      owner.setSortable(false);
      TableColumn shipped(5_si, "Shipped"_s);
      TableColumn coverage(6_si, "Coverage"_s);

      // Drawn rather than spelled, and painted rather than built: a
      // thousand rows of these cost a thousand marks and no controls.
      shipped.setKind(TableCellKind::CHECK);
      shipped.setWidth(80.0_sd);
      coverage.setKind(TableCellKind::PROGRESS);
      coverage.setMinimumWidth(90.0_sd);
      table->addColumn(module);
      table->addColumn(tests);
      table->addColumn(health);
      table->addColumn(ran);
      table->addColumn(owner);
      table->addColumn(shipped);
      table->addColumn(coverage);

      // One editable column, and the handler that says whether a value was
      // taken: answering false leaves the cell showing what it always had.
      // Several rows at once, so Cmd+A and a shift-range have something to
      // do -- and so the copy menu has more than one row to copy.
      table->rowList()->setSelectionMode(SelectionMode::MULTIPLE);
      for (sint column = 0_si; column <= 5_si; ++column) {
         // Shipped among them: a column of ticks is turned over by
         // pressing one, and being editable is what lets it be.
         table->setColumnEditable(column, true);
      }
      table->setCellCommitHandler(Function<sbool(sint, sint, String)>(
                                     [model, table](sint row, sint column, String text) mutable {
            const sbool taken = model->set(row, column, text);

            if (!taken) {
               // Only a refusal is worth a word: a value taken shows itself.
               SafePointer<Toast> said = SafePointer<Toast>::create(
                  column == 5_si ? "That tick was refused"_s :
                  column == 4_si ? "An owner cannot be nothing"_s :
                  column == 1_si ? "Tests is a whole number"_s :
                  column == 2_si ? "State is failing, flaky, slow or green"_s :
                  "That value was refused"_s,
                  MessageType::WARNING);

               said->show(Application::windowContaining(SafePointer<Component>(table)));
            }
            return(taken);
         }));

      // What a state is worth saying in colour: a failing module is not a
      // row to be scanned past, and the table can say so without the
      // model knowing anything about colours.
      {
         WeakPointer<TableView<String> > tinted(table);

         table->setCellBackgroundProvider(Function<Color(sint, sint)>(
                                             [tinted](sint row, sint column) mutable {
               SafePointer<TableView<String> > held = tinted.lock();

               if (!held || column != 2_si || held->isGroupRow(row)) {
                  return(Color::of(0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd));
               }
               const String state = held->cellText(row, column);

               return(state.equals("failing"_s) ? Color::of(0.55_sd, 0.13_sd, 0.13_sd, 0.55_sd) :
                      state.equals("flaky"_s) ? Color::of(0.6_sd, 0.45_sd, 0.1_sd, 0.45_sd) :
                      Color::of(0.0_sd, 0.0_sd, 0.0_sd, 0.0_sd));
            }));
      }
      // Coverage as a portion rather than a number nobody reads as one.
      table->setColumnFormatter(6_si, Function<String(String)>([](String held) {
            const sdouble part = Double::parseDoubleOrDefault(held, -1.0_sd);

            return(part < 0.0_sd ? held :
                   String::valueOf(static_cast<sint>(part * 100.0_sd + 0.5_sd)) + "%"_s);
         }));

      // Rows the reader asks for, and rows they ask to be rid of: the
      // table asks, and the model is what actually changes.
      table->setRowInsertHandler(Function<sbool(sint)>([model](sint at) mutable {
            return(model->insert(at));
         }));
      table->setRowRemoveHandler(Function<sbool(sint)>([model](sint at) mutable {
            return(model->remove(at));
         }));

      // A table shows an order and does not own one: a carried row is a
      // request, and the model is what actually moves the record.
      table->setRowMoveHandler(Function<sbool(sint, sint)>(
                                  [model](sint from, sint before) mutable {
            return(model->move(from, before));
         }));

      // Where an application saves an edit onwards. The handler above
      // decides whether the value may be taken at all; this is told what
      // actually changed, in the model's own row and column numbers,
      // which is what a store on the other side is keyed by.
      table->setCellChangeListener(Function<void(sint, sint, String, String)>(
                                      [saved, state, watched](sint row, sint column,
                                                              String before, String after) mutable {
            SafePointer<TableView<String> > held = watched.lock();

            if (held) {
               // A paste changes what is picked out as well as what is in it.
               describe(held, state);
            }
            saved->setText(String::format("Saved: row {}, column {}, {} is now {}"_s, row, column, before, after));
         }));

      // Sorted the way the column means rather than the way it reads: the
      // states are words, and their order is how bad they are.
      table->setColumnComparator(2_si, Function<sint(String, String)>(
                                    [](String left, String right) {
            return(severityOf(left) - severityOf(right));
         }));
      table->setColumnWidth(0_si, 180.0_sd);
      table->setLayoutParameters(table->layoutParameters().withGrow(1.0_sd));

      // Sorting and selection both report themselves, so the line under the
      // table says what the table is showing without being asked.
      (void)table->addEventListener(EventType::ACTION,
                                    Function<void(SafePointer<Event>)>([table, state](SafePointer<Event>) mutable {
            describe(table, state);
         }));
      auto onRowSelection = Function<void(SafePointer<Event>)>([table, state](SafePointer<Event>) mutable {
            describe(table, state);
         });

      (void)table->rowList()->addEventListener(EventType::SELECTION_CHANGED, onRowSelection);

      SafePointer<Column> body = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(note("Press a heading to sort by it, and again to turn the "
                          "sort around. Hold Shift to sort inside that sort: the "
                          "numbers beside the arrows say which column was asked "
                          "first. Turn Headings sort off and a heading press picks "
                          "its column instead, as in a sheet; the heading's menu "
                          "picks a column either way. Drag the line between two "
                          "headings to resize the column on its left, and turn on "
                          "the filter row to type what each column must hold."_s));
      body->addChild(note("Press the second button on a cell to copy it, its row, "
                          "its column, or the whole table -- with or without its "
                          "headings. Picking cells, hold Shift to stretch a block "
                          "and the Command key on a Mac (Control elsewhere) to add "
                          "one: on a Mac, Control with a press is the second "
                          "button."_s));
      // What the columns were declared with, said out loud: a table that
      // refuses a drag or stops one short is indistinguishable from a
      // broken one unless it says which of them it is doing.
      body->addChild(note("These columns are declared: Tests is right-aligned, "
                          "starts at 90 and will not pass 140; State is centred; "
                          "Last run refuses to be resized and will not go below "
                          "110; Owner refuses to be sorted; Module will not go "
                          "below 120. Narrow the window past what they all need "
                          "and the table scrolls sideways. Carry a heading "
                          "sideways to put its column somewhere else."_s));
      body->addChild(note("Press an owner twice -- or select a row and press F2 "
                          "-- to edit it. An empty owner is refused."_s));
      body->addChild(note("Drag the lower edge of a row number to give the row "
                          "its height; hold Shift to give it to every row; press "
                          "the edge twice to take it back."_s));
      body->addChild(note("Cmd+F looks through the cells and can write over what "
                          "it finds; Cmd+X takes what is picked away."_s));
      body->addChild(note("Press a tick to turn it over. Cmd+Z puts back the last "
                          "thing written -- a cell, a block emptied by Delete, a "
                          "whole paste -- and Cmd+Shift+Z writes it again."_s));
      body->addChild(controls(table, state));
      body->addChild(SafePointer<Component>(table));
      body->addChild(SafePointer<Component>(state));
      body->addChild(SafePointer<Component>(saved));
      describe(table, state);
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("The model keeps its own order; the table shows another"_s);
      shell->setCentredBounds(900.0_sd, 640.0_sd);
      shell->open();
   }

private:
   /** @brief Everything the table can be told to do without a gesture. */
   static SafePointer<Component> controls(SafePointer<TableView<String> > table,
                                          SafePointer<Label> state) {
      // Wrapping rather than a row: there are more switches than a narrow
      // window has room for on one line, and a control past the edge is a
      // control nobody can reach.
      SafePointer<WrapLayout> row = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);

      row->addChild(button("Sort by tests"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            value->sortByColumn(1_si, true);
         })));
      row->addChild(button("Sort by state"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            value->sortByColumn(2_si, true);
         })));
      row->addChild(button("Turn it around"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            // Nothing to turn around while nothing is sorted.
            if (value->sortColumn() >= 0_si) {
               value->sortByColumn(value->sortColumn(), !value->isSortAscending());
            }
         })));
      row->addChild(button("Clear the sort"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            value->clearSort();
         })));
      row->addChild(button("Share the widths"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            value->clearColumnWidths();
         })));

      // The three ways a table can have nothing to show, which look the same
      // to a reader unless the table says which of them it is.
      row->addChild(button("Loading"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            value->setStatus(TableStatus::LOADING, "Fetching the catalog..."_s);
         })));
      row->addChild(button("Failed"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            value->setStatus(TableStatus::ERROR, "The catalog refused the request"_s);
         })));
      row->addChild(button("Ready"_s, table, state,
                           Function<void(SafePointer<TableView<String> >)>(
                              [](SafePointer<TableView<String> > value) mutable {
            value->setStatus(TableStatus::READY, String::EMPTY);
         })));

      SafePointer<Switch> frozen = SafePointer<Switch>::create("Freeze module"_s);

      (void)frozen->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([table, frozen](SafePointer<Event>) mutable {
            // The column that says which row this is, kept in front of the
            // reader while the columns being compared go past it.
            table->setFrozenColumnCount(frozen->isSelected() ? 1_si : 0_si);
         }));
      row->addChild(frozen);

      SafePointer<Switch> numbered = SafePointer<Switch>::create("Row numbers"_s);

      // A press picks a cell, as in a sheet, and a row number picks its row. A
      // heading sorts while Headings sort is on and picks its column while it
      // is off; its menu picks the column either way. The numbers down the leading edge are also the handle
      // a row is moved by: press one to pick the row, drag it to move it.
      numbered->setSelected(true);
      auto onNumbered = Function<void(SafePointer<Event>)>([table, numbered](SafePointer<Event>) mutable {
            table->setRowNumbersShown(numbered->isSelected());
         });

      (void)numbered->addEventListener(EventType::ACTION, onNumbered);
      row->addChild(numbered);

      SafePointer<Switch> held = SafePointer<Switch>::create("Freeze 2 rows"_s);

      (void)held->addEventListener(EventType::ACTION,
                                   Function<void(SafePointer<Event>)>([table, held](SafePointer<Event>) mutable {
            // The first two shown rows held under the headings while the rest
            // scroll. The row-number menu -- second button, or the chevron on a
            // number -- freezes to any row and lets them go again.
            table->setFrozenRowCount(held->isSelected() ? 2_si : 0_si);
         }));
      row->addChild(held);

      SafePointer<Switch> folded = SafePointer<Switch>::create("Fold by state"_s);

      auto onFolded = Function<void(SafePointer<Event>)>([table, state, folded](SafePointer<Event>) mutable {
            // The rows that share a state gathered under one heading that names
            // it and counts them, which is how a long table is read by group.
            table->setGroupColumn(folded->isSelected() ? 2_si : -1_si);
            describe(table, state);
         });

      (void)folded->addEventListener(EventType::ACTION, onFolded);
      row->addChild(folded);

      SafePointer<Switch> filters = SafePointer<Switch>::create("Filter row"_s);

      (void)filters->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>([table, filters](SafePointer<Event>) mutable {
            table->setFilterRowShown(filters->isSelected());
         }));
      row->addChild(filters);

      SafePointer<Switch> striped = SafePointer<Switch>::create("Stripes"_s);

      (void)striped->addEventListener(EventType::ACTION,
                                      Function<void(SafePointer<Event>)>([table, striped](SafePointer<Event>) mutable {
            table->setAlternatingRowsShown(striped->isSelected());
         }));
      row->addChild(striped);

      SafePointer<Switch> sortable = SafePointer<Switch>::create("Headings sort"_s);

      sortable->setSelected(true);
      auto onSortable = Function<void(SafePointer<Event>)>([table, sortable](SafePointer<Event>) mutable {
            table->setSortable(sortable->isSelected());
         });

      (void)sortable->addEventListener(EventType::ACTION, onSortable);
      row->addChild(SafePointer<Component>(sortable));

      SafePointer<Switch> resizable = SafePointer<Switch>::create("Columns resize"_s);

      resizable->setSelected(true);
      auto onResizable = Function<void(SafePointer<Event>)>([table, resizable](SafePointer<Event>) mutable {
            table->setColumnResizable(resizable->isSelected());
         });

      (void)resizable->addEventListener(EventType::ACTION, onResizable);
      row->addChild(SafePointer<Component>(resizable));

      SafePointer<Switch> editable = SafePointer<Switch>::create("Editable"_s);

      // The whole table's say over its columns' marks: off, nothing opens and
      // nothing is taken by typing, Delete or a paste.
      editable->setSelected(true);
      auto onEditable = Function<void(SafePointer<Event>)>([table, editable](SafePointer<Event>) mutable {
            table->setEditable(editable->isSelected());
         });

      (void)editable->addEventListener(EventType::ACTION, onEditable);
      row->addChild(SafePointer<Component>(editable));

      SafePointer<Switch> rowsResize = SafePointer<Switch>::create("Rows resize"_s);

      rowsResize->setSelected(true);
      auto onRowsResize = Function<void(SafePointer<Event>)>([table, rowsResize](SafePointer<Event>) mutable {
            table->setRowResizable(rowsResize->isSelected());
         });

      (void)rowsResize->addEventListener(EventType::ACTION, onRowsResize);
      row->addChild(SafePointer<Component>(rowsResize));

      SafePointer<Switch> moveRows = SafePointer<Switch>::create("Move rows"_s);

      moveRows->setSelected(true);
      auto onMoveRows = Function<void(SafePointer<Event>)>([table, moveRows](SafePointer<Event>) mutable {
            table->setRowMovable(moveRows->isSelected());
         });

      (void)moveRows->addEventListener(EventType::ACTION, onMoveRows);
      row->addChild(SafePointer<Component>(moveRows));

      SafePointer<Switch> moveColumns = SafePointer<Switch>::create("Move columns"_s);

      moveColumns->setSelected(true);
      auto onMoveColumns = Function<void(SafePointer<Event>)>([table, moveColumns](SafePointer<Event>) mutable {
            table->setColumnReorderable(moveColumns->isSelected());
         });

      (void)moveColumns->addEventListener(EventType::ACTION, onMoveColumns);
      row->addChild(SafePointer<Component>(moveColumns));

      SafePointer<Switch> header = SafePointer<Switch>::create("Header"_s);

      header->setSelected(true);
      (void)header->addEventListener(EventType::ACTION,
                                     Function<void(SafePointer<Event>)>([table, header](SafePointer<Event>) mutable {
            table->setHeaderShown(header->isSelected());
         }));
      row->addChild(SafePointer<Component>(header));
      return(SafePointer<Component>(row));
   }

   static SafePointer<Component> button(const String& text,
                                        SafePointer<TableView<String> > table,
                                        SafePointer<Label> state,
                                        Function<void(SafePointer<TableView<String> >)> action) {
      SafePointer<Button> control = SafePointer<Button>::create(text);

      auto onPressed = Function<void(SafePointer<Event>)>([table, state, action](SafePointer<Event>) mutable {
            action.apply(table);
            describe(table, state);
         });

      (void)control->addEventListener(EventType::ACTION, onPressed);
      return(SafePointer<Component>(control));
   }

   /** @brief What the table is showing, in one line. */
   static void describe(SafePointer<TableView<String> > table, SafePointer<Label> state) {
      String said = table->sortColumn() < 0_si ?
                    "Unsorted, in the model's own order"_s :
                    "Sorted by "_s + table->columnName(table->sortColumn()) +
                    String(table->isSortAscending() ? ", ascending" : ", descending");

      if (table->selectionUnit() != TableSelectionUnit::ROW) {
         const sint picked = table->selectedCellCount();

         state->setText(picked <= 0_si ? "Nothing picked out"_s  : String::format(
                           "{}{}, lead at row {}, column {}"_s,
                           picked, String(picked == 1_si ? " cell picked" : " cells picked"),
                           table->leadRow(), table->leadColumn()));
         return;
      }
      const sint selected = table->selectionModel().selectedIndex();

      if (selected >= 0_si && selected < table->rowCount()) {
         // The row shown there, and the row the model knows it by: the two
         // differ as soon as anything is sorted.
         said = String::format(
            "{}. Row {} of the view is row {} of the model."_s,
            said, selected, table->modelRowAt(selected));
      }
      state->setText(said);
   }

   /** @brief Where a state stands, worst first. */
   static sint severityOf(const String& state) {
      for (sint i = 0_si; i < 4_si; ++i) {
         if (state.equals(ModuleModel::states()[i])) {
            return(i);
         }
      }
      return(4_si);
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::TableColumnsDemo)
