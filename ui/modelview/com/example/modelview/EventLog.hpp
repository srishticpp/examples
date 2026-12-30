/*
 * The playground's log of model events: every change a model fires, newest first.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_EVENTLOG_HPP
#define COM_EXAMPLE_MODELVIEW_EVENTLOG_HPP

#include "com/srishticpp/lang/Object.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/ListView.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground's log of model events: every change a model fires, newest first.
 *
 * @details A list of lines -- itself a view over a `DefaultListModel` -- that
 * each pane adds to as its models fire: what changed, where, and in which
 * pane. It keeps the newest two hundred. Copies share one log.
 *
 * @par Usage
 * @code
 *   EventLog log;
 *   log.note("List"_s, "ListModelEvent[kind=MOVED, first=0, count=1, to=3]"_s);
 *   log.view();   // the list to put in a window
 * @endcode
 *
 * @since SCPP1.0
 */
class EventLog final : public Object {
public:

   /**
    * @brief Makes an empty log.
    * @par Usage
    * @code
    *   EventLog log;
    * @endcode
    */
   EventLog();

   /**
    * @brief Makes the null-state log.
    * @par Usage
    * @code
    *   EventLog(null).isNull();   // true
    * @endcode
    */
   EventLog(snull);

   /** @brief Destroys this handle on the log. */
   ~EventLog() override = default;

   /**
    * @brief The list the log is shown in.
    * @return The view, to put in a window.
    * @throws NullPointerException if this log is null-state.
    * @par Usage
    * @code
    *   panel->addChild(SafePointer<Component>(log.view()));
    * @endcode
    */
   SafePointer<com::srishticpp::ui::control::ListView<String> > view() const;

   /**
    * @brief Adds a line saying what @p where heard: @p what.
    * @param where The pane the change was in.
    * @param what The change, as the event says it.
    * @throws NullPointerException if this log is null-state.
    * @par Usage
    * @code
    *   log.note("Tree"_s, change.toString());
    * @endcode
    */
   void note(const String& where, const String& what);

   /**
    * @brief Whether @p other is a handle on the same log.
    * @param other The object to compare.
    * @return `true` for the same log, or both null-state.
    * @par Usage
    * @code
    *   log.equals(log);   // true
    * @endcode
    */
   sbool equals(const Object& other) const override;

   /**
    * @brief The log's identity as a hash; `HashCode::ZERO` for the null-state log.
    * @return The hash.
    * @par Usage
    * @code
    *   log.hashCode();
    * @endcode
    */
   HashCode hashCode() const override;

   /**
    * @brief Whether this is the null-state log.
    * @return `true` for `EventLog(null)`.
    * @par Usage
    * @code
    *   EventLog(null).isNull();   // true
    * @endcode
    */
   sbool isNull() const override;

   /**
    * @brief How many lines the log holds, for a log of its own.
    * @return For example `EventLog[lines=3]`; `"null"` for the null-state log.
    * @par Usage
    * @code
    *   EventLog().toString();   // "EventLog[lines=0]"
    * @endcode
    */
   String toString() const override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::modelview

#endif
