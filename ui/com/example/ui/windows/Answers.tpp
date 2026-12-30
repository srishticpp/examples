// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Answers: the template body of Answers::report.
#pragma once

namespace com::example::ui::windows {

template<typename T>
void Answers::report(SafePointer<SrishtiWindow> shell, const String& caption, CompletableFuture<T> chosen,
                     Function<String(T)> written) {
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

   // The thread only waits and posts back; nothing joins it, so it is let go.
   waiting->start();
   waiting->detach();
}
} // namespace com::example::ui::windows
