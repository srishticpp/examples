// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Contact.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: A row of the declarative playground's lists page.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_CONTACT_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_CONTACT_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * A person a list shows. The name is observable, so a row that shows it follows it; the city is plain, so a row shows
 * a new one when the model announces that the person changed. Copies are one contact.
 */
class Contact : public DefaultObject {
public:
   Contact();

   explicit Contact(snull);

   Contact(const String& name, const String& city);

   /// The person's name.
   Property<String> nameProperty() const;

   /// Where the person lives.
   String city() const;

   void setCity(String value);

   sbool isNull() const override;

   ObjectIdentity objectIdentity() const override;

   String toString() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_CONTACT_HPP
