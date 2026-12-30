// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Workflow: compose steps, retry a flaky one, fan out in parallel,
// compensate on failure, and hand the run to code that consumes a framework
// Future.
#include "com/srishticpp/concurrent/Executors.hpp"
#include "com/srishticpp/concurrent/Future.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/workflow/ActivityStep.hpp"
#include "com/srishticpp/workflow/RetryPolicy.hpp"
#include "com/srishticpp/workflow/Workflow.hpp"
#include "com/srishticpp/workflow/WorkflowBuilder.hpp"
#include "com/srishticpp/workflow/WorkflowExecution.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::workflow;

namespace com::example::workflow {

/// Runs one checkout workflow synchronously, asynchronously, as a restart, and failing.
class WorkflowCheckoutDemo {
public:
   static void main(sunused const Array<String>& args) {
      const Workflow checkout = buildCheckout();

      // 1. Run it on the calling thread. The retry step absorbs two failures.
      WorkflowContext context = WorkflowContext::create("checkout"_s, "run-1"_s);

      report("sync run"_s, checkout.execute(context));
      System::out.println("  chargeId = "_s
                          + context.getString("chargeId"_s, "<none>"_s));

      // 2. Run it asynchronously and wait through the framework Future.
      WorkflowContext asyncContext = WorkflowContext::create("checkout"_s, "run-2"_s);

      asyncContext.setExecutor(Executors::newFixedThreadPool(2_si));

      WorkflowExecution execution = checkout.start(asyncContext);

      report("async run (via Future)"_s, awaitThroughFuture(execution.asFuture()));
      asyncContext.getExecutor()->shutdown();

      // 3. Restart: steps the context already records as completed are skipped.
      report("restart"_s, checkout.restart(context));

      // 4. A failing step rolls back what already completed.
      const Workflow failing =
         WorkflowBuilder::named("checkout-failing"_s)
         .step(reserveStock())
         .action("charge-card"_s, Function<void(WorkflowContext)>(
                    [](WorkflowContext runContext) {
            (void)runContext;
            throw IllegalStateException("card declined"_s);
         }))
         .compensateOnFailure(true)
         .build();

      const WorkflowResult failed = failing.execute();

      report("failing run"_s, failed);
      System::out.println("  failure = "_s + failed.getFailure().getMessage());
   }

private:
   /** Prints a result and each of its direct children, one line apiece. */
   static void report(const String& title, const WorkflowResult& result) {
      System::out.println(title + ": "_s + WorkflowStatus::name(result.getStatus()));

      const Array<WorkflowResult> steps = result.getStepResults();

      for (sint i = 0_si; i < steps.length(); ++i) {
         System::out.formatln(
            "  {} -> {} (attempts={})"_s,
            steps[i].getName(), WorkflowStatus::name(steps[i].getStatus()), steps[i].getAttemptCount());
      }
   }

   /**
    * Takes the run as a plain framework future. Nothing here knows about workflows
    * — that is the point of `WorkflowExecution::asFuture()`.
    */
   static WorkflowResult awaitThroughFuture(Future<WorkflowResult> future) {
      return(future.get(Duration::ofSeconds(10_sl)));
   }

   /** Reserves stock, and knows how to release it again if a later step fails. */
   static SafePointer<WorkflowStep> reserveStock() {
      SafePointer<ActivityStep> step =
         SafePointer<ActivityStep>::create("reserve-stock"_s,
                                           Function<Any(WorkflowContext)>(
                                              [](WorkflowContext context) {
            context.putLong("reservationId"_s, 4711_sl);
            return(Any::of("reserved"_s));
         }));

      step->setCompensation([](WorkflowContext context) {
            context.remove("reservationId"_s);
            System::out.println("  ..compensated reserve-stock"_s);
         });
      return(SafePointer<WorkflowStep>(step));
   }

   /** Fails its first two attempts, so the retry policy has something to do. */
   static SafePointer<WorkflowStep> flakyCharge() {
      SafePointer<Atomic<sint> > attempts = SafePointer<Atomic<sint> >::create(0_si);

      // The retry wrapper below is registered as "charge-card", and step names
      // must be unique across the whole workflow -- so the wrapped activity needs
      // its own name.
      return(ActivityStep::of("charge-card-attempt"_s,
                              Function<Any(WorkflowContext)>([attempts](WorkflowContext context) {
            SafePointer<Atomic<sint> > counter = attempts;

            if (counter->incrementAndGet() < 3_si) {
               throw IllegalStateException("payment gateway is warming up"_s);
            }
            context.putString("chargeId"_s, "ch_1001"_s);
            return (Any::of("charged"_s));
         })));
   }

   /** Builds the checkout: reserve, a retried charge, then email and SMS in parallel. */
   static Workflow buildCheckout() {
      Array<SafePointer<WorkflowStep> > notifications = Array<SafePointer<WorkflowStep> >::filled(2_si);

      notifications[0_si] =
         ActivityStep::ofRunnable("send-email"_s,
                                  Function<void(WorkflowContext)>([](WorkflowContext context) {
            context.putBoolean("emailSent"_s, true);
         }));
      notifications[1_si] =
         ActivityStep::ofRunnable("send-sms"_s,
                                  Function<void(WorkflowContext)>([](WorkflowContext context) {
            context.putBoolean("smsSent"_s, true);
         }));

      return(WorkflowBuilder::named("checkout"_s)
             .step(reserveStock())
             .retry("charge-card"_s,
                    flakyCharge(),
                    RetryPolicy::of(4_si,
                                    Duration::ofMillis(20_sl),
                                    2.0,
                                    Duration::ofMillis(200_sl)))
             .parallel("notify"_s, notifications)
             .compensateOnFailure(true)
             .timeout(Duration::ofSeconds(30_sl))
             .build());
   }
};
} // namespace com::example::workflow

SRISHTI_MAIN(com::example::workflow::WorkflowCheckoutDemo)
