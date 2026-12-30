// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomersController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The customer management window's controller: the directory, its search, the detail form and history.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERSCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERSCONTROLLER_HPP

#include "com/example/uimarkup/customers/Customer.hpp"
#include "com/example/uimarkup/customers/CustomerDirectory.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/ReadOnlyProperty.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/SearchField.hpp"
#include "com/srishticpp/ui/control/ToolBarArea.hpp"
#include "com/srishticpp/ui/control/TableModel.hpp"
#include "com/srishticpp/ui/control/TableView.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/event/KeyEvent.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"
#include "com/srishticpp/ui/undo/UndoStack.hpp"

namespace com::example::uimarkup::customers {
/// @cond INTERNAL
using com::srishticpp::ui::control::SearchField;
using com::srishticpp::ui::control::ToolBarArea;
using com::srishticpp::ui::control::TableModel;
using com::srishticpp::ui::control::TableView;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::event::KeyEvent;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::undo::UndoStack;
/// @endcond

/**
 * The customer management window's controller. It owns the directory and shows it through a sort-and-filter proxy
 * (`customers`), sorted by name and filtered by the search field's text (`query`, two-way). The list and the detail
 * form are two pages of one window, one shown at a time (`listShown`, `detailShown`); the form edits a copy of the
 * customer's fields (`editName` and its kin, two-way), so Back leaves the record as it was and Save applies the edit
 * as one step of the history. Every addition, edit and deletion is an `UndoStack` step, which the Edit menu, the tool
 * bar and Ctrl+Z take back. Commands answer whether they may run through the `can...` handlers, and the controller
 * repaints the window when that changes. Texts it composes come through `UiStrings`, again when the language changes.
 */
class CustomersController : public DefaultObject {
public:
   CustomersController();

   /// The customers the table shows: the directory, filtered by `query` and sorted by name.
   ReadOnlyProperty<SafePointer<TableModel<Customer> > > customersProperty();

   /// The search field's text (two-way): a customer shows when its name, email or city contains it.
   Property<String> queryProperty();

   /// How many customers show, of how many there are: the status bar's line.
   ReadOnlyProperty<String> countTextProperty();

   /// What the last action did: the status bar's other line.
   ReadOnlyProperty<String> statusProperty();

   /// Whether the list page shows.
   ReadOnlyProperty<sbool> listShownProperty();

   /// Whether the detail page shows.
   ReadOnlyProperty<sbool> detailShownProperty();

   /// Whether the search matched nothing: the empty state shows instead of the table.
   ReadOnlyProperty<sbool> nothingFoundProperty();

   /// Whether the table shows: the opposite of `nothingFound`.
   ReadOnlyProperty<sbool> somethingFoundProperty();

   /// Whether English is the language in force: the Language menu's English item is marked while it is.
   ReadOnlyProperty<sbool> inEnglishProperty();

   /// Whether Spanish is the language in force.
   ReadOnlyProperty<sbool> inSpanishProperty();

   /// Whether Arabic is the language in force.
   ReadOnlyProperty<sbool> inArabicProperty();

   /// Whether a customer is chosen on the list page: the Edit and Delete buttons beside the search are enabled while one
   /// is.
   ReadOnlyProperty<sbool> chosenProperty();

   /// The detail page's heading: "New customer", or the name of the customer being edited.
   ReadOnlyProperty<String> detailTitleProperty();

   /// The name in the detail form (two-way).
   Property<String> editNameProperty();

   /// The email address in the detail form (two-way).
   Property<String> editEmailProperty();

   /// The city in the detail form (two-way).
   Property<String> editCityProperty();

   /// Whether the customer is active, in the detail form (two-way).
   Property<sbool> editActiveProperty();

   /// What is wrong with the name; empty when nothing is.
   ReadOnlyProperty<String> nameErrorProperty();

   /// What is wrong with the email address; empty when nothing is.
   ReadOnlyProperty<String> emailErrorProperty();

   /// Injection point `table`.
   SafePointer<TableView<Customer> > table() const;

   /// Sets injection point `table`.
   void setTable(SafePointer<TableView<Customer> > table);

   /// Injection point `searchField`.
   SafePointer<SearchField> searchField() const;

   /// Sets injection point `searchField`.
   void setSearchField(SafePointer<SearchField> field);

   /// Injection point `toolBars`: the area holding the tool bar, whose title the controller words again.
   SafePointer<ToolBarArea> toolBars() const;

   /// Sets injection point `toolBars`.
   void setToolBars(SafePointer<ToolBarArea> area);

   /// Injection point `nameField`.
   SafePointer<TextField> nameField() const;

   /// Sets injection point `nameField`.
   void setNameField(SafePointer<TextField> field);

   /// Injection point `emailField`.
   SafePointer<TextField> emailField() const;

   /// Sets injection point `emailField`.
   void setEmailField(SafePointer<TextField> field);

   /// Command and button handler: opens the detail page on a new, empty customer.
   void newCustomer();

   /// Command and button handler: opens the detail page on the chosen customer.
   void editChosen();

   /// Handler of a row's Edit button: opens the detail page on that row's customer.
   void editCustomer(SafePointer<Customer> customer);

   /// Command and button handler: deletes the chosen customer, as one step of the history.
   void deleteChosen();

   /// Handler of the detail page's Save button, and of Enter in its fields: checks the form and applies it.
   void save();

   /// Handler of the name or email field losing the focus: a field left holding text its rule refuses says why.
   void fieldLeft();

   /// Handler of the detail page's Back button, and of Escape on it: back to the list, the edit dropped.
   void back();

   /// Command handler: takes back the last step.
   void undo();

   /// Command handler: makes again the step last taken back.
   void redo();

   /// Handler of the table's selection: a new customer is chosen, or none.
   void chooseRow();

   /// Handler of the table's key presses: Enter edits the chosen customer and Delete deletes it.
   void tableKeyPressed(SafePointer<KeyEvent> event);

   /// Handler of the window's key presses: Escape leaves the detail page, or clears the search.
   void keyPressed(SafePointer<KeyEvent> event);

   /// Menu handler: lays the window out the other way round, right to left or left to right.
   void toggleDirection();

   /// Menu handler: the window in English.
   void useEnglish();

   /// Menu handler: the window in Spanish.
   void useSpanish();

   /// Menu handler: the window in Arabic, which lays it out right to left.
   void useArabic();

   /// Whether the list page is in front: New may run.
   sbool canAdd();

   /// Whether a customer is chosen on the list page: Edit and Delete may run.
   sbool canChange();

   /// Whether there is a step to take back, on the list page: Undo may run.
   sbool canUndo();

   /// Whether there is a step to make again, on the list page: Redo may run.
   sbool canRedo();

   /// The initializer: shows the directory, hears language changes and the history.
   void initialize(const LoadedUi& loaded);

   /// The directory the controller shows.
   SafePointer<CustomerDirectory> directory() const;

   /// The history of every change made to the directory.
   SafePointer<UndoStack> history() const;

   /// The customer the table has chosen; null-state when none.
   Customer chosen() const;

   /// The customer the detail page edits; null-state for a new one, or when the list shows.
   Customer editing() const;

   /// The languages the Language menu offers, in its order: English, Spanish, Arabic.
   static Array<Locale> languages();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::customers

#endif // COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERSCONTROLLER_HPP
