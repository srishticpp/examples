// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the markup playground: its handlers, injection points and initializer.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_LOADER_PLAYGROUNDCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_LOADER_PLAYGROUNDCONTROLLER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/event/ActionEvent.hpp"
#include "com/srishticpp/ui/event/Event.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::loader {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::event::ActionEvent;
using com::srishticpp::ui::event::Event;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The playground's controller. The document names it with `s:controller`; the loader creates it, sets the two
 * components whose `s:id` names an injection point, connects each button's `onAction` to a handler, and calls
 * `initialize` last. Every handler writes a line to the event log, so what the reader does shows on screen. It derives
 * `DefaultObject`, which implements `Object`'s four methods: a class deriving `Object` alone is abstract, and the
 * loader could not create it.
 */
class PlaygroundController : public DefaultObject {
public:
   PlaygroundController();

   /// Injection point `log`: the column the event log's lines go into. An injection point has a getter as well as a
   /// setter: a load that fails reads it first, and gives the point back what it held.
   SafePointer<Column> log() const;

   /// Sets injection point `log`.
   void setLog(SafePointer<Column> log);

   /// Injection point `optional`: the button Toggle enables and disables.
   SafePointer<Button> optional() const;

   /// Sets injection point `optional`.
   void setOptional(SafePointer<Button> optional);

   /// Handler of Save: takes nothing.
   void save();

   /// Handler of Cancel: takes the ActionEvent, whose command id the document set.
   void cancelled(SafePointer<ActionEvent> event);

   /// Handler of Optional, which a disabled button never calls.
   void optionalPressed();

   /// Handler of "Fire Optional from code": takes the event as an Event, and calls Optional's fire() -- which a
   /// disabled Optional ignores.
   void fireOptional(SafePointer<Event> event);

   /// Handler of "Press Optional for accessibility": the press a screen reader makes, refused by a disabled button.
   void pressOptionalAccessibly();

   /// Handler of Toggle: enables or disables Optional.
   void toggle();

   /// Handler of the buttons in the window's strip and rail, which the document puts there through slots: logs the
   /// command id each one's ActionEvent carries.
   void areaPressed(SafePointer<ActionEvent> event);

   /// Handler of Reset: empties the log and enables Optional again.
   void reset();

   /// The initializer: runs once the view is built and wired.
   void initialize(const LoadedUi& loaded);

private:
   struct Data;

   /// Adds a line to the event log, dropping the oldest past its length.
   void append(const String& line);

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::loader

#endif // COM_EXAMPLE_UIMARKUP_LOADER_PLAYGROUNDCONTROLLER_HPP
