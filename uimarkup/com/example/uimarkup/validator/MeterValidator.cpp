// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: an application's own markup validator -- srishti-markup's command line over the application's
// registrations, built from public SDK APIs alone.
//
// The SDK's srishti-markup knows the framework's components; it cannot know an application's. This program registers
// LevelMeter and links the marked MeterController. MarkupTool runs the same checks,
// limits, protocol and exit codes as srishti-markup, now able to check views/meter.xml completely -- srishti-markup
// refuses its app: tag, and could check its controller only partially. Every read stays inside --root through
// io::ConfinedDirectory. It opens no window.
//
// Run it with no arguments and it validates the views beside it. Give it srishti-markup's own arguments --
// `validate --root DIR NAME...`, `metadata`, `schema --namespace cpp:com::example::uimarkup::validator` -- and it
// answers as srishti-markup does. srishti-check uses it when named:
// srishti-check markup --validator <this program> DIR.

#include "com/example/uimarkup/validator/LevelMeter.hpp"
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ui/markup/MarkupRegistry.hpp"
#include "com/srishticpp/ui/markup/MarkupTool.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::io::File;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::markup::MarkupRegistry;
using com::srishticpp::ui::markup::MarkupTool;

namespace com::example::uimarkup::validator {
class MeterValidator final {
public:
   static sint run(const Array<String>& given) {
      (void)MarkupRegistry::registerComponent<LevelMeter>();

      // With nothing asked, the view beside the program: what running the example shows.
      const File          views     = File(File(Process::currentExecutablePath()).getParentFile(), "views"_s);
      const Array<String> arguments = given.length() > 0_si
                                      ? given
                                      : Array<String>::of("validate"_s, "--root"_s, views.getPath(), "meter.xml"_s);

      // The options the application's loads use: its opener, confined to the root, and its limits -- here the
      // defaults -- so the validator refuses exactly what a load would.
      return(MarkupTool::run(arguments, MarkupTool::OptionsFactory([](const String& root) {
            return (MarkupLoadOptions().withOpener(ConfinedDirectory(File(root)).opener()));
         }), System::out, System::err));
   }
};
} // namespace com::example::uimarkup::validator

int main(int argc, char **argv) {
   return(com::example::uimarkup::validator::MeterValidator::run(MarkupTool::arguments(argc, argv)));
}
