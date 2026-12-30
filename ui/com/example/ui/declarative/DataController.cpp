// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DataController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's data views page's controller.
 */

#include "com/example/ui/declarative/DataController.hpp"
#include "com/example/ui/declarative/DataPage.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/control/AbstractTableModel.hpp"
#include "com/srishticpp/ui/control/DefaultTreeModel.hpp"
#include "com/srishticpp/ui/undo/UndoCommand.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::control::AbstractTableModel;
using com::srishticpp::ui::control::DefaultTreeModel;
using com::srishticpp::ui::undo::UndoCommand;

namespace {
const Array<String> STATUSES = Array<String>::of("New"_s, "Packed"_s, "Shipped"_s, "Delivered"_s);

/** Orders, four columns of text; a change of status is announced. */
class Orders final : public AbstractTableModel<String> {
public:
   Orders() : mData(SafePointer<Data>::create()) {
      reset();
   }

   void reset() {
      requireChangeable();
      mData->dRows.clear();
      add("A-1001"_s, "Asha Rao"_s, "1,250.00"_s, "New"_s);
      add("A-1002"_s, "Ravi Kumar"_s, "89.50"_s, "Packed"_s);
      add("A-1003"_s, "Meera Iyer"_s, "4,020.75"_s, "Shipped"_s);
      add("A-1004"_s, "A customer whose name is longer than its column"_s, "12.00"_s, "Delivered"_s);
      fireReset();
   }

   void fill() {
      requireChangeable();
      const sint first = mData->dRows.size();

      for (sint i = 0_si; i < 500_si; ++i) {
         add(String::format("B-{}"_s, 2000_si + i), String::format("Customer {}"_s, i),
             String::format("{}.00"_s, i * 3_si), STATUSES[i % STATUSES.length()]);
      }
      fireRowsInserted(first, 500_si);
   }

   void advance() {
      requireChangeable();
      if (mData->dRows.size() == 0_si) {
         return;
      }
      Array<String> values = mData->dRows[0_si].clone();
      sint          next   = 0_si;

      for (sint i = 0_si; i < STATUSES.length(); ++i) {
         next = values[3_si].equals(STATUSES[i]) ? (i + 1_si) % STATUSES.length() : next;
      }
      values[3_si] = STATUSES[next];
      (void)mData->dRows.set(0_si, values);
      fireRowsChanged(0_si, 1_si, 3_si);
   }

   sint rowCount() const override {
      return(mData->dRows.size());
   }

   sint columnCount() const override {
      return(4_si);
   }

   String columnName(sint column) const override {
      return(Array<String>::of("Order"_s, "Customer"_s, "Total"_s, "Status"_s)[column]);
   }

   String get(sint row, sint column) const override {
      return(mData->dRows[row][column]);
   }

   sbool equals(const Object& other) const override {
      return(this == &other);
   }

   HashCode hashCode() const override {
      return(isNull() ? HashCode::ZERO : HashCode::of(reinterpret_cast<sulong>(this)));
   }

   sbool isNull() const override {
      return(!mData);
   }

   String toString() const override {
      return("Orders"_s);
   }

private:
   void add(const String& number, const String& customer, const String& total, const String& status) {
      mData->dRows.add(Array<String>::of(number, customer, total, status));
   }

   struct Data {
      DynamicArray<Array<String> > dRows;
   };

   SafePointer<Data> mData;
};

/** A change on the history: nothing to do or undo but say so. */
class Edit final : public UndoCommand {
public:
   explicit Edit(const String& said) : Object(), UndoCommand(), mSaid(said) {
   }

   sbool redo() override {
      return(true);
   }

   sbool undo() override {
      return(true);
   }

   String text() const override {
      return(mSaid);
   }

private:
   String mSaid;
};
} // namespace

struct DataController::Data {
   SafePointer<Orders>                         dOrders = SafePointer<Orders>::create();
   SafePointer<DefaultTreeModel<String> >      dTree   = SafePointer<DefaultTreeModel<String> >::create("Project"_s);
   Property<SafePointer<TableModel<String> > > dOrdersShown { SafePointer<TableModel<String> >(null) };
   Property<SafePointer<TreeModel<String> > >  dFolders { SafePointer<TreeModel<String> >(null) };
   Property<SafePointer<UndoStack> >           dHistory { SafePointer<UndoStack>::create() };
   sint                                        dFoldersAdded = 0_si;
   sint                                        dEdits        = 0_si;

   /// The page's own folders.
   void folders() {
      dTree->setRoot("Project"_s);   // a new root: what was under the old one goes
      dTree->add("Project"_s, "docs"_s);
      dTree->add("Project"_s, "src"_s);
      dTree->add("Project"_s, "tests"_s);
      dTree->add("docs"_s, "guide.md"_s);
      dTree->add("src"_s, "main.cpp"_s);
      dTree->add("src"_s, "table_view_with_templates.cpp"_s);
      dTree->add("tests"_s, "test_main.cpp"_s);
   }
};

DataController::DataController() : PlaygroundBench(DataPage::styleSheet()), mData(SafePointer<Data>::create()) {
   mData->folders();
   mData->dOrdersShown.set(SafePointer<TableModel<String> >(mData->dOrders));
   mData->dFolders.set(SafePointer<TreeModel<String> >(mData->dTree));
}

Property<SafePointer<TableModel<String> > > DataController::ordersProperty() {
   return(mData->dOrdersShown);
}

Property<SafePointer<TreeModel<String> > > DataController::foldersProperty() {
   return(mData->dFolders);
}

Property<SafePointer<UndoStack> > DataController::historyProperty() {
   return(mData->dHistory);
}

void DataController::open(SafePointer<String> status) {
   append(String::format("Open status: {}"_s, status.get()));
}

void DataController::share(SafePointer<String> folder) {
   append(String::format("Share: {}"_s, folder.get()));
}

String DataController::sizeOf(String folder) {
   return(String::valueOf(folder.length()));
}

void DataController::chosen(Optional<String> folder) {
   append(String::format("Column view: {}"_s, folder.isPresent() ? folder.get() : "nothing"_s));
}

void DataController::choose() {
   append("Table: the chosen rows changed"_s);
}

void DataController::advance() {
   mData->dOrders->advance();
   append("Model: the first order's status moved on"_s);
}

void DataController::fill() {
   mData->dOrders->fill();
   append("Model: five hundred orders added"_s);
}

void DataController::addFolder() {
   ++mData->dFoldersAdded;
   mData->dTree->add("Project"_s, String::format("new folder {}"_s, mData->dFoldersAdded));
   append("Model: a folder added"_s);
}

void DataController::edit() {
   ++mData->dEdits;
   mData->dHistory.get()->push(SafePointer<UndoCommand>(SafePointer<Edit>::create(
                                                           String::format("Edit {}"_s, mData->dEdits))));
   append("History: a change recorded"_s);
}

void DataController::resetValues() {
   mData->dOrders->reset();
   mData->folders();
   mData->dFoldersAdded = 0_si;
   mData->dEdits        = 0_si;
   mData->dHistory.get()->clear();
}
} // namespace com::example::ui::declarative
