/*
 * Thread subclass ThreadDemo runs to bump a shared counter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/concurrent/threads/Counter.hpp"

namespace com::example::concurrent::threads {

Counter::Counter(Atomic<sint>& shared)
   : mShared(shared) {
}

void Counter::run() {
   for (sint i = 0_si; i < 1000_si; ++i) {
      mShared.incrementAndGet();
   }
}
} // namespace com::example::concurrent::threads
