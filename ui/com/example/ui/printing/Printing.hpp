// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: how PrintDemo reports what a print, preview, page setup or save dialog answered.
#pragma once

#ifndef COM_EXAMPLE_UI_PRINTING_PRINTING_HPP
#define COM_EXAMPLE_UI_PRINTING_PRINTING_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::printing {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using com::srishticpp::concurrent::CompletableFuture;
/// @endcond

/**
 * @brief What the window does with an answer: says in the status bar what a
 *        printing future answered, without the UI thread ever waiting for it.
 *
 * A static-only helper: it holds no state.
 */
class Printing final {
public:
   Printing() = delete;

   /**
    * @brief Says in the status bar what @p future answered, read on a worker so the UI thread never waits.
    * @param shell the window whose status line is written, on its own UI thread
    * @param caption the action the answer belongs to, such as "Print"
    * @param future the platform's answer, still pending
    * @param written turns the answer into the words shown; a failure reads "failed"
    */
   template<typename T>
   static void answer(SafePointer<SrishtiWindow> shell, const String& caption, CompletableFuture<T> future,
                      Function<String(T)> written);
};
} // namespace com::example::ui::printing

#include "com/example/ui/printing/Printing.tpp"
#endif // COM_EXAMPLE_UI_PRINTING_PRINTING_HPP
