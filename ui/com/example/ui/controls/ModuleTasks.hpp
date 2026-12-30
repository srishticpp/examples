// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: what the round 9 playground's module tabs share -- a button, work on a thread of its own, and a line
// for the log written from that thread.
#pragma once
#ifndef COM_EXAMPLE_UI_CONTROLS_MODULETASKS_HPP
#define COM_EXAMPLE_UI_CONTROLS_MODULETASKS_HPP

#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {
/// @cond INTERNAL
using com::srishticpp::lang::Function;
using com::srishticpp::lang::SafePointer;
using com::srishticpp::lang::String;
using com::srishticpp::lang::Throwable;
using com::srishticpp::lang::WeakPointer;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::LogView;
using com::srishticpp::ui::event::EventQueue;
/// @endcond

/**
 * Helpers for the tabs that drive the oauth, biometric, serial and bluetooth modules. Their calls wait -- on a browser
 * sign-in, a Windows Hello prompt, a serial read or a radio -- so each runs on a daemon thread of its own and hands what
 * it found back to the UI thread, which alone touches the controls. Nothing here outlives the window: a line reported
 * after the log has gone, or after the application stopped, is dropped.
 */
class ModuleTasks final {
public:
   ModuleTasks() = delete;

   /** A button that runs @p action when pressed. */
   static SafePointer<Button> button(const String& text, Function<void()> action);

   /** Runs @p work on a daemon thread of its own; a failure that escapes it is reported to @p log. */
   static void run(EventQueue queue, WeakPointer<LogView> log, Function<void()> work);

   /** Runs @p task on the UI thread of @p queue, from any thread; nothing once the application has stopped. */
   static void later(EventQueue queue, Function<void()> task);

   /** Appends @p line to @p log on the UI thread, from any thread. */
   static void report(EventQueue queue, WeakPointer<LogView> log, const String& line);

   /**
    * What went wrong, in a line: the cause's message for a future that failed (an `ExecutionException` wraps the
    * module's own exception), the failure's own message otherwise.
    */
   static String reasonOf(const Throwable& failure);
};
} // namespace com::example::ui::controls
#endif
