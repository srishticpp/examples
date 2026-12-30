// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti biometric: ask whether the device can verify its owner, then show the system's own prompt and report how it
// ended -- from a console program, with no window and no event loop. The program never sees a fingerprint, a face or
// a PIN: the system verifies, and answers only whether it did.
#include "com/srishticpp/biometric/BiometricAuthenticator.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::biometric;
using com::srishticpp::concurrent::CompletableFuture;

namespace com::example::biometric {

class BiometricDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Ask first, so the application offers biometric sign-in only where it can work.
      const BiometricAvailability withPin =
         BiometricAuthenticator::availability(BiometricPolicy::BIOMETRIC_OR_DEVICE_CREDENTIAL);
      const BiometricAvailability alone = BiometricAuthenticator::availability(BiometricPolicy::BIOMETRIC_ONLY);

      System::out.println(String::format("sensor: {}"_s, BiometricAuthenticator::nameOf(BiometricAuthenticator::kind())));
      System::out.println(String::format("biometric or PIN: {}"_s, BiometricAuthenticator::nameOf(withPin)));
      // Windows Hello always offers the PIN as well, so a biometric alone is UNSUPPORTED there.
      System::out.println(String::format("biometric alone:  {}"_s, BiometricAuthenticator::nameOf(alone)));
      if (withPin != BiometricAvailability::AVAILABLE) {
         System::out.println("Nothing to verify with: set up Windows Hello, Touch ID or a fingerprint first."_s);
         return;
      }
      // The reason is shown in the system's prompt; on Linux, where fprintd shows nothing, say what to do.
      System::out.println("Verify yourself in the system's prompt (on Linux, touch the fingerprint reader)."_s);
      CompletableFuture<BiometricResult> pending =
         BiometricAuthenticator::authenticate(BiometricRequest("Srishti example: confirm it's you"_s));
      // get() waits for the reader; the future always completes with a result, never an exception.
      const BiometricResult result = pending.get();

      if (result.isSuccess()) {
         System::out.println(String::format("Verified ({})"_s, BiometricResult::nameOf(result.method())));
      } else if (result.outcome() == BiometricOutcome::USER_CANCELLED) {
         System::out.println("You cancelled: nothing more to say."_s);
      } else {
         System::out.println(String::format("Not verified: {}"_s, result));
      }
   }
};
} // namespace com::example::biometric

SRISHTI_MAIN(com::example::biometric::BiometricDemo)
