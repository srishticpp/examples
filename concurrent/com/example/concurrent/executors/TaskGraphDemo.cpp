// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: scheduling dependent work with a task graph.
//
// A TaskGraph models work as nodes with dependency edges; the executor runs them
// in dependency order, in parallel where it can. You build the graph with
// TaskGraphBuilder (addNode + dependsOn), then TaskGraphExecutor::execute runs
// it and returns a TaskGraphResult snapshot of each node's outcome. Here two
// independent nodes feed a third that combines their results -- "a" and "b" run
// first (concurrently), then "sum" runs once both are done.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/Callable.hpp"
#include "com/srishticpp/concurrent/TaskGraphBuilder.hpp"
#include "com/srishticpp/concurrent/TaskGraphExecutor.hpp"
#include "com/srishticpp/concurrent/TaskGraphResult.hpp"
#include "com/srishticpp/concurrent/TaskNode.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::executors {

class TaskGraphDemo {
public:
   static void main(sunused const Array<String>& args) {
      TaskGraphBuilder builder;

      // Two independent producers.
      TaskNode<Integer> a = builder.addNode<Integer>(
         "a"_s, Callable<Integer>::of([] {
            return(Integer(2_si));
         }));
      TaskNode<Integer> b = builder.addNode<Integer>(
         "b"_s, Callable<Integer>::of([] {
            return(Integer(3_si));
         }));

      // A consumer that combines them. Node handles share backing, so by the time
      // "sum" runs (after its dependencies) a.getResult()/b.getResult() are ready.
      TaskNode<Integer> sum = builder.addNode<Integer>(
         "sum"_s, Callable<Integer>::of([a, b] {
            return(Integer(a.getResult().intValue() + b.getResult().intValue()));
         }));

      TaskGraph graph = builder.dependsOn("sum"_s, "a"_s)
                        .dependsOn("sum"_s, "b"_s)
                        .build();

      TaskGraphExecutor executor;
      TaskGraphResult   result = executor.execute(graph);

      System::out.println("nodes completed = "_s +
                          result.getCompletedNodeIds().length());
      System::out.println("sum = "_s + result.getResult(sum).intValue());
   }
};
} // namespace com::example::concurrent::executors

SRISHTI_MAIN(com::example::concurrent::executors::TaskGraphDemo)
