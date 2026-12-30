/*
 * Thread subclass ThreadDemo runs to bump a shared counter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_CONCURRENT_THREADS_COUNTER_HPP
#define COM_EXAMPLE_CONCURRENT_THREADS_COUNTER_HPP

#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::concurrent::threads {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A thread defined by subclassing: run() adds 1000 to a shared counter.
 *
 * This is Java's `class Counter extends Thread { public void run() {...} }`.
 * A started thread is owned by a SafePointer, so ThreadDemo makes it with
 * `SafePointer<Counter>::create(total)`. It holds a reference to the caller's
 * counter, so the counter must outlive the thread; ThreadDemo join()s before
 * the counter goes out of scope.
 *
 * @since SCPP1.0
 */
class Counter : public Thread {
public:

   /**
    * @brief Creates a thread that will increment the given counter.
    *
    * @param shared the counter to increment; must outlive this thread
    */
   explicit Counter(Atomic<sint>& shared);

   /**
    * @brief The thread body: increments the counter 1000 times.
    */
   void run() override;

private:
   // Per-thread link to state the caller owns, not shared value state, so it
   // stays outside a Data holder.
   Atomic<sint>& mShared;
};
} // namespace com::example::concurrent::threads

#endif // COM_EXAMPLE_CONCURRENT_THREADS_COUNTER_HPP
