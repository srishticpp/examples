/*
 * The playground's log line: the last few events, newest first.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_PLAYGROUNDLOG_HPP
#define COM_EXAMPLE_COMPLETENESS_PLAYGROUNDLOG_HPP

#include "com/srishticpp/lang/Object.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/Label.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The line at the bottom of the playground: the last four events, newest first. Copies share one log.
 *
 * @par Usage
 * @code
 *   PlaygroundLog log;
 *   log.note("Clicked"_s);
 *   log.label();   // the label to put in the window
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundLog final : public Object {
public:

   /**
    * @brief Makes an empty log.
    * @par Usage
    * @code
    *   PlaygroundLog log;
    * @endcode
    */
   PlaygroundLog();

   /**
    * @brief Makes the null-state log.
    * @param value `null`.
    */
   PlaygroundLog(snull value);

   /**
    * @brief Adds an event to the log.
    * @param line What happened.
    * @par Usage
    * @code
    *   log.note("Opened a tool window"_s);
    * @endcode
    */
   void note(const String& line);

   /**
    * @brief The label the log is shown in.
    * @return The label.
    */
   SafePointer<com::srishticpp::ui::control::Label> label() const;

   /**
    * @brief Whether two handles are one log.
    * @param other The object compared.
    * @return `true` for the same log.
    */
   sbool equals(const Object& other) const override;

   /**
    * @brief A hash consistent with `equals()`.
    * @return The hash.
    */
   HashCode hashCode() const override;

   /**
    * @brief Whether this is the null-state.
    * @return `true` for `PlaygroundLog(null)`.
    */
   sbool isNull() const override;

   /**
    * @brief Describes the log.
    * @return `PlaygroundLog`, or `null`.
    */
   String toString() const override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_PLAYGROUNDLOG_HPP
