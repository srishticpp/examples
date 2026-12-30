// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: reporting what a dialog answered with, from a worker thread that
// waits on the dialog's future so the UI thread never does.
#pragma once

#ifndef COM_EXAMPLE_UI_DIALOGS_DIALOGANSWERS_HPP
#define COM_EXAMPLE_UI_DIALOGS_DIALOGANSWERS_HPP

#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::dialogs {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::event;
using com::srishticpp::concurrent::CompletableFuture;
/// @endcond

/**
 * @brief Reports what a dialog answered with, whatever the dialog's result type.
 *
 * Holds no state; every member is static.
 */
class DialogAnswers final {
public:

   /**
    * @brief Says in the status bar what a dialog answered with.
    *
    * @details Every dialog here completes a future, and the thread running
    * the dialog is the thread that must not wait on it: a worker waits, and
    * hands what it read back to the queue that owns the window.
    *
    * @param shell the window whose status bar shows the answer
    * @param caption what the dialog was, shown before the answer
    * @param chosen the future the dialog completes
    * @param written turns the dialog's result into text
    */
   template<typename T>
   static void answer(SafePointer<SrishtiWindow> shell, const String& caption,
                      CompletableFuture<T> chosen, Function<String(T)> written);
};
} // namespace com::example::ui::dialogs

#include "com/example/ui/dialogs/DialogAnswers.tpp"
#endif // COM_EXAMPLE_UI_DIALOGS_DIALOGANSWERS_HPP
