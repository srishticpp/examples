// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: producer/consumer with a blocking queue.
//
// `ArrayBlockingQueue` mirrors java.util.concurrent.ArrayBlockingQueue: a
// bounded FIFO queue where put() blocks when full and take() blocks when empty.
// This is the textbook way to hand work from producer threads to consumer
// threads without manual locking -- the same role BlockingQueue plays in
// java.util.concurrent. The queue is a collection type; the threads driving it
// come from `concurrent`, which is why the example sits here rather than there.
#include "com/srishticpp/collection/ArrayBlockingQueue.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using com::srishticpp::collection::ArrayBlockingQueue;
using namespace com::srishticpp::lang;

namespace com::example::collection::queues {

class BlockingQueueDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Bounded queue holding at most four items at a time.
      ArrayBlockingQueue<Integer> queue(4_si);

      constexpr sint kItems = 10_si;
      // Sentinel value the producer sends last to tell the consumer to stop.
      constexpr sint kPoison = -1_si;
      Atomic<sint>   consumedSum{ 0_si };

      // Producer: puts 1..10, blocking when the queue is full, then a poison pill.
      SafePointer<Thread> producer = Thread::of([&] {
            for (sint i = 1_si; i <= kItems; ++i) {
               queue.put(Integer(i));
            }
            queue.put(Integer(kPoison));
         });

      // Consumer: takes items (blocking when empty) until it sees the poison pill.
      SafePointer<Thread> consumer = Thread::of([&] {
            while (true) {
               Integer item = queue.take();
               if (item.intValue() == kPoison) {
                  break; // poison pill -> drain finished, loop terminates
               }
               consumedSum.addAndGet(item.intValue());
            }
         });

      producer->start();
      consumer->start();

      // Joining both threads guarantees the program terminates.
      producer->join();
      consumer->join();

      System::out.println("consumed sum 1..10 = "_s + consumedSum.get());
   }
};
} // namespace com::example::collection::queues

SRISHTI_MAIN(com::example::collection::queues::BlockingQueueDemo)
