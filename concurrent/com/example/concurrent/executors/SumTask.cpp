/*
 * Fork/join task ForkJoinDemo sums a range with.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/concurrent/executors/SumTask.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"

namespace com::example::concurrent::executors {

struct SumTask::Data {
   sint dLo { 0_si };
   sint dHi { 0_si };
};

SumTask::SumTask(sint lo, sint hi)
   : mData(SafePointer<Data>::create()) {
   mData->dLo = lo;
   mData->dHi = hi;
}

SumTask::~SumTask() = default;

Integer SumTask::compute() {
   const sint lo = mData->dLo;
   const sint hi = mData->dHi;

   if (hi - lo <= 2_si) { // base case: small enough to add inline
      sint total = 0_si;
      for (sint i = lo; i <= hi; ++i) {
         total += i;
      }
      return(Integer(total));
   }
   const sint           mid   = lo + (hi - lo) / 2_si;
   SafePointer<SumTask> left  = SafePointer<SumTask>::create(lo, mid);
   SafePointer<SumTask> right = SafePointer<SumTask>::create(mid + 1_si, hi);

   left->fork();                                  // schedule the left half asynchronously
   const Integer rightSum = right->fork().join(); // run + wait on the right half
   const Integer leftSum  = left->join();         // wait on the left half
   return(Integer(leftSum.intValue() + rightSum.intValue()));
}
} // namespace com::example::concurrent::executors
