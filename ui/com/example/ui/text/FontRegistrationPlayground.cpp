// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a font the application ships, registered from its own resources and drawn on every platform alike.
//
// FontManager::registerFont() adds a TrueType or OpenType font from bytes or a stream -- no file path, no platform
// font API -- and while it is registered a Typeface naming its family is drawn in it. The playground reads Ahem, the
// W3C's layout-testing font, in which every glyph is a square, from fonts/ beside the program through a confined
// opener, the way an application reads any resource it carries. It registers it under a name of its own, removes it
// (the same labels fall back to a system face), registers it again, tries the refusals -- bytes that are not a font,
// a font over the byte limit, and a name a system font already serves -- and logs every step, with a reset.
//
// A desktop playground, as every example in this group is (srishti_ui_example refuses Android and iOS): it reads
// fonts/ beside its executable, which CMake copies there. An iOS or Android application ships the font in its bundle
// or assets instead and hands the same opener pattern a stream from there. Ahem's licence is fonts/AHEM-COPYING.txt.
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Process.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/graphics/FontFormatException.hpp"
#include "com/srishticpp/ui/graphics/FontManager.hpp"
#include "com/srishticpp/ui/graphics/FontRegistration.hpp"
#include "com/srishticpp/ui/graphics/FontRegistrationOptions.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::io::File;

namespace com::example::ui::text {

/** @brief Registers, removes and registers again a font read from the program's resources, with a log and a reset. */
class FontRegistrationPlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Application fonts"_s);

      shell->setSubtitle("FontManager::registerFont() from the program's own resources"_s);

      // The resources beside the executable, read by logical name and never outside the directory.
      const ConfinedDirectory resources(File(File(Process::currentExecutablePath()).getParentFile(), "fonts"_s));
      Function<SafePointer<InputStream>(String)> opener = resources.opener();

      SafePointer<TextArea> log                = SafePointer<TextArea>::create();
      SafePointer<Label>    status             = SafePointer<Label>::create();
      SafePointer<DynamicArray<String> > lines = SafePointer<DynamicArray<String> >::create();
      // The one registration the playground holds; null-state when it holds none.
      SafePointer<FontRegistration> held = SafePointer<FontRegistration>::create(FontRegistration(null));

      log->setEditable(false);
      Function<void(String)> note = Function<void(String)>([log, lines](String line) mutable {
            lines->add(line);
            while (lines->size() > 14_si) {
               (void)lines->removeAt(0_si);
            }
            StringBuilder text;

            for (sint i = 0_si; i < lines->size(); ++i) {
               text.append(lines.get()[i]).append('\n');
            }
            log->setText(text.toString());
         });
      Function<void()> showStatus = Function<void()>([status, held]() mutable {
            status->setText(String::format("\"{}\" available: {}    registration: {}"_s, FAMILY,
                                           FontManager::isAvailable(FAMILY) ? "yes"_s : "no"_s,
                                           held->isNull() ? "none"_s : held->toString()));
         });
      // Read through the opener and registered; the stream is the program's to close.
      Function<void(FontRegistrationOptions)> registerBrand =
         Function<void(FontRegistrationOptions)>([opener, held, note, showStatus](FontRegistrationOptions options)
                                                 mutable {
            SafePointer<InputStream> in = opener.apply("Ahem.ttf"_s);

            if (!in || in->isNull()) {
               note.apply("fonts/Ahem.ttf is not beside the program"_s);
               return;
            }
            try {
               const FontRegistration made = FontManager::registerFont(in.get(), options);

               if (!held->isNull()) {
                  held->remove();
               }
               held.get() = made;
               note.apply("registered: "_s + made.toString());
            } catch (const Throwable& refused) {
               note.apply("refused: "_s + refused.getMessage());
            }
            in->close();
            showStatus.apply();
         });

      SafePointer<Column>     page    = SafePointer<Column>::create(12.0_sd);
      SafePointer<WrapLayout> actions = SafePointer<WrapLayout>::create(8.0_sd, 8.0_sd);

      addAction(actions, "Register"_s, Function<void()>([registerBrand]() mutable {
            registerBrand.apply(FontRegistrationOptions().withFamilyName(FAMILY));
         }));
      addAction(actions, "Remove"_s, Function<void()>([held, note, showStatus]() mutable {
            if (held->isNull()) {
               note.apply("nothing to remove"_s);
               return;
            }
            held->remove();
            note.apply("removed: the samples fall back to a system face"_s);
            held.get() = FontRegistration(null);
            showStatus.apply();
         }));
      addAction(actions, "Register again"_s, Function<void()>([registerBrand, held, note]() mutable {
            if (!held->isNull()) {
               held->remove();
               held.get() = FontRegistration(null);
               note.apply("removed, to register again"_s);
            }
            registerBrand.apply(FontRegistrationOptions().withFamilyName(FAMILY));
         }));
      addAction(actions, "Not a font"_s, Function<void()>([note, showStatus]() mutable {
            try {
               (void)FontManager::registerFont("these bytes are no font"_s.getBytes(),
                                               FontRegistrationOptions().withFamilyName("Not A Font"_s));
            } catch (const FontFormatException& refused) {
               note.apply("refused: "_s + refused.getMessage());
            }
            showStatus.apply();
         }));
      addAction(actions, "Over the byte limit"_s, Function<void()>([registerBrand]() mutable {
            registerBrand.apply(FontRegistrationOptions().withFamilyName("Too Large"_s).withMaxBytes(1024_sl));
         }));
      addAction(actions, "Shadow a system font"_s, Function<void()>([registerBrand, note]() mutable {
            const Array<String> installed = FontManager::families();

            if (installed.length() == 0_si) {
               note.apply("this system lists no font"_s);
               return;
            }
            registerBrand.apply(FontRegistrationOptions().withFamilyName(installed[0_si]));
         }));
      Function<void()> reset = Function<void()>([held, lines, log, showStatus]() mutable {
            if (!held->isNull()) {
               held->remove();
               held.get() = FontRegistration(null);
            }
            lines->clear();
            log->setText(String::EMPTY);
            showStatus.apply();
         });

      addAction(actions, "Reset"_s, reset);

      page->setLayoutParameters(page->layoutParameters().withMargin(Insets(16.0_sd)));
      page->addChild(explanation("The samples below ask for the family \""_s + FAMILY + "\". Registered, every letter "
                                 "Ahem has is a square; removed, the same labels are drawn in a system face, and "
                                 "registered again, in squares again."_s));
      page->addChild(SafePointer<Component>(actions));
      page->addChild(SafePointer<Component>(status));
      page->addChild(sample("Regular 20: Hamburgefonstiv"_s, "font-size: 20px"_s));
      page->addChild(sample("Bold 20, nearest face: Hamburgefonstiv"_s, "font-size: 20px; font-weight: bold"_s));
      page->addChild(sample("Italic 14, upright face: The quick brown fox"_s, "font-size: 14px; font-style: italic"_s));
      page->addChild(sample(u8"Fallback for what Ahem lacks: कख 中文"_s, "font-size: 16px"_s));
      page->addChild(SafePointer<Component>(log));
      reset.apply();
      shell->setContent(SafePointer<Component>(page));
      shell->setCentredBounds(860.0_sd, 640.0_sd);
      shell->open();
      // Registered at start-up, so the first frame shows the font; Remove and Register again take it from there.
      registerBrand.apply(FontRegistrationOptions().withFamilyName(FAMILY));
   }

private:
   /// The family the playground registers Ahem under, and that every sample asks for.
   static const String FAMILY;

   /** @brief A button that does @p action. */
   static void addAction(SafePointer<WrapLayout> actions, const String& caption, Function<void()> action) {
      SafePointer<Button> button = SafePointer<Button>::create(caption);

      (void)button->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                        [action](SafePointer<Event>) mutable {
            action.apply();
         }));
      actions->addChild(SafePointer<Component>(button));
   }

   /** @brief A label asking for the registered family, at the size and style @p style gives. */
   static SafePointer<Component> sample(const String& text, const String& style) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setInlineStyle("font-family: \""_s + FAMILY + "\"; "_s + style);
      return(SafePointer<Component>(label));
   }

   static SafePointer<Component> explanation(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      label->setOverflow(Label::Overflow::WRAP);
      return(SafePointer<Component>(label));
   }
};

const String FontRegistrationPlayground::FAMILY("Playground Block");
} // namespace com::example::ui::text

SRISHTI_UI_MAIN(com::example::ui::text::FontRegistrationPlayground)
