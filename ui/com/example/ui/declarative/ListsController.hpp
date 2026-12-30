// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ListsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's lists page's controller.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_LISTSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_LISTSCONTROLLER_HPP

#include "com/example/ui/declarative/Contact.hpp"
#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/ui/control/ListModel.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using com::srishticpp::ui::control::ListModel;
/// @endcond

/**
 * The lists page's controller: the people its lists show, which one is chosen, which parts of the check tree are
 * checked, and the handlers that change the model under the lists. The rest of the bar, the log and Reset are the
 * bench's.
 */
class ListsController : public PlaygroundBench {
public:
   ListsController();

   /// The people the templated list and combo box show.
   Property<SafePointer<ListModel<Contact> > > contactsProperty();

   /// The chosen person's row, which the list and the combo box share; -1 for none.
   Property<sint> chosenProperty();

   /// The chosen segment.
   Property<sint> viewProperty();

   /// The keys checked in the tree.
   Property<Array<String> > partsProperty();

   /// The font family chosen.
   Property<String> familyProperty();

   /// Handler of a row's button: logs whose row it is.
   void call(SafePointer<Contact> contact);

   /// Handlers of the choices: each logs what is chosen now.
   void choose();
   void chooseParts();

   /// Adds a person, removes the chosen one, renames the first one through its property, and moves the first one to
   /// another city, which the model announces.
   void add();
   void remove();
   void rename();
   void moveCity();

   /// Gives the lists five hundred people.
   void fill();

protected:
   void resetValues() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_LISTSCONTROLLER_HPP
