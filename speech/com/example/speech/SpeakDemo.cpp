// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti speech: read a sentence aloud from a console program -- no window, no event loop -- and wait for the report.
#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/speech/SpeechSynthesizer.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::speech;
using com::srishticpp::concurrent::CountDownLatch;
using com::srishticpp::time::Duration;

namespace com::example::speech {

class SpeakDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Ask before speaking: where there is no engine (Linux without speech-dispatcher, say) a synthesizer
      // refuses to speak with UnsupportedOperationException rather than staying silent.
      if (!SpeechSynthesizer::isSupported()) {
         System::out.println("No speech engine on this system."_s);
         return;
      }
      const Array<Voice> voices = SpeechSynthesizer::availableVoices();

      System::out.println(String::format("{} voices installed"_s, voices.length()));
      for (sint i = 0_si; i < voices.length() && i < 5_si; ++i) {
         System::out.println(String::format("  {} ({})"_s, voices[i].name(), voices[i].language()));
      }
      SpeechSynthesizer speaker;
      // Handlers run on the module's speech thread; the latch hands the outcome back to this one.
      CountDownLatch said(1_sl);

      (void)speaker.setLanguage("en"_s);   // the first English voice, where one is installed
      speaker.setRate(0.1_sd);
      speaker.setFinishedHandler(Function<void(slong)>([said](slong utterance) mutable {
            System::out.println(String::format("Utterance {} finished."_s, utterance));
            said.countDown();
         }));
      speaker.setErrorHandler(Function<void(slong, String)>([said](slong utterance, String why) mutable {
            System::out.println(String::format("Utterance {} failed: {}"_s, utterance, why));
            said.countDown();
         }));
      const slong utterance = speaker.speak("Hello from Srishti. This program has no window."_s);

      System::out.println(String::format("Queued utterance {}; state {}."_s, utterance,
                                         speaker.state() == SpeechState::SPEAKING ? "speaking"_s : "ready"_s));
      if (!said.await(Duration::ofSeconds(30_sl))) {
         System::out.println("No report within 30 seconds; stopping."_s);
         speaker.stop();
      }
   }
};
} // namespace com::example::speech

SRISHTI_MAIN(com::example::speech::SpeakDemo)
