// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Tables and trees: merged cells, a block of tree cells, a rubber band.
#include "com/example/completeness/TablesPane.hpp"
#include "com/example/completeness/PaneSupport.hpp"

#include "com/example/completeness/SideOrBelow.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::completeness {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::chart;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::state;

SafePointer<Component> TablesPane::make(PlaygroundLog log) {
   // A timetable whose free periods and double lessons are merged cells.
   SafePointer<StandardItemModel> week = SafePointer<StandardItemModel>::create();

   week->setHeaderLabels(Array<String>::of("Period"_s, "Mon"_s, "Tue"_s, "Wed"_s, "Thu"_s));
   week->appendRow(Array<StandardItem>::of(StandardItem("9:00"_s), StandardItem("Maths"_s), StandardItem("Art"_s),
                                           StandardItem("Maths"_s), StandardItem("Free"_s)));
   week->appendRow(Array<StandardItem>::of(StandardItem("10:00"_s), StandardItem("Maths"_s), StandardItem("Art"_s),
                                           StandardItem("Physics"_s), StandardItem("Free"_s)));
   week->appendRow(Array<StandardItem>::of(StandardItem("11:00"_s), StandardItem("Lunch"_s), StandardItem(""_s),
                                           StandardItem(""_s), StandardItem(""_s)));
   week->appendRow(Array<StandardItem>::of(StandardItem("12:00"_s), StandardItem("History"_s),
                                           StandardItem("Music"_s), StandardItem("Chemistry"_s),
                                           StandardItem("Sport"_s)));
   SafePointer<TableView<StandardItem> > table = SafePointer<TableView<StandardItem> >::create(week->tableModel());

   table->setSpan(0_si, 1_si, 2_si, 1_si);   // a double Maths lesson on Monday
   table->setSpan(0_si, 2_si, 2_si, 1_si);   // and double Art on Tuesday
   table->setSpan(0_si, 4_si, 2_si, 1_si);   // Thursday morning free
   table->setSpan(2_si, 1_si, 1_si, 4_si);   // lunch across the week
   table->setCellSelectionListener(Function<void()>([table, log]() mutable {
         log.note(String::format("Table: lead cell row {} column {}"_s, table->leadRow(), table->leadColumn()));
      }));
   SafePointer<CheckBox> merged = SafePointer<CheckBox>::create("Merged cells"_s);

   merged->setSelected(true);
   auto onMerged = Function<void()>([merged, table, log]() mutable {
         if (merged->isSelected()) {
            table->setSpan(0_si, 1_si, 2_si, 1_si);
            table->setSpan(0_si, 2_si, 2_si, 1_si);
            table->setSpan(0_si, 4_si, 2_si, 1_si);
            table->setSpan(2_si, 1_si, 1_si, 4_si);
         } else {
            table->clearSpans();
         }
         log.note(merged->isSelected() ? "Cells merged"_s : "Every cell its own"_s);
      });

   (void)merged->addEventListener(EventType::VALUE_CHANGED, PaneSupport::onEvent(onMerged));

   // A tree with columns, whose keyboard has a current cell and stretches a block of cells with Shift.
   SafePointer<DefaultTreeModel<String> > files = PaneSupport::project();
   SafePointer<TreeView<String> >         tree  =
      SafePointer<TreeView<String> >::create(SafePointer<TreeModel<String> >(files));
   TreeColumn<String> name("Name"_s);
   TreeColumn<String> length("Length"_s, Function<String(String)>([](String item) {
                                                                  return(String::valueOf(item.length()));
         }));
   TreeColumn<String> kind("Kind"_s, Function<String(String)>([files](String item) {
                                                              return(files->isLeaf(item) ? "file"_s : "folder"_s);
         }));

   name.setWidth(170.0_sd);

   tree->setColumns(Array<TreeColumn<String> >::of(name, length, kind));
   tree->setCellNavigation(true);
   tree->expandAll(0_si);
   tree->setCellSelectionListener(Function<void()>([tree, log]() mutable {
         log.note(String::format("Tree: {} cells chosen (Ctrl+C copies them)"_s, tree->selectedCellCount()));
      }));

   // A list that draws a rubber band: drag across it.
   SafePointer<DefaultListModel<String> > fruit = SafePointer<DefaultListModel<String> >::create();

   for (const String& one : Array<String>::of("apple"_s, "banana"_s, "cherry"_s, "date"_s, "elderberry"_s, "fig"_s,
                                              "grape"_s, "honeydew"_s, "kiwi"_s, "lemon"_s, "mango"_s, "nectarine"_s)) {
      fruit->add(one);
   }
   SafePointer<ListView<String> > list = SafePointer<ListView<String> >::create(SafePointer<ListModel<String> >(fruit));

   list->selectionModel().setMode(SelectionMode::MULTIPLE);
   list->setRubberBandSelection(true);
   auto onListSelection = Function<void()>([list, log]() mutable {
         log.note(String::format("List: {} chosen"_s, list->selectionModel().selectedIndices().length()));
      });

   (void)list->addEventListener(EventType::SELECTION_CHANGED, PaneSupport::onEvent(onListSelection));

   SafePointer<Card> left = SafePointer<Card>::create();

   left->setTitle("Timetable: merged cells"_s);
   left->body()->addChild(SafePointer<Component>(merged));
   left->body()->addChild(PaneSupport::grown(SafePointer<Component>(table)));
   SafePointer<Card> middle = SafePointer<Card>::create();

   middle->setTitle("Tree: Shift+arrows stretch a block"_s);
   middle->body()->addChild(PaneSupport::grown(SafePointer<Component>(tree)));
   SafePointer<Card> right = SafePointer<Card>::create();

   right->setTitle("List: drag a rubber band"_s);
   right->body()->addChild(PaneSupport::grown(SafePointer<Component>(list)));
   SafePointer<SplitLayout> panes = SafePointer<SplitLayout>::create(Orientation::HORIZONTAL, 8.0_sd);

   panes->setResizable(true);
   panes->addChild(PaneSupport::grown(SafePointer<Component>(left)));
   panes->addChild(PaneSupport::grown(SafePointer<Component>(middle)));
   panes->addChild(PaneSupport::grown(SafePointer<Component>(right)));
   // Side by side where there is room; one above the other on a phone, where three columns were each too narrow
   // to read.
   return(PaneSupport::grown(SafePointer<Component>(SideOrBelow::of(panes, 720.0_sd))));
}
} // namespace com::example::completeness
