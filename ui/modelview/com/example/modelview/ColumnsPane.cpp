// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/ColumnsPane.hpp"

#include "com/example/modelview/RowStep.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::layout;

namespace {
/** One row of the files model: a name, a size, a kind and a note; the size reads from the end edge. */
Array<StandardItem> fileRow(const String& name, const String& size, const String& kind, const String& note) {
   StandardItem kindItem(kind);

   kindItem.setEditable(false);   // what a file is cannot be typed over
   return(Array<StandardItem>::of(StandardItem(name), StandardItem(size), kindItem, StandardItem(note)));
}

/** The files: three folders with files under them, and a licence nobody may rename or carry. */
SafePointer<StandardItemModel> files() {
   SafePointer<StandardItemModel> model = SafePointer<StandardItemModel>::create();
   // Not const: an item reached through a const array is a const handle, and rows are put under these.
   Array<StandardItem> src     = fileRow("src"_s, String::EMPTY, "Folder"_s, "the sources"_s);
   Array<StandardItem> docs    = fileRow("docs"_s, String::EMPTY, "Folder"_s, String::EMPTY);
   Array<StandardItem> tests   = fileRow("tests"_s, String::EMPTY, "Folder"_s, String::EMPTY);
   Array<StandardItem> licence = fileRow("LICENSE"_s, "1 KB"_s, "Text"_s, "not to be renamed or moved"_s);

   model->setHeaderLabels(Array<String>::of("Name"_s, "Size"_s, "Kind"_s, "Note"_s));
   model->appendRow(src);
   model->appendRow(docs);
   model->appendRow(tests);
   model->appendRow(licence);
   src[0_si].appendRow(fileRow("main.cpp"_s, "12 KB"_s, "C++ source"_s, "entry point"_s));
   src[0_si].appendRow(fileRow("util.cpp"_s, "4 KB"_s, "C++ source"_s, String::EMPTY));
   src[0_si].appendRow(fileRow("a-very-long-file-name-that-does-not-fit-its-column.hpp"_s, "128 KB"_s,
                               "C++ header"_s, "ends in an ellipsis"_s));
   docs[0_si].appendRow(fileRow("guide.md"_s, "9 KB"_s, "Markdown"_s, String::EMPTY));
   docs[0_si].appendRow(fileRow("api.md"_s, "31 KB"_s, "Markdown"_s, String::EMPTY));
   tests[0_si].appendRow(fileRow("test_main.cpp"_s, "7 KB"_s, "C++ source"_s, String::EMPTY));
   licence[0_si].setEditable(false);
   licence[0_si].setDragEnabled(false);
   licence[0_si].setDropEnabled(false);
   // What the items allow shows in the tree: a check to turn over, a row that is not picked, a row that is dimmed.
   docs[0_si].setCheckable(true);
   tests[0_si].setCheckable(true);
   tests[0_si].setChecked(true);
   licence[0_si].setSelectable(false);
   StandardItem archived = StandardItem("archive (disabled)"_s);

   archived.setEnabled(false);
   model->appendRow(Array<StandardItem>::of(archived, StandardItem(String::EMPTY), StandardItem("Folder"_s),
                                            StandardItem("answers to nothing"_s)));
   return(model);
}

/** The number a size such as "12 KB" starts with; nothing for a folder. */
sint sizeOf(const StandardItem& row) {
   const StandardItem cell = row.sibling(1_si);
   const String       text = cell.isNull() ? String::EMPTY : cell.text();
   sint size = 0_si;

   for (sint i = 0_si; i < text.length() && text.charAt(i) >= '0' && text.charAt(i) <= '9'; ++i) {
      size = size * 10_si + (text.charAt(i) - '0');
   }
   return(size);
}
} // namespace

SafePointer<Component> ColumnsPane::make(EventLog log) {
   SafePointer<StandardItemModel>       model = files();
   SafePointer<TreeView<StandardItem> > tree  =
      SafePointer<TreeView<StandardItem> >::create(SafePointer<TreeModel<StandardItem> >(model));

   model->showIn(tree);
   tree->setEditable(true);
   tree->setReorderable(true);
   {
      const Array<TreeColumn<StandardItem> > columns = tree->columns();
      TreeColumn<StandardItem> name = columns[0_si];
      TreeColumn<StandardItem> size = columns[1_si];
      TreeColumn<StandardItem> kind = columns[2_si];

      name.setWidth(220.0_sd);
      size.setWidth(80.0_sd);
      size.setAlignment(LayoutParameters::Alignment::END);
      // By the number, not by the text: "9 KB" before "12 KB".
      size.setComparator(Function<sint(StandardItem, StandardItem)>([](StandardItem a, StandardItem b) {
            return(Integer::compare(sizeOf(a), sizeOf(b)));
         }));
      kind.setWidth(110.0_sd);
   }
   tree->expand(0_si);   // src
   (void)model->addModelListener(Function<void(TreeModelEvent<StandardItem>)>(
                                    [log](TreeModelEvent<StandardItem> change) mutable {
         log.note("Columns"_s, change.toString());
      }));
   SafePointer<Label>       sortedBy = SafePointer<Label>::create("In the model's own order"_s);
   const WeakPointer<Label> sortedHeld(sortedBy);
   const WeakPointer<TreeView<StandardItem> > treeHeld(tree);

   sortedBy->setSecondary(true);
   tree->setSortChangeListener(Function<void(sint, sbool)>([sortedHeld, treeHeld, log](sint column,
                                                                                       sbool ascending) mutable {
         SafePointer<Label>                   label = sortedHeld.lock();
         SafePointer<TreeView<StandardItem> > shown = treeHeld.lock();

         if (!label || !shown) {
            return;
         }
         const String said = column < 0_si ? "In the model's own order"_s :
                             String::format("Sorted by {}, {}"_s, shown->columns()[column].title(),
                                            ascending ? "ascending"_s : "descending"_s);

         label->setText(said);
         log.note("Columns"_s, said);
      }));

   SafePointer<CheckBox> cells    = SafePointer<CheckBox>::create("Cell navigation"_s);
   SafePointer<CheckBox> headings = SafePointer<CheckBox>::create("Headings"_s);
   SafePointer<CheckBox> kinds    = SafePointer<CheckBox>::create("Kind column"_s);
   SafePointer<CheckBox> mirrored = SafePointer<CheckBox>::create("Right to left"_s);

   headings->setSelected(true);
   kinds->setSelected(true);
   const WeakPointer<CheckBox> cellsHeld(cells);
   const WeakPointer<CheckBox> headingsHeld(headings);
   const WeakPointer<CheckBox> kindsHeld(kinds);
   const WeakPointer<CheckBox> mirroredHeld(mirrored);

   (void)cells->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                    [tree, cellsHeld](SafePointer<Event>) mutable {
         SafePointer<CheckBox> box = cellsHeld.lock();

         if (box) {
            tree->setCellNavigation(box->isSelected());
         }
      }));
   (void)headings->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                       [tree, headingsHeld](SafePointer<Event>) mutable {
         SafePointer<CheckBox> box = headingsHeld.lock();

         if (box) {
            tree->setHeaderVisible(box->isSelected());
         }
      }));
   (void)kinds->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                    [tree, kindsHeld](SafePointer<Event>) mutable {
         SafePointer<CheckBox> box = kindsHeld.lock();

         if (box && tree->columnCount() > 2_si) {
            TreeColumn<StandardItem> kind = tree->columns()[2_si];

            kind.setVisible(box->isSelected());
         }
      }));
   (void)mirrored->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                       [tree, mirroredHeld](SafePointer<Event>) mutable {
         SafePointer<CheckBox> box = mirroredHeld.lock();

         if (box) {
            tree->setLayoutDirection(box->isSelected() ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::INHERIT);
         }
      }));

   SafePointer<Button> add    = SafePointer<Button>::create("Add file"_s);
   SafePointer<Button> remove = SafePointer<Button>::create("Remove"_s);
   SafePointer<Button> unsort = SafePointer<Button>::create("Clear sort"_s);
   SafePointer<Button> undo   = SafePointer<Button>::create("Undo"_s);
   SafePointer<Button> redo   = SafePointer<Button>::create("Redo"_s);
   SafePointer<Button> reset  = SafePointer<Button>::create("Empty"_s);

   // A new file under the chosen folder, or at the top: numbered, so no two are alike to the eye.
   (void)add->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                  [tree, model](SafePointer<Event>) mutable {
         static sint made = 0_si;
         const Optional<StandardItem> chosen = tree->selectedItem();
         StandardItem parent = chosen.isPresent() && chosen.get().isDropEnabled() ? chosen.get() : model->root();

         const StandardItem kind = parent.equals(model->root()) ? StandardItem(null) : parent.sibling(2_si);
         const sbool folder      = kind.isNull() || kind.text().equals("Folder"_s);

         if (!folder) {
            parent = parent.parent();   // beside a file, not under it
         }
         ++made;   // on a line of its own: the order a call's arguments are worked out in is the compiler's
         const Array<StandardItem> row = fileRow(String::format("new-{}.txt"_s, made),
                                                 String::format("{} KB"_s, made * 3_si), "Text"_s, String::EMPTY);
         const sint at = parent.rowCount();

         parent.appendRow(row);
         // A step of the playground's own, so Undo beside the button takes it back.
         if (tree->undoStack()) {
            tree->undoStack()->record(SafePointer<undo::UndoCommand>(
                                         SafePointer<RowStep>::create(parent, at, row, true)));
         }
      }));
   (void)remove->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                     [tree, model](SafePointer<Event>) mutable {
         const Optional<StandardItem> chosen = tree->selectedItem();

         if (chosen.isPresent() && !chosen.get().equals(model->root())) {
            StandardItem above            = chosen.get().parent();
            const sint at                 = chosen.get().row();
            const Array<StandardItem> row = above.takeRow(at);

            if (tree->undoStack()) {
               tree->undoStack()->record(SafePointer<undo::UndoCommand>(
                                            SafePointer<RowStep>::create(above, at, row, false)));
            }
         }
      }));
   (void)unsort->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                     [tree](SafePointer<Event>) mutable {
         tree->clearSort();
      }));
   (void)undo->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                   [tree](SafePointer<Event>) mutable {
         if (tree->undoStack()) {
            (void)tree->undoStack()->undo();
         }
      }));
   (void)redo->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                   [tree](SafePointer<Event>) mutable {
         if (tree->undoStack()) {
            (void)tree->undoStack()->redo();
         }
      }));
   (void)reset->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                    [model, tree](SafePointer<Event>) mutable {
         model->clear();
         // A new, empty document: no step before it names anything in it any more.
         if (tree->undoStack()) {
            tree->undoStack()->clear();
         }
      }));

   SafePointer<WrapLayout> options = SafePointer<WrapLayout>::create(12.0_sd, 6.0_sd);

   options->addChild(SafePointer<Component>(cells));
   options->addChild(SafePointer<Component>(headings));
   options->addChild(SafePointer<Component>(kinds));
   options->addChild(SafePointer<Component>(mirrored));
   SafePointer<WrapLayout> tools = SafePointer<WrapLayout>::create(8.0_sd, 6.0_sd);

   tools->addChild(SafePointer<Component>(add));
   tools->addChild(SafePointer<Component>(remove));
   tools->addChild(SafePointer<Component>(unsort));
   tools->addChild(SafePointer<Component>(undo));
   tools->addChild(SafePointer<Component>(redo));
   tools->addChild(SafePointer<Component>(reset));
   tools->addChild(SafePointer<Component>(sortedBy));
   SafePointer<Label> hint = SafePointer<Label>::create(
      "Click a heading to sort, drag its end edge to resize. Double-click or F2 edits a value."_s);

   hint->setSecondary(true);
   // The same model's top-level rows as a table: it follows every change made in the tree above.
   SafePointer<TableView<StandardItem> > table =
      SafePointer<TableView<StandardItem> >::create(model->tableModel());
   SafePointer<Label> below = SafePointer<Label>::create("The same model's top-level rows, as a table"_s);

   below->setSecondary(true);
   table->setLayoutParameters(table->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   SafePointer<Column> lower = SafePointer<Column>::create(8.0_sd);

   lower->addChild(SafePointer<Component>(below));
   lower->addChild(SafePointer<Component>(table));
   // Split by weight, not by what each holds: a folder opened or a file added must not move the table below.
   SafePointer<SplitLayout> views = SafePointer<SplitLayout>::create(Orientation::VERTICAL, 6.0_sd);

   views->setResizable(true);
   tree->setLayoutParameters(tree->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd).withSplitWeight(2.0_sd));
   lower->setLayoutParameters(lower->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd).withSplitWeight(1.0_sd));
   views->addChild(SafePointer<Component>(tree));
   views->addChild(SafePointer<Component>(lower));
   views->setLayoutParameters(views->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   options->setLayoutParameters(options->layoutParameters().withMargin(Insets(8.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

   pane->addChild(SafePointer<Component>(options));
   pane->addChild(SafePointer<Component>(tools));
   pane->addChild(SafePointer<Component>(hint));
   pane->addChild(SafePointer<Component>(views));
   return(SafePointer<Component>(pane));
}
} // namespace com::example::modelview
