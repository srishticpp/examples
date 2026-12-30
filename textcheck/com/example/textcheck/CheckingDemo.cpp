// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti textcheck: check a sentence, read the findings, and fall back to a word list where the OS has no checker.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/textcheck/DictionaryTextCheckerProvider.hpp"
#include "com/srishticpp/textcheck/TextChecker.hpp"
#include "com/srishticpp/textcheck/TextCheckerCapability.hpp"
#include "com/srishticpp/textcheck/TextCheckingOptions.hpp"
#include "com/srishticpp/textcheck/TextIssueKind.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::textcheck;

namespace com::example::textcheck {

class CheckingDemo {
public:
   static void main(sunused const Array<String>& args) {
      TextChecker checker = TextChecker::getDefault();

      // The operating system's checker on macOS and Windows; elsewhere the
      // initial release has none. Ask before checking: an unavailable
      // service throws rather than answering "no issues".
      if (!checker.isAvailable()) {
         System::out.println("No native text checker here; using a word list instead."_s);
         TextChecker::install(DictionaryTextCheckerProvider::of(
                                 Locale::US(), Array<String>::of("this"_s, "is"_s, "the"_s, "cat"_s)));
      }
      System::out.formatln("Engine: {} {}"_s, checker.providerName(),
                           checker.capabilities().toString());

      const String             text("This is teh cat."_s);
      const TextCheckingResult result = checker.check(text, Locale::US(), TextCheckingOptions::spellingAndGrammar());

      // Grammar is a capability of its own: the result says which kinds were checked.
      System::out.formatln("Checked: {}"_s, result.toString());
      for (const TextIssue& issue : result.issues()) {
         // Offsets are UTF-8 bytes into the text that was checked.
         System::out.formatln("  {} at {}: \"{}\" -> {}"_s, issue.kind().name(), issue.start(),
                              text.substring(issue.start(), issue.end()),
                              issue.suggestions().length() > 0_si ? issue.suggestions()[0_si] :
                              "(no suggestion)"_s);
      }
      // Ignoring is per session; the engine is not told.
      checker.ignoreWord("teh"_s);
      System::out.formatln("After ignoring: clean={}"_s, checker.check(text, Locale::US()).isClean());
   }
};
} // namespace com::example::textcheck

SRISHTI_MAIN(com::example::textcheck::CheckingDemo)
