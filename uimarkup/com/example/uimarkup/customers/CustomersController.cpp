// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomersController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The customer management window's controller.
 */
#include "com/example/uimarkup/customers/CustomersController.hpp"

#include "com/example/uimarkup/customers/CustomerChange.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/FocusManager.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/MenuBar.hpp"
#include "com/srishticpp/ui/control/SortFilterTableModel.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TableColumn.hpp"
#include "com/srishticpp/ui/control/TableModelEvent.hpp"
#include "com/srishticpp/ui/control/TableRow.hpp"
#include "com/srishticpp/ui/event/ListenerRegistration.hpp"

namespace com::example::uimarkup::customers {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::control::SortFilterTableModel;
using com::srishticpp::ui::control::MenuBar;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TableColumn;
using com::srishticpp::ui::control::TableModelEvent;
using com::srishticpp::ui::control::TableRow;
using com::srishticpp::ui::event::ListenerRegistration;

struct CustomersController::Data {
   SafePointer<CustomerDirectory>                dDirectory { CustomerDirectory::sample() };
   SafePointer<SortFilterTableModel<Customer> >  dShown { null };
   Property<SafePointer<TableModel<Customer> > > dCustomers { SafePointer<TableModel<Customer> >(null) };
   SafePointer<UndoStack>                        dHistory { SafePointer<UndoStack>::create() };
   Property<String>                              dQuery { String::EMPTY };
   Property<String>                              dCountText { String::EMPTY };
   Property<String>                              dStatus { String::EMPTY };
   Property<sbool>                               dListShown { true };
   Property<sbool>                               dDetailShown { false };
   Property<sbool>                               dNothingFound { false };
   Property<sbool>                               dSomethingFound { true };
   Property<sbool>                               dChosen { false };
   Property<String>                              dDetailTitle { String::EMPTY };
   Property<String>                              dEditName { String::EMPTY };
   Property<String>                              dEditEmail { String::EMPTY };
   Property<String>                              dEditCity { String::EMPTY };
   Property<sbool>                               dEditActive { true };
   Property<String>                              dNameError { String::EMPTY };
   Property<String>                              dEmailError { String::EMPTY };
   /// Which of the Language menu's items is in force, for their radio marks: English, Spanish, Arabic.
   Property<sbool>                               dInEnglish { true };
   Property<sbool>                               dInSpanish { false };
   Property<sbool>                               dInArabic { false };
   SafePointer<TableView<Customer> >             dTable { null };
   SafePointer<SearchField>                      dSearchField { null };
   SafePointer<ToolBarArea>                      dToolBars { null };
   SafePointer<TextField>                        dNameField { null };
   SafePointer<TextField>                        dEmailField { null };
   WeakPointer<SrishtiWindow>                    dShell;
   /// The customer the detail page edits; null-state for a new one.
   Customer                                      dEditing { null };
   /// The keys of the texts the controller composes, looked up again when the language changes.
   String                                        dNameErrorKey { String::EMPTY };
   String                                        dEmailErrorKey { String::EMPTY };
   String                                        dStatusKey { String::EMPTY };
   String                                        dStatusName { String::EMPTY };
   /// The history step an Undone or Redone status names, worded again with it; null-state for other statuses.
   SafePointer<UndoCommand>                      dStatusStep { null };
   /// Set while save() commits the email field itself: the refused commit fires the field's action, which is save().
   sbool                                         dJudging { false };
   ListenerRegistration                          dLocaleListener { null };
   ListenerRegistration                          dHistoryListener { null };
   ListenerRegistration                          dShownListener { null };

   ~Data() {
      for (ListenerRegistration& each : Array<ListenerRegistration>::of(dLocaleListener, dHistoryListener,
                                                                        dShownListener)) {
         // A copy of a registration closes the one listener it names.
         if (!each.isNull()) {
            each.close();
         }
      }
   }

   /// Whether @p customer's name, email address or city contains @p query, letter case aside.
   static sbool matches(const Customer& customer, const String& query) {
      const String wanted = query.trim().toLowerCase();

      return(wanted.isEmpty() || customer.nameProperty().get().toLowerCase().contains(wanted) ||
             customer.emailProperty().get().toLowerCase().contains(wanted) ||
             customer.cityProperty().get().toLowerCase().contains(wanted));
   }

   /// Every text the controller composed, from its key, in the language in force now.
   void refreshTexts() {
      const sint shown = dShown.isNull() ? 0_si : dShown->rowCount();

      dCountText.set(UiStrings::plural("customers.count"_s, static_cast<slong>(shown), dDirectory->rowCount()));
      dNothingFound.set(shown == 0_si);
      dSomethingFound.set(shown > 0_si);
      dStatus.set(dStatusKey.isEmpty() ? String::EMPTY :
                  UiStrings::of(dStatusKey, dStatusStep.isNull() ? dStatusName : dStatusStep->text()));
      dNameError.set(dNameErrorKey.isEmpty() ? String::EMPTY : UiStrings::of(dNameErrorKey));
      dEmailError.set(dEmailErrorKey.isEmpty() ? String::EMPTY : UiStrings::of(dEmailErrorKey));
      // The Language menu marks the language in force, whichever way it was chosen.
      const Locale        now       = UiStrings::locale();
      const Array<Locale> languages = CustomersController::languages();

      dInEnglish.set(now.equals(languages[0_si]));
      dInSpanish.set(now.equals(languages[1_si]));
      dInArabic.set(now.equals(languages[2_si]));
      dDetailTitle.set(dEditing.isNull() ? UiStrings::of("customers.detail.new"_s)
                                         : UiStrings::of("customers.detail.edit"_s, dEditing.nameProperty().get()));
      // The document's title is a constructor argument, which a change of language does not reach: word it again.
      SafePointer<SrishtiWindow> shell = dShell.lock();

      if (!shell.isNull()) {
         shell->setTitle(UiStrings::of("customers.window.title"_s));
         // So are the menus' titles: the keys of the document's menus, in its order.
         const Array<String> menus = Array<String>::of("customers.menu.customer"_s, "customers.menu.edit"_s,
                                                       "customers.menu.view"_s);
         const SafePointer<MenuBar> bar = shell->menuBar();

         for (sint i = 0_si; !bar.isNull() && i < bar->menuCount() && i < menus.length(); ++i) {
            bar->menuAt(i)->setTitle(UiStrings::of(menus[i]));
         }
      }
      // And the tool bar's name in the area's menu: a factory argument too.
      if (!dToolBars.isNull()) {
         dToolBars->setToolBarTitle("main"_s, UiStrings::of("customers.toolbar"_s));
      }
      // And the columns' headings: the loader lets go of a column once the table holds it, so it does not word them
      // again. The keys of the document's columns, in its order.
      const Array<String> columns = Array<String>::of("customers.column.name"_s, "customers.column.email"_s,
                                                      "customers.column.city"_s, "customers.column.status"_s,
                                                      "customers.column.actions"_s);

      for (sint i = 0_si; !dTable.isNull() && i < dTable->declaredColumnCount() && i < columns.length(); ++i) {
         TableColumn column = dTable->declaredColumn(i);

         column.setTitle(UiStrings::of(columns[i]));
      }
   }

   void report(const String& key, const String& name) {
      dStatusKey  = key;
      dStatusName = name;
      dStatusStep = SafePointer<UndoCommand>(null);
      refreshTexts();
   }

   /// A status naming a history step, as the step words itself in the language in force.
   void reportStep(const String& key, SafePointer<UndoCommand> step) {
      dStatusKey  = key;
      dStatusName = String::EMPTY;
      dStatusStep = step;
      refreshTexts();
   }

   void setFormErrors(const String& nameKey, const String& emailKey) {
      dNameErrorKey  = nameKey;
      dEmailErrorKey = emailKey;
      refreshTexts();
   }

   /**
    * Each field's error from whether it wears the error border: a field marks itself refused when it is committed or
    * left holding text its rule does not accept, and keeps the mark until its text is acceptable, so the error under
    * it says why for exactly as long as the border shows.
    */
   void judgeFields() {
      if (dNameField.isNull() || dEmailField.isNull()) {
         return;
      }
      setFormErrors(dNameField->isCommitRefused() ? "customers.error.name.required"_s : String::EMPTY,
                    !dEmailField->isCommitRefused() ? String::EMPTY
                    : dEditEmail.get().trim().isEmpty() ? "customers.error.email.required"_s
                                                        : "customers.error.email.invalid"_s);
   }

   /// The customer the table has chosen; null-state when none.
   Customer chosen() const {
      if (dTable.isNull()) {
         return(Customer(null));
      }
      const Optional<TableRow<Customer> > row = dTable->selectedRow();

      return(row.isPresent() ? row.get().valueAt(CustomerDirectory::NAME_COLUMN) : Customer(null));
   }

   /// Chooses @p customer in the table and brings its row into view, when it shows.
   void choose(const Customer& customer) {
      if (dTable.isNull() || customer.isNull()) {
         return;
      }
      const sint row = dDirectory->indexOf(customer);
      const sint at  = row < 0_si ? -1_si : dShown->proxyRow(row);

      // The table numbers its rows as it shows them, sorted by a heading or not; the proxy's row is its model row.
      // Selected by the proxy's number, a table sorted by another heading chose another customer.
      for (sint shown = 0_si; at >= 0_si && shown < dTable->rowCount(); ++shown) {
         if (dTable->modelRowAt(shown) == at) {
            dTable->selectRow(shown);
            break;
         }
      }
      dChosen.set(!chosen().isNull());
   }

   void focus(const SafePointer<Component>& component) {
      SafePointer<SrishtiWindow> shell = dShell.lock();

      if (!shell.isNull() && !component.isNull()) {
         (void)shell->window().focusManager().requestFocus(component);
      }
   }

   /// What the list page's focus belongs on: the table while it shows a row, else the search field, the one control
   /// of the list left in reach once a search or a delete has emptied the table and the table hidden.
   SafePointer<Component> listFocus() const {
      return(dSomethingFound.get() ? SafePointer<Component>(dTable) : SafePointer<Component>(dSearchField));
   }

   /// The window sends no key to a focused component that is hidden, so the table hidden under its focus by the last
   /// row a search showed going -- a delete, or its redo -- hands the focus to the search field, where Escape still
   /// clears the search.
   void keepFocusInReach() {
      SafePointer<SrishtiWindow> shell = dShell.lock();

      if (shell.isNull() || dTable.isNull() || !dListShown.get() || dSomethingFound.get()) {
         return;
      }
      const SafePointer<Component> focused = shell->window().focusManager().focusedComponent();

      if (!focused.isNull() && focused.getPointer() == dTable.getPointer()) {
         focus(SafePointer<Component>(dSearchField));
      }
   }

   /// The commands answer whether they may run when they are painted: paint them again after a change.
   void repaintCommands() {
      SafePointer<SrishtiWindow> shell = dShell.lock();

      if (!shell.isNull()) {
         shell->window().content()->invalidatePaint();
      }
   }

   void showList() {
      dEditing = Customer(null);
      dDetailShown.set(false);
      dListShown.set(true);
      setFormErrors(String::EMPTY, String::EMPTY);
      repaintCommands();
      focus(listFocus());
   }

   void showDetail(const Customer& customer) {
      dEditing = customer;
      dEditName.set(customer.isNull() ? String::EMPTY : customer.nameProperty().get());
      dEditEmail.set(customer.isNull() ? String::EMPTY : customer.emailProperty().get());
      dEditCity.set(customer.isNull() ? String::EMPTY : customer.cityProperty().get());
      dEditActive.set(customer.isNull() ? true : customer.activeProperty().get());
      // A field keeps the mark a refused commit left on it until it is given text, and a property set to the text it
      // already holds -- an empty name for one new customer after another -- gives it none: hand each its text.
      if (!dNameField.isNull() && !dEmailField.isNull()) {
         dNameField->setText(dEditName.get());
         dEmailField->setText(dEditEmail.get());
      }
      setFormErrors(String::EMPTY, String::EMPTY);
      dListShown.set(false);
      dDetailShown.set(true);
      repaintCommands();
      focus(SafePointer<Component>(dNameField));
   }
};

CustomersController::CustomersController() : mData(SafePointer<Data>::create()) {
   const WeakPointer<Data> weak(mData);
   SafePointer<SortFilterTableModel<Customer> > shown =
      SortFilterTableModel<Customer>::of(SafePointer<TableModel<Customer> >(mData->dDirectory));

   shown->setColumnComparator(CustomerDirectory::NAME_COLUMN, Function<sint(Customer, Customer)>([](Customer first,
                                                                                                    Customer second) {
         return(first.nameProperty().get().compareToIgnoreCase(second.nameProperty().get()));
      }));
   shown->sortByColumn(CustomerDirectory::NAME_COLUMN, true);
   shown->setRowFilter(Function<sbool(TableRow<Customer>)>([weak](TableRow<Customer> row) {
         SafePointer<Data> data = weak.lock();

         return(data.isNull() || Data::matches(row.valueAt(CustomerDirectory::NAME_COLUMN), data->dQuery.get()));
      }));
   mData->dShown = shown;
   mData->dCustomers.set(SafePointer<TableModel<Customer> >(shown));
   (void)mData->dQuery.observe(Function<void(String)>([weak](String) {
         SafePointer<Data> data = weak.lock();

         if (!data.isNull()) {
            data->dShown->invalidate();
            data->dChosen.set(!data->chosen().isNull());
            data->refreshTexts();
            data->repaintCommands();
         }
      }));
   // An edited field is judged again: its error goes when the text is acceptable and the border with it, and otherwise
   // says what is wrong with the text now there.
   const Function<void(String)> judge([weak](String) {
                                      SafePointer<Data> data = weak.lock();

                                      if (!data.isNull()) {
                                         data->judgeFields();
                                      }
         });

   (void)mData->dEditName.observe(judge);
   (void)mData->dEditEmail.observe(judge);
   mData->refreshTexts();
}

ReadOnlyProperty<SafePointer<TableModel<Customer> > > CustomersController::customersProperty() {
   return(mData->dCustomers.asReadOnly());
}

Property<String> CustomersController::queryProperty() {
   return(mData->dQuery);
}

ReadOnlyProperty<String> CustomersController::countTextProperty() {
   return(mData->dCountText.asReadOnly());
}

ReadOnlyProperty<String> CustomersController::statusProperty() {
   return(mData->dStatus.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::listShownProperty() {
   return(mData->dListShown.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::detailShownProperty() {
   return(mData->dDetailShown.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::nothingFoundProperty() {
   return(mData->dNothingFound.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::somethingFoundProperty() {
   return(mData->dSomethingFound.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::inEnglishProperty() {
   return(mData->dInEnglish.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::inSpanishProperty() {
   return(mData->dInSpanish.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::inArabicProperty() {
   return(mData->dInArabic.asReadOnly());
}

ReadOnlyProperty<sbool> CustomersController::chosenProperty() {
   return(mData->dChosen.asReadOnly());
}

ReadOnlyProperty<String> CustomersController::detailTitleProperty() {
   return(mData->dDetailTitle.asReadOnly());
}

Property<String> CustomersController::editNameProperty() {
   return(mData->dEditName);
}

Property<String> CustomersController::editEmailProperty() {
   return(mData->dEditEmail);
}

Property<String> CustomersController::editCityProperty() {
   return(mData->dEditCity);
}

Property<sbool> CustomersController::editActiveProperty() {
   return(mData->dEditActive);
}

ReadOnlyProperty<String> CustomersController::nameErrorProperty() {
   return(mData->dNameError.asReadOnly());
}

ReadOnlyProperty<String> CustomersController::emailErrorProperty() {
   return(mData->dEmailError.asReadOnly());
}

SafePointer<TableView<Customer> > CustomersController::table() const {
   return(mData->dTable);
}

void CustomersController::setTable(SafePointer<TableView<Customer> > table) {
   mData->dTable = table;
}

SafePointer<SearchField> CustomersController::searchField() const {
   return(mData->dSearchField);
}

void CustomersController::setSearchField(SafePointer<SearchField> field) {
   mData->dSearchField = field;
}

SafePointer<ToolBarArea> CustomersController::toolBars() const {
   return(mData->dToolBars);
}

void CustomersController::setToolBars(SafePointer<ToolBarArea> area) {
   mData->dToolBars = area;
}

SafePointer<TextField> CustomersController::nameField() const {
   return(mData->dNameField);
}

void CustomersController::setNameField(SafePointer<TextField> field) {
   mData->dNameField = field;
}

SafePointer<TextField> CustomersController::emailField() const {
   return(mData->dEmailField);
}

void CustomersController::setEmailField(SafePointer<TextField> field) {
   mData->dEmailField = field;
}

void CustomersController::newCustomer() {
   if (canAdd()) {
      mData->showDetail(Customer(null));
   }
}

void CustomersController::editChosen() {
   const Customer customer = mData->chosen();

   if (mData->dListShown.get() && !customer.isNull()) {
      mData->showDetail(customer);
   }
}

void CustomersController::editCustomer(SafePointer<Customer> customer) {
   if (mData->dListShown.get() && !customer.isNull() && !customer->isNull()) {
      mData->choose(customer.get());
      mData->showDetail(customer.get());
   }
}

void CustomersController::deleteChosen() {
   const Customer customer = mData->chosen();

   if (!canChange() || customer.isNull()) {
      return;
   }
   const WeakPointer<CustomerDirectory> directory(mData->dDirectory);
   const sint   at   = mData->dDirectory->indexOf(customer);
   const String name = customer.nameProperty().get();

   (void)mData->dHistory->push(SafePointer<UndoCommand>(SafePointer<CustomerChange>::create(
                                                           "customers.change.delete"_s, name,
                                                           Function<sbool()>([directory, customer]() {
         SafePointer<CustomerDirectory> rows = directory.lock();
         const sint row = rows.isNull() ? -1_si : rows->indexOf(customer);

         if (row < 0_si) {
            return(false);
         }
         (void)rows->removeAt(row);
         return(true);
      }), Function<sbool()>([directory, customer, at]() {
         SafePointer<CustomerDirectory> rows = directory.lock();

         if (rows.isNull() || rows->indexOf(customer) >= 0_si) {
            return(false);
         }
         rows->insert(Math::min(at, rows->rowCount()), customer);
         return(true);
      }))));
   mData->report("customers.status.deleted"_s, name);
   mData->dChosen.set(!mData->chosen().isNull());
   mData->focus(mData->listFocus());
}

void CustomersController::save() {
   Data& data = mData.get();

   if (data.dJudging || !data.dDetailShown.get()) {
      return;
   }
   // The validators judged every keystroke; committing marks a refused field with the error border, and the errors
   // follow the marks.
   data.dJudging = true;
   const sbool nameAccepted  = data.dNameField->commitInput();
   const sbool emailAccepted = data.dEmailField->commitInput();

   data.dJudging = false;
   data.judgeFields();
   if (!nameAccepted || !emailAccepted) {
      data.focus(!nameAccepted ? SafePointer<Component>(data.dNameField) : SafePointer<Component>(data.dEmailField));
      return;
   }
   const String name  = data.dEditName.get().trim();
   const String email = data.dEditEmail.get().trim();
   const WeakPointer<CustomerDirectory> directory(data.dDirectory);
   const String city   = data.dEditCity.get().trim();
   const sbool  active = data.dEditActive.get();
   Customer     saved  = data.dEditing;

   if (saved.isNull()) {
      saved = Customer(name, email, city, active);
      const Customer added = saved;

      (void)data.dHistory->push(SafePointer<UndoCommand>(SafePointer<CustomerChange>::create(
                                                            "customers.change.add"_s, name,
                                                            Function<sbool()>([directory, added]() {
            SafePointer<CustomerDirectory> rows = directory.lock();

            if (rows.isNull() || rows->indexOf(added) >= 0_si) {
               return(false);
            }
            (void)rows->add(added);
            return(true);
         }), Function<sbool()>([directory, added]() {
            SafePointer<CustomerDirectory> rows = directory.lock();
            const sint row = rows.isNull() ? -1_si : rows->indexOf(added);

            if (row < 0_si) {
               return(false);
            }
            (void)rows->removeAt(row);
            return(true);
         }))));
      data.report("customers.status.added"_s, name);
   } else {
      const Customer edited      = saved;
      const String   beforeName  = edited.nameProperty().get();
      const String   beforeEmail = edited.emailProperty().get();
      const String   beforeCity  = edited.cityProperty().get();
      const sbool    beforeOn    = edited.activeProperty().get();

      // A save that changes nothing is no step of the history: an Undo that then visibly did nothing would only puzzle.
      if (name.equals(beforeName) && email.equals(beforeEmail) && city.equals(beforeCity) && active == beforeOn) {
         data.report("customers.status.unchanged"_s, name);
         data.showList();
         data.choose(saved);
         return;
      }
      // Both directions set every field and announce the row, so the proxy sorts and filters it again.
      Function<sbool(String, String, String, sbool)> write =
         Function<sbool(String, String, String, sbool)>([directory, edited](String newName, String newEmail,
                                                                            String newCity, sbool newActive) {
            SafePointer<CustomerDirectory> rows = directory.lock();
            const sint row = rows.isNull() ? -1_si : rows->indexOf(edited);

            if (row < 0_si) {
               return(false);
            }
            edited.nameProperty().set(newName);
            edited.emailProperty().set(newEmail);
            edited.cityProperty().set(newCity);
            edited.activeProperty().set(newActive);
            rows->changed(row);
            return(true);
         });

      (void)data.dHistory->push(SafePointer<UndoCommand>(SafePointer<CustomerChange>::create(
                                                            "customers.change.edit"_s, name,
                                                            Function<sbool()>([write, name, email, city, active]() mutable {
            return(write.apply(name, email, city, active));
         }), Function<sbool()>([write, beforeName, beforeEmail, beforeCity, beforeOn]() mutable {
            return(write.apply(beforeName, beforeEmail, beforeCity, beforeOn));
         }))));
      data.report("customers.status.saved"_s, name);
   }
   data.showList();
   data.choose(saved);
}

void CustomersController::fieldLeft() {
   mData->judgeFields();
}

void CustomersController::back() {
   if (mData->dDetailShown.get()) {
      const Customer was = mData->dEditing;

      mData->showList();
      mData->choose(was);
   }
}

void CustomersController::undo() {
   if (canUndo()) {
      const SafePointer<UndoCommand> step = mData->dHistory->command(mData->dHistory->index() - 1_si);

      (void)mData->dHistory->undo();
      mData->reportStep("customers.status.undone"_s, step);
      mData->dChosen.set(!mData->chosen().isNull());
   }
}

void CustomersController::redo() {
   if (canRedo()) {
      const SafePointer<UndoCommand> step = mData->dHistory->command(mData->dHistory->index());

      (void)mData->dHistory->redo();
      mData->reportStep("customers.status.redone"_s, step);
      mData->dChosen.set(!mData->chosen().isNull());
   }
}

void CustomersController::chooseRow() {
   mData->dChosen.set(!mData->chosen().isNull());
   mData->repaintCommands();
}

void CustomersController::tableKeyPressed(SafePointer<KeyEvent> event) {
   if (event->repeat()) {
      return;
   }
   if (event->key().equals("Delete"_s) && canChange()) {
      deleteChosen();
      event->consume();
   } else if (event->key().equals("Enter"_s) && canChange()) {
      editChosen();
      event->consume();
   }
}

void CustomersController::keyPressed(SafePointer<KeyEvent> event) {
   if (!event->key().equals("Escape"_s) || event->repeat()) {
      return;
   }
   if (mData->dDetailShown.get()) {
      back();
      event->consume();
   } else if (!mData->dQuery.get().isEmpty()) {
      mData->dQuery.set(String::EMPTY);
      event->consume();
   }
}

void CustomersController::toggleDirection() {
   const sbool rightToLeft = Application::layoutDirection() == LayoutDirection::RIGHT_TO_LEFT;

   Application::setLayoutDirection(rightToLeft ? LayoutDirection::LEFT_TO_RIGHT : LayoutDirection::RIGHT_TO_LEFT);
}

void CustomersController::useEnglish() {
   UiStrings::setLocale(languages()[0_si]);
   Application::setLayoutDirection(LayoutDirection::INHERIT);
}

void CustomersController::useSpanish() {
   UiStrings::setLocale(languages()[1_si]);
   Application::setLayoutDirection(LayoutDirection::INHERIT);
}

void CustomersController::useArabic() {
   UiStrings::setLocale(languages()[2_si]);
   Application::setLayoutDirection(LayoutDirection::INHERIT);
}

sbool CustomersController::canAdd() {
   return(mData->dListShown.get());
}

sbool CustomersController::canChange() {
   return(mData->dListShown.get() && !mData->chosen().isNull());
}

sbool CustomersController::canUndo() {
   return(mData->dListShown.get() && mData->dHistory->canUndo());
}

sbool CustomersController::canRedo() {
   return(mData->dListShown.get() && mData->dHistory->canRedo());
}

void CustomersController::initialize(const LoadedUi& loaded) {
   const WeakPointer<Data> weak(mData);

   mData->dShell = loaded.root<SafePointer<SrishtiWindow> >();
   // Every column holds the whole customer, so a heading sorts by the field it names, ties by name: left to the
   // table's default, every heading sorted by the customer's text, its name first.
   // Not const: the city and status comparators apply it, and Function's apply is not a const member.
   Function<sint(Customer, Customer)> byName([](Customer first, Customer second) {
                                             const String name = first.nameProperty().get();

                                             return(name.compareToIgnoreCase(second.nameProperty().get()));
         });

   mData->dTable->setColumnComparator(CustomerDirectory::NAME_COLUMN, byName);
   mData->dTable->setColumnComparator(CustomerDirectory::EMAIL_COLUMN, Function<sint(Customer, Customer)>(
                                         [](Customer first, Customer second) {
         return(first.emailProperty().get().compareToIgnoreCase(second.emailProperty().get()));
      }));
   mData->dTable->setColumnComparator(CustomerDirectory::CITY_COLUMN, Function<sint(Customer, Customer)>(
                                         [byName](Customer first, Customer second) mutable {
         const sint order = first.cityProperty().get().compareToIgnoreCase(second.cityProperty().get());

         return(order != 0_si ? order : byName.apply(first, second));
      }));
   mData->dTable->setColumnComparator(CustomerDirectory::STATUS_COLUMN, Function<sint(Customer, Customer)>(
                                         [byName](Customer first, Customer second) mutable {
         const sbool active = first.activeProperty().get();

         return(active != second.activeProperty().get() ? (active ? 1_si : -1_si) : byName.apply(first, second));
      }));
   // A table answers Ctrl+Z from a history of its own while it has the focus; put it on the controller's, so the
   // key undoes the same steps as the Edit menu whichever of them the reader reaches for.
   mData->dTable->setUndoStack(mData->dHistory);
   mData->dLocaleListener = UiStrings::addLocaleChangeListener(Function<void()>([weak]() {
         SafePointer<Data> data = weak.lock();

         if (!data.isNull()) {
            // The status column's text is a converter's, which a row runs again when it is handed its customer.
            data->dDirectory->changedAll();
            data->refreshTexts();
         }
      }));
   mData->dHistoryListener = mData->dHistory->addChangeListener(Function<void()>([weak]() {
         SafePointer<Data> data = weak.lock();

         if (!data.isNull()) {
            data->refreshTexts();
            data->repaintCommands();
         }
      }));
   // The count follows every change of what shows: an addition, a removal, a filter.
   const Function<void(TableModelEvent<Customer>)> recount([weak](TableModelEvent<Customer>) {
                                                           SafePointer<Data> data = weak.lock();

                                                           if (!data.isNull()) {
                                                              data->refreshTexts();
                                                              data->keepFocusInReach();
                                                           }
         });

   mData->dShownListener = mData->dShown->addModelListener(recount);
   mData->refreshTexts();
}

SafePointer<CustomerDirectory> CustomersController::directory() const {
   return(mData->dDirectory);
}

SafePointer<UndoStack> CustomersController::history() const {
   return(mData->dHistory);
}

Customer CustomersController::chosen() const {
   return(mData->chosen());
}

Customer CustomersController::editing() const {
   return(mData->dEditing);
}

Array<Locale> CustomersController::languages() {
   return(Array<Locale>::of(Locale::ENGLISH(), Locale("es"_s), Locale("ar"_s)));
}
} // namespace com::example::uimarkup::customers
