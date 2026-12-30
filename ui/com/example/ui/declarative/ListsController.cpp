// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ListsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's lists page's controller.
 */

#include "com/example/ui/declarative/ListsController.hpp"
#include "com/example/ui/declarative/ListsPage.hpp"
#include "com/srishticpp/ui/control/DefaultListModel.hpp"
#include "com/srishticpp/ui/graphics/FontManager.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::control::DefaultListModel;
using com::srishticpp::ui::graphics::FontManager;

struct ListsController::Data {
   SafePointer<DefaultListModel<Contact> >     dPeople = SafePointer<DefaultListModel<Contact> >::create();
   Property<SafePointer<ListModel<Contact> > > dContacts { SafePointer<ListModel<Contact> >(null) };
   Property<sint>                              dChosen { 1_si };
   Property<sint>                              dView { 0_si };
   Property<Array<String> >                    dParts { Array<String>::of("json"_s, "xml"_s) };
   String                                      dFirstFamily = FontManager::defaultFamily();
   Property<String>                            dFamily { dFirstFamily };
   sint                                        dAdded = 0_si;

   /// Puts the page's own people in the model.
   void people() {
      dPeople->clear();
      dPeople->add(Contact("Asha Rao"_s, "Mysuru"_s));
      dPeople->add(Contact("Ravi Kumar"_s, "Pune"_s));
      dPeople->add(Contact("Meera Iyer"_s, "Chennai"_s));
      dPeople->add(Contact("A person whose name is much longer than the row it is shown in"_s, "Thiruvananthapuram"_s));
   }
};

ListsController::ListsController()
   : PlaygroundBench(ListsPage::styleSheet()), mData(SafePointer<Data>::create()) {
   mData->people();
   mData->dContacts.set(SafePointer<ListModel<Contact> >(mData->dPeople));
}

Property<SafePointer<ListModel<Contact> > > ListsController::contactsProperty() {
   return(mData->dContacts);
}

Property<sint> ListsController::chosenProperty() {
   return(mData->dChosen);
}

Property<sint> ListsController::viewProperty() {
   return(mData->dView);
}

Property<Array<String> > ListsController::partsProperty() {
   return(mData->dParts);
}

Property<String> ListsController::familyProperty() {
   return(mData->dFamily);
}

void ListsController::call(SafePointer<Contact> contact) {
   append(String::format("Call: {}"_s, contact->toString()));
}

void ListsController::choose() {
   append(String::format("Chosen row: {}"_s, mData->dChosen.get()));
}

void ListsController::chooseParts() {
   append(String::format("Checked: {}"_s, String::join(", "_s, mData->dParts.get())));
}

void ListsController::add() {
   ++mData->dAdded;
   mData->dPeople->add(Contact(String::format("New person {}"_s, mData->dAdded), "Delhi"_s));
   append("Model: one added"_s);
}

void ListsController::remove() {
   const sint chosen = mData->dChosen.get();

   if (chosen < 0_si || chosen >= mData->dPeople->size()) {
      append("Model: nothing chosen to remove"_s);
      return;
   }
   mData->dPeople->removeAt(chosen);
   append("Model: the chosen one removed"_s);
}

void ListsController::rename() {
   if (mData->dPeople->size() == 0_si) {
      return;
   }
   Contact first = mData->dPeople->get(0_si);

   first.nameProperty().set(first.nameProperty().get() + "!"_s);
   append("Item: the first one renamed"_s);
}

void ListsController::moveCity() {
   if (mData->dPeople->size() == 0_si) {
      return;
   }
   Contact first = mData->dPeople->get(0_si);

   first.setCity(first.city().equals("Goa"_s) ? "Mysuru"_s : "Goa"_s);
   mData->dPeople->set(0_si, first);
   append("Model: the first one moved"_s);
}

void ListsController::fill() {
   for (sint i = 0_si; i < 500_si; ++i) {
      mData->dPeople->add(Contact(String::format("Person {}"_s, i), String::format("City {}"_s, i)));
   }
   append("Model: five hundred added"_s);
}

void ListsController::resetValues() {
   mData->people();
   mData->dAdded = 0_si;
   mData->dChosen.set(1_si);
   mData->dView.set(0_si);
   mData->dParts.set(Array<String>::of("json"_s, "xml"_s));
   mData->dFamily.set(mData->dFirstFamily);
}
} // namespace com::example::ui::declarative
