// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: what the round 9 playground's module tabs share.
#include "com/example/ui/controls/ModuleTasks.hpp"

#include "com/srishticpp/concurrent/ExecutionException.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::event;
using com::srishticpp::concurrent::ExecutionException;

namespace com::example::ui::controls {

SafePointer<Button> ModuleTasks::button(const String& text, Function<void()> action) {
   SafePointer<Button> made = SafePointer<Button>::create(text);

   (void)made->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>([action](SafePointer<Event>)
                                                                                      mutable {
         action.apply();
      }));
   return(made);
}

void ModuleTasks::run(EventQueue queue, WeakPointer<LogView> log, Function<void()> work) {
   SafePointer<Thread> worker = Thread::of([queue, log, work]() mutable {
         try {
            work.apply();
         } catch (const Throwable& failure) {
            report(queue, log, String::format("Failed: {}"_s, reasonOf(failure)));
         }
      });

   worker->setDaemon(true);   // a sign-in or a scan still waiting at exit is not worth waiting for
   worker->start();
   worker->detach();
}

void ModuleTasks::later(EventQueue queue, Function<void()> task) {
   try {
      queue.invokeLater(task);
   } catch (const IllegalStateException&) {
      // The application has stopped: there is nothing left to show it in.
   }
}

void ModuleTasks::report(EventQueue queue, WeakPointer<LogView> log, const String& line) {
   later(queue, Function<void()>([log, line]() {
         SafePointer<LogView> shown = log.lock();

         if (shown) {
            shown->append(line);
         }
      }));
}

String ModuleTasks::reasonOf(const Throwable& failure) {
   const ExecutionException *wrapped = dynamic_cast<const ExecutionException *>(&failure);

   if (wrapped != null && !wrapped->getCause().isNull()) {
      return(wrapped->getCause().getMessage());
   }
   return(failure.getMessage());
}
} // namespace com::example::ui::controls
