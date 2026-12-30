// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the round 9 playground's Biometric tab.
#include "com/example/ui/controls/BiometricPane.hpp"

#include "com/example/ui/controls/ModuleTasks.hpp"
#include "com/srishticpp/biometric/BiometricAuthenticator.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::biometric;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using com::srishticpp::concurrent::CompletableFuture;

namespace com::example::ui::controls {

SafePointer<Component> BiometricPane::create(SafePointer<LogView> log) {
   SafePointer<Column>     pane    = SafePointer<Column>::create(10.0_sd);
   SafePointer<FormLayout> form    = SafePointer<FormLayout>::create();
   SafePointer<Label>      sensor  = SafePointer<Label>::create(String::EMPTY);
   SafePointer<Label>      withPin = SafePointer<Label>::create(String::EMPTY);
   SafePointer<Label>      alone   = SafePointer<Label>::create(String::EMPTY);
   SafePointer<TextField>  reason  = SafePointer<TextField>::create("Srishti playground: confirm it's you"_s);
   SafePointer<CheckBox>   only    = SafePointer<CheckBox>::create("Biometric only, never the PIN"_s);
   SafePointer<Row>        actions = SafePointer<Row>::create(8.0_sd);
   SafePointer<Label>      note    = SafePointer<Label>::create(
      "The prompt is the system's. On Windows the application cannot close it: Cancel answers the application at "
      "once, and the prompt stays until you dismiss it."_s);
   const EventQueue             queue = EventQueue::current();
   const WeakPointer<LogView>   weakLog(log);
   const WeakPointer<Label>     weakSensor(sensor);
   const WeakPointer<Label>     weakWithPin(withPin);
   const WeakPointer<Label>     weakAlone(alone);
   const WeakPointer<TextField> weakReason(reason);
   const WeakPointer<CheckBox>  weakOnly(only);
   // The request still open, touched on the UI thread alone: Cancel cancels its future.
   SafePointer<DynamicArray<CompletableFuture<BiometricResult> > > pending =
      SafePointer<DynamicArray<CompletableFuture<BiometricResult> > >::create();

   Function<void()> check([weakSensor, weakWithPin, weakAlone]() {
                          SafePointer<Label> kind = weakSensor.lock();
                          SafePointer<Label> pin  = weakWithPin.lock();
                          SafePointer<Label> bare = weakAlone.lock();

                          if (!kind || !pin || !bare) {
                             return;
                          }
                          kind->setText(BiometricAuthenticator::nameOf(BiometricAuthenticator::kind()));
                          const BiometricPolicy either = BiometricPolicy::BIOMETRIC_OR_DEVICE_CREDENTIAL;

                          pin->setText(BiometricAuthenticator::nameOf(BiometricAuthenticator::availability(either)));
                          bare->setText(BiometricAuthenticator::nameOf(BiometricAuthenticator::availability(
                                                                          BiometricPolicy::BIOMETRIC_ONLY)));
         });

   check.apply();
   actions->addChild(ModuleTasks::button("Check again"_s, Function<void()>([check, log]() mutable {
         check.apply();
         log->append("Biometric: availability read again"_s);
      })));
   actions->addChild(ModuleTasks::button("Verify"_s, Function<void()>([queue, weakLog, weakReason, weakOnly, pending,
                                                                       log]() mutable {
         SafePointer<TextField> text   = weakReason.lock();
         SafePointer<CheckBox>  strict = weakOnly.lock();

         if (!text || !strict) {
            return;
         }
         const BiometricPolicy policy = strict->isSelected() ? BiometricPolicy::BIOMETRIC_ONLY :
                                        BiometricPolicy::BIOMETRIC_OR_DEVICE_CREDENTIAL;
         const String said = text->text().isEmpty() ? "Confirm it's you"_s : text->text();
         // A second request while one is open is answered BUSY: one system prompt at a time.
         CompletableFuture<BiometricResult> asked =
            BiometricAuthenticator::authenticate(BiometricRequest(said).withPolicy(policy));

         pending->clear();
         pending->add(asked);
         log->append("Biometric: verify in the system's prompt"_s);
         ModuleTasks::run(queue, weakLog, Function<void()>([queue, weakLog, asked]() mutable {
            // The future always completes with a result, never exceptionally; get() waits for the reader.
            const BiometricResult result = asked.get();

            if (result.isSuccess()) {
               ModuleTasks::report(queue, weakLog, String::format("Biometric: verified ({})"_s,
                                                                  BiometricResult::nameOf(result.method())));
            } else {
               ModuleTasks::report(queue, weakLog, String::format("Biometric: not verified -- {}{}"_s,
                                                                  BiometricResult::nameOf(result.outcome()),
                                                                  result.message().isEmpty() ? String::EMPTY :
                                                                  String::format(": {}"_s, result.message())));
            }
         }));
      })));
   actions->addChild(ModuleTasks::button("Cancel"_s, Function<void()>([pending, log]() mutable {
         sbool open = false;

         if (!pending->isEmpty()) {
            open = !pending.get()[0_si].isDone();
         }
         if (!open) {
            log->append("Biometric: nothing to cancel"_s);
            return;
         }
         (void)pending.get()[0_si].cancel(true);
         log->append("Biometric: cancelled -- the application has its answer"_s);
      })));
   form->addRow("Sensor"_s, sensor);
   form->addRow("Biometric or PIN"_s, withPin);
   form->addRow("Biometric alone"_s, alone);
   form->addRow("Reason shown"_s, reason);
   pane->setLayoutParameters(pane->layoutParameters().withMargin(Insets(12.0_sd)));
   pane->addChild(form);
   pane->addChild(only);
   pane->addChild(actions);
   pane->addChild(note);
   return(pane);
}
} // namespace com::example::ui::controls
