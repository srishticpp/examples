// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Answers: how DesktopFeaturesDemo reports what a dialog answered without blocking the UI thread on its future.
#pragma once

#ifndef COM_EXAMPLE_UI_WINDOWS_ANSWERS_HPP
#define COM_EXAMPLE_UI_WINDOWS_ANSWERS_HPP

#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::windows {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
/// @endcond

/** @brief Says in the status bar what a dialog answered, without blocking the UI thread on its future. */
class Answers final {
public:

   /**
    * @brief Waits for @p chosen on a thread of its own, then writes "caption -> answer" into the status bar.
    *
    * @param shell the window whose status bar shows the answer
    * @param caption what was asked
    * @param chosen the dialog's answer, still to come
    * @param written turns the answer into text; a dialog that fails reads as "dismissed"
    */
   template<typename T>
   static void report(SafePointer<SrishtiWindow> shell, const String& caption, CompletableFuture<T> chosen,
                      Function<String(T)> written);
};
} // namespace com::example::ui::windows

#include "com/example/ui/windows/Answers.tpp"
#endif // COM_EXAMPLE_UI_WINDOWS_ANSWERS_HPP
