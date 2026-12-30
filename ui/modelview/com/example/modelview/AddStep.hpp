/*
 * A person the Tree tab added to a team, taken out again by an undo.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_ADDSTEP_HPP
#define COM_EXAMPLE_MODELVIEW_ADDSTEP_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/DefaultTreeModel.hpp"
#include "com/srishticpp/ui/undo/UndoCommand.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::DefaultTreeModel;
/// @endcond

/**
 * @brief A person added to a team in the Tree tab, taken out again by an undo.
 *
 * @details The model is held weakly: a step outliving it, or finding the team gone or the person already back,
 * answers `false` and changes nothing.
 *
 * @par Usage
 * @code
 *   staff->add(team, name);
 *   tree->undoStack()->record(SafePointer<UndoCommand>(SafePointer<AddStep>::create(staffHeld, team, name)));
 * @endcode
 *
 * @since SCPP1.0
 */
class AddStep final : public com::srishticpp::ui::undo::UndoCommand {
public:

   /**
    * @brief A step for @p person, added under @p team.
    * @param staff The model the person was added to.
    * @param team The team the person was added under.
    * @param person The person added.
    */
   AddStep(WeakPointer<DefaultTreeModel<String> > staff, String team, String person);

   ~AddStep() override;

   /// Adds the person again.
   sbool redo() override;

   /// Takes the person out.
   sbool undo() override;

   /// "add" and the person's name.
   String text() const override;

private:
   /// The model, the team and the person.
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::modelview

#endif // COM_EXAMPLE_MODELVIEW_ADDSTEP_HPP
