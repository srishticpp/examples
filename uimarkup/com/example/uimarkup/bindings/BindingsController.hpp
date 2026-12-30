// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: BindingsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the markup bindings playground: the properties its document binds to.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_BINDINGS_BINDINGSCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_BINDINGS_BINDINGSCONTROLLER_HPP

#include "com/example/uimarkup/bindings/Customer.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/ReadOnlyProperty.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::bindings {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The bindings playground's controller. Each property is one the document binds to by name -- `${name}` finds
 * `nameProperty()` -- and every change it makes is written to the event log, so what a binding does shows on screen.
 * The buttons set values from code, swap the customer the path follows, and try a C++ write to a bound label, which
 * the label refuses.
 */
class BindingsController : public DefaultObject {
public:
   BindingsController();

   /// The name the field edits (two-way) and two labels show (one-way, and through the `greeting` converter).
   Property<String> nameProperty();

   /// The volume the slider edits (two-way) and a label shows through the `percent` converter.
   Property<sdouble> volumeProperty();

   /// Whether saving is possible: the check box edits it, the Save button's `enabled` follows it.
   Property<sbool> canSaveProperty();

   /// Whether the details line shows: its `visible` follows it.
   Property<sbool> showDetailsProperty();

   /// A status only the controller sets: read-only to markup, so a field bound to it reads as not editable.
   ReadOnlyProperty<String> statusProperty();

   /// The customer the path `${customer.name}` steps through; null shows the empty string.
   Property<SafePointer<Customer> > customerProperty();

   /// Injection point `log`: the event log's column.
   SafePointer<Column> log() const;

   /// Sets injection point `log`.
   void setLog(SafePointer<Column> log);

   /// Injection point `greeting`: a label bound one way, which `writeBoundLabel()` tries to set from C++.
   SafePointer<Label> greeting() const;

   /// Sets injection point `greeting`.
   void setGreeting(SafePointer<Label> greeting);

   /// Injection point `nameLabel`: the label `takeOutNameLabel()` takes out of the window and puts back.
   SafePointer<Label> nameLabel() const;

   /// Sets injection point `nameLabel`.
   void setNameLabel(SafePointer<Label> label);

   /// Handler of Save, which is enabled only while `canSave` is true.
   void save();

   /// Handler of "Name from code": sets the name; the field and both labels follow.
   void nameFromCode();

   /// Handler of "Volume from code": sets the volume; the slider and its label follow.
   void volumeFromCode();

   /// Handler of "Customer A": moves the path to the first customer.
   void chooseFirstCustomer();

   /// Handler of "Customer B": moves the path to the second customer.
   void chooseSecondCustomer();

   /// Handler of "No customer": a null step, so the path's targets show the empty string.
   void chooseNoCustomer();

   /// Handler of "Write the bound label": a C++ setText on a bound label, refused while it is bound.
   void writeBoundLabel();

   /// Handler of "Take out the name label": out of the window it is unbound, so a C++ write is accepted and the name
   /// no longer reaches it, though the controller still holds it.
   void takeOutNameLabel();

   /// Handler of "Put it back": back in the window it is bound again, showing the name the controller holds now.
   void putBackNameLabel();

   /// Handler of Reset: every value back to its start, and the log emptied.
   void reset();

   /// The initializer: every binding is already made when it runs.
   void initialize(const LoadedUi& loaded);

private:
   struct Data;

   void append(const String& line);
   void observeChanges();

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::bindings

#endif // COM_EXAMPLE_UIMARKUP_BINDINGS_BINDINGSCONTROLLER_HPP
