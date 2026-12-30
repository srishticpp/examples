// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti speech: listen for one sentence at the microphone from a console program and print what was said.
#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/speech/SpeechRecognizer.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::speech;
using com::srishticpp::concurrent::CountDownLatch;
using com::srishticpp::time::Duration;

namespace com::example::speech {

/// Prints the system recognizer's guesses while a sentence is said, then the sentence it heard.
class DictateDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Ask first: where there is no recognizer (Android and Linux today) a recognizer refuses to start with
      // UnsupportedOperationException rather than listening to nothing.
      if (!SpeechRecognizer::isSupported()) {
         System::out.println("No speech recognizer on this system."_s);
         return;
      }
      SpeechRecognizer recognizer;

      if (!recognizer.setLanguage("en"_s)) {
         System::out.println("No English recognizer is installed; listening in the system's default language."_s);
      }
      System::out.println(recognizer.isOnDevice() ? "Recognized on this device."_s :
                          "This language is recognized remotely, which this program does not allow."_s);
      // Handlers run on the module's speech thread; the latch hands the outcome back to this one.
      CountDownLatch done(1_sl);

      recognizer.setPartialResultHandler(Function<void(String)>([](String guess) {
            System::out.println("  ... "_s + guess);
         }));
      recognizer.setResultHandler(Function<void(String)>([](String text) {
            System::out.println("Heard: "_s + text);
         }));
      recognizer.setErrorHandler(Function<void(RecognitionError, String)>([](RecognitionError, String why) {
            System::out.println("Could not listen: "_s + why);
         }));
      // READY again after the result, an error, or stop(): one sentence is all this program asks for.
      recognizer.setStateHandler(Function<void(RecognitionState)>([done](RecognitionState now) mutable {
            if (now == RecognitionState::READY) {
               done.countDown();
            }
         }));
      System::out.println("Say a sentence."_s);
      recognizer.start();
      if (!done.await(Duration::ofSeconds(20_sl))) {
         System::out.println("Nothing heard within 20 seconds; stopping."_s);
         recognizer.stop();
         (void)done.await(Duration::ofSeconds(5_sl));
      }
   }
};
} // namespace com::example::speech

SRISHTI_MAIN(com::example::speech::DictateDemo)
