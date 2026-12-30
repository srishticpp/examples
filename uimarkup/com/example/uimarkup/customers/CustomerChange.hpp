// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomerChange.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: One undoable change to the customer directory: an addition, a removal or an edit.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERCHANGE_HPP
#define COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERCHANGE_HPP

#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/undo/UndoCommand.hpp"

namespace com::example::uimarkup::customers {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::undo::UndoCommand;
/// @endcond

/**
 * One undoable change to the customer directory, as the two functions that make and unmake it. The controller builds
 * each from what the change needs -- the customer and where it stood, or a field's values before and after -- and
 * reaches the directory through a weak handle, as an `UndoCommand` must: a function whose directory has gone answers
 * `false` and changes nothing.
 */
class CustomerChange final : public UndoCommand {
public:

   /**
    * A change named by the message @p key over @p name (`customers.change.delete` and `"Chen Wei"`: "Delete Chen
    * Wei"), made by @p apply and unmade by @p revert. The name is worded when it is asked for, so the history reads
    * in the language in force rather than the one the change was made in.
    * @param key The message key of what the change is, for the Undo and Redo menu items and the status line.
    * @param name The customer the change is to, filled into the message.
    * @param apply Makes the change; answers `false`, having changed nothing, when it cannot.
    * @param revert Unmakes it; answers `false`, having changed nothing, when it cannot.
    */
   CustomerChange(const String& key, const String& name, Function<sbool()> apply, Function<sbool()> revert);

   sbool redo() override;

   sbool undo() override;

   /** What the change is, worded now: `"Delete Chen Wei"`, or `"حذف Chen Wei"` in Arabic. */
   String text() const override;

   sbool equals(const Object& other) const override;

   HashCode hashCode() const override;

   sbool isNull() const override;

   String toString() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::customers

#endif // COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERCHANGE_HPP
