/*
 * Fork/join task ForkJoinDemo sums a range with.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_CONCURRENT_EXECUTORS_SUMTASK_HPP
#define COM_EXAMPLE_CONCURRENT_EXECUTORS_SUMTASK_HPP

#include "com/srishticpp/concurrent/RecursiveTask.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::concurrent::executors {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::concurrent::RecursiveTask;
/// @endcond

/**
 * @brief Sums the inclusive integer range [lo, hi] on the fork/join workers.
 *
 * Small ranges are summed directly; larger ranges split in half and run the
 * two halves concurrently. Async fork() requires each subtask to be owned by
 * a SafePointer so the worker can keep it alive until join() observes
 * completion. The bounds live in a private Data holder and never change after
 * construction.
 *
 * @since SCPP1.0
 */
class SumTask final : public RecursiveTask<Integer> {
public:

   /**
    * @brief Creates a task for the range [lo, hi].
    *
    * @param lo the first value to add
    * @param hi the last value to add
    */
   SumTask(sint lo, sint hi);

   /**
    * @brief Releases this task's state.
    */
   ~SumTask() override;

protected:

   /**
    * @brief Sums the range, splitting it when it is larger than three values.
    *
    * @return the sum of every integer from lo to hi
    */
   Integer compute() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::concurrent::executors

#endif // COM_EXAMPLE_CONCURRENT_EXECUTORS_SUMTASK_HPP
