// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomerDirectory.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The customer management example's model.
 */
#include "com/example/uimarkup/customers/CustomerDirectory.hpp"

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/IndexOutOfBoundsException.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"

namespace com::example::uimarkup::customers {
using com::srishticpp::ui::UiStrings;

struct CustomerDirectory::Data {
   DynamicArray<Customer> dRows;
};

CustomerDirectory::CustomerDirectory() : mData(SafePointer<Data>::create()) {
}

sint CustomerDirectory::rowCount() const {
   return(mData->dRows.size());
}

sint CustomerDirectory::columnCount() const {
   return(COLUMN_COUNT);
}

String CustomerDirectory::columnName(sint column) const {
   const Array<String> keys = Array<String>::of("customers.column.name"_s, "customers.column.email"_s,
                                                "customers.column.city"_s, "customers.column.status"_s,
                                                "customers.column.actions"_s);

   if (column < 0_si || column >= COLUMN_COUNT) {
      throw IndexOutOfBoundsException(String::format("Column out of range [column={}, count={}]"_s, column,
                                                     COLUMN_COUNT));
   }
   return(UiStrings::of(keys[column]));
}

Customer CustomerDirectory::get(sint row, sint column) const {
   if (column < 0_si || column >= COLUMN_COUNT) {
      throw IndexOutOfBoundsException(String::format("Column out of range [column={}, count={}]"_s, column,
                                                     COLUMN_COUNT));
   }
   return(customerAt(row));
}

Customer CustomerDirectory::customerAt(sint row) const {
   if (row < 0_si || row >= mData->dRows.size()) {
      throw IndexOutOfBoundsException(String::format("Row out of range [row={}, count={}]"_s, row,
                                                     mData->dRows.size()));
   }
   return(mData->dRows[row]);
}

sint CustomerDirectory::indexOf(const Customer& customer) const {
   for (sint i = 0_si; i < mData->dRows.size(); ++i) {
      if (mData->dRows[i].equals(customer)) {
         return(i);
      }
   }
   return(-1_si);
}

void CustomerDirectory::insert(sint row, const Customer& customer) {
   if (row < 0_si || row > mData->dRows.size()) {
      throw IndexOutOfBoundsException(String::format("Row out of range [row={}, count={}]"_s, row,
                                                     mData->dRows.size()));
   }
   customer.requireNonNull("customer");
   requireChangeable();
   (void)mData->dRows.insert(row, customer);
   fireRowsInserted(row, 1_si);
}

sint CustomerDirectory::add(const Customer& customer) {
   const sint row = mData->dRows.size();

   insert(row, customer);
   return(row);
}

Customer CustomerDirectory::removeAt(sint row) {
   const Customer removed = customerAt(row);

   requireChangeable();
   (void)mData->dRows.removeAt(row);
   fireRowsRemoved(row, 1_si);
   return(removed);
}

void CustomerDirectory::changed(sint row) {
   (void)customerAt(row);
   requireChangeable();
   fireRowsChanged(row, 1_si);
}

void CustomerDirectory::changedAll() {
   if (mData->dRows.size() > 0_si) {
      requireChangeable();
      fireRowsChanged(0_si, mData->dRows.size());
   }
}

SafePointer<CustomerDirectory> CustomerDirectory::sample() {
   SafePointer<CustomerDirectory> directory = SafePointer<CustomerDirectory>::create();

   (void)directory->add(Customer("Amara Okafor"_s, "amara.okafor@example.com"_s, "Lagos"_s, true));
   (void)directory->add(Customer("Bilal Haddad"_s, "bilal.haddad@example.com"_s, "Beirut"_s, true));
   (void)directory->add(Customer("Chen Wei"_s, "chen.wei@example.com"_s, "Chengdu"_s, false));
   (void)directory->add(Customer("Daniela Ruiz"_s, "daniela.ruiz@example.com"_s, "Valencia"_s, true));
   (void)directory->add(Customer("Emil Lindqvist"_s, "emil.lindqvist@example.com"_s, "Uppsala"_s, true));
   (void)directory->add(Customer("Fatima Zahra"_s, "fatima.zahra@example.com"_s, "Rabat"_s, false));
   (void)directory->add(Customer("Gopal Rao"_s, "gopal.rao@example.com"_s, "Hyderabad"_s, true));
   (void)directory->add(Customer("Hana Sato"_s, "hana.sato@example.com"_s, "Sapporo"_s, true));
   return(directory);
}

sbool CustomerDirectory::equals(const Object& other) const {
   return(this == &other);
}

HashCode CustomerDirectory::hashCode() const {
   if (isNull()) {
      return(HashCode::ZERO);
   }
   return(HashCode(static_cast<sulong>(System::identityHashCode(*this))));
}

sbool CustomerDirectory::isNull() const {
   return(!mData);
}

String CustomerDirectory::toString() const {
   return(isNull() ? "CustomerDirectory[null]"_s : String::format("CustomerDirectory[rows={}]"_s, rowCount()));
}

ObjectIdentity CustomerDirectory::objectIdentity() const {
   return(ObjectIdentity::ofStorage(mData));
}
} // namespace com::example::uimarkup::customers
