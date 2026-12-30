// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: cancellation for each asynchronous phase of the OAuth playground.
#pragma once
#ifndef COM_EXAMPLE_UI_CONTROLS_OAUTHPANE_TPP
#define COM_EXAMPLE_UI_CONTROLS_OAUTHPANE_TPP

namespace com::example::ui::controls {

template<typename T>
T OAuthPane::SignInAttempt::await(EventQueue queue, Function<CompletableFuture<T>()> start) {
   CompletableFuture<T> future(null);

   queue.invokeAndWait(Function<void()>([this, &future, start]() mutable {
         if (mCancelled) {
            return;
         }
         future  = start.apply();
         mCancel = Function<void()>([future]() mutable {
            (void)future.cancel(true);
         });
      }));
   if (future.isNull()) {
      throwCancelled();
   }
   return(future.get());
}
} // namespace com::example::ui::controls
#endif
