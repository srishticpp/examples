// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the template body of DialogAnswers::answer.
#pragma once

#include "com/srishticpp/lang/Thread.hpp"

namespace com::example::ui::dialogs {

template<typename T>
void DialogAnswers::answer(SafePointer<SrishtiWindow> shell, const String& caption,
                           CompletableFuture<T> chosen, Function<String(T)> written) {
   EventQueue          owner   = EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([shell, caption, chosen, written, owner]() mutable {
         String said("dismissed"_s);

         try {
            said = written.apply(chosen.get());
         } catch (const Throwable&) {
            // A dialog that could not complete reads as a dismissal.
         }
         owner.invokeLater(Function<void()>([shell, caption, said]() mutable {
            shell->setStatusText(caption + "  ->  "_s + said);
         }));
      });

   waiting->start();
   waiting->detach();
}
} // namespace com::example::ui::dialogs
