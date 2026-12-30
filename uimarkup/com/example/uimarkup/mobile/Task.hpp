// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: Task.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: A task of the Tasks mobile application: the row its list's item template binds to.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_MOBILE_TASK_HPP
#define COM_EXAMPLE_UIMARKUP_MOBILE_TASK_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::uimarkup::mobile {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * A task: a title, notes and whether it is done. Each is observable, so a row of the list that shows one follows it
 * when the detail page saves. Copies are one task -- a handle onto shared state -- so the copy the list model holds
 * and the one the controller edits are the same task.
 */
class Task : public DefaultObject {
public:
   /// An untitled task that is not done.
   Task();

   /// The null-state task.
   explicit Task(snull);

   /// A task called @p title with @p notes, done or not.
   Task(const String& title, const String& notes, sbool done);

   /// The title the row and the detail page show.
   Property<String> titleProperty() const;

   /// The notes the detail page shows.
   Property<String> notesProperty() const;

   /// Whether it is done: the row's badge shows while it is.
   Property<sbool> doneProperty() const;

   /// Whether @p other is a handle onto this same task: a task is equal only to itself, as in Java.
   sbool equals(const Object& other) const override;

   HashCode hashCode() const override;

   sbool isNull() const override;

   ObjectIdentity objectIdentity() const override;

   String toString() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::mobile

#endif // COM_EXAMPLE_UIMARKUP_MOBILE_TASK_HPP
