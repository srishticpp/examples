// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the worker that waits on a printing future and posts its answer back to the window.
#pragma once

#ifndef COM_EXAMPLE_UI_PRINTING_PRINTING_TPP
#define COM_EXAMPLE_UI_PRINTING_PRINTING_TPP

#include "com/srishticpp/lang/Thread.hpp"

namespace com::example::ui::printing {

template<typename T>
void Printing::answer(SafePointer<SrishtiWindow> shell, const String& caption, CompletableFuture<T> future,
                      Function<String(T)> written) {
   com::srishticpp::ui::event::EventQueue owner = com::srishticpp::ui::event::EventQueue::current();
   SafePointer<Thread> waiting = Thread::of([shell, caption, future, written, owner]() mutable {
         String said("failed"_s);

         try {
            said = written.apply(future.get());
         } catch (const Throwable&) {
            // A panel that could not be shown, or a platform that does not print, reads as a failure.
         }
         owner.invokeLater(Function<void()>([shell, caption, said]() mutable {
            shell->setStatusText(caption + "  ->  "_s + said);
         }));
      });

   waiting->start();
   waiting->detach();
}
} // namespace com::example::ui::printing

#endif // COM_EXAMPLE_UI_PRINTING_PRINTING_TPP
