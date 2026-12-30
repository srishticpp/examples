// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DataController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's data views page's controller.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_DATACONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_DATACONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/TableModel.hpp"
#include "com/srishticpp/ui/control/TreeModel.hpp"
#include "com/srishticpp/ui/undo/UndoStack.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::TableModel;
using com::srishticpp::ui::control::TreeModel;
using com::srishticpp::ui::undo::UndoStack;
/// @endcond

/**
 * What the data views page binds to: a table of orders, a folder tree and an undo history, and the handlers its
 * templates' buttons and the views' callbacks call. The bench's buttons change the models under the views.
 */
class DataController : public PlaygroundBench {
public:
   DataController();

   /// The orders the table shows: a number, a customer, a total and a status for each.
   Property<SafePointer<TableModel<String> > > ordersProperty();

   /// The folders the tree and the column view show.
   Property<SafePointer<TreeModel<String> > > foldersProperty();

   /// The history the undo view follows; the page's buttons add to it.
   Property<SafePointer<UndoStack> > historyProperty();

   /// A status cell's button: opens that order's status.
   void open(SafePointer<String> status);

   /// A folder row's button.
   void share(SafePointer<String> folder);

   /// The size column's value of a folder: how long its name is.
   String sizeOf(String folder);

   /// The column view's chosen path changed.
   void chosen(Optional<String> folder);

   /// The table's chosen rows changed.
   void choose();

   /// Changes the first order's status, announced by the model.
   void advance();

   /// Adds five hundred orders.
   void fill();

   /// Adds a folder under the root.
   void addFolder();

   /// Records a change on the history.
   void edit();

protected:
   void resetValues() override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_DATACONTROLLER_HPP
