// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/IconLibrary.hpp"

#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/lang/Arrays.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/graphics/StandardIcon.hpp"
#include "com/srishticpp/ui/icon/Icon.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/ui/icon/IconRegistration.hpp"
#include "com/srishticpp/ui/icon/IconRegistry.hpp"
#include "com/srishticpp/ui/svg/SvgDocument.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::io;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::svg;

const String IconLibrary::LOADED_PREFIX = "demo.loaded."_s;

namespace {
// The files an application would ship beside its executable. The monochrome
// ones draw in currentColor, so one file serves every theme and every state.
const String SAVE_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
   "stroke-width='2' stroke-linecap='round' stroke-linejoin='round'>"
   "<path d='M5 3h11l3 3v13a2 2 0 0 1-2 2H7a2 2 0 0 1-2-2z'/><path d='M8 3v6h8V3'/>"
   "<rect x='8' y='14' width='8' height='5'/></svg>"_s;
const String OPEN_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
   "stroke-width='2' stroke-linecap='round' stroke-linejoin='round'>"
   "<path d='M3 7a2 2 0 0 1 2-2h4l2 2h8a2 2 0 0 1 2 2v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z'/></svg>"_s;
const String CODE_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
   "stroke-width='2' stroke-linecap='round' stroke-linejoin='round'>"
   "<path d='M9 7l-5 5 5 5'/><path d='M15 7l5 5-5 5'/></svg>"_s;
// A gear: eight flat-topped teeth around a hub.
const String SETTINGS_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24' fill='none' stroke='currentColor' "
   "stroke-width='1.8' stroke-linecap='round' stroke-linejoin='round'>"
   "<path d='M10.5 5.0 L10.8 2.6 L13.2 2.6 L13.5 5.0 L15.9 6.0 L17.8 4.5 L19.5 6.2 L18.0 8.1 L19.0 10.5 "
   "L21.4 10.8 L21.4 13.2 L19.0 13.5 L18.0 15.9 L19.5 17.8 L17.8 19.5 L15.9 18.0 L13.5 19.0 L13.2 21.4 "
   "L10.8 21.4 L10.5 19.0 L8.1 18.0 L6.2 19.5 L4.5 17.8 L6.0 15.9 L5.0 13.5 L2.6 13.2 L2.6 10.8 L5.0 10.5 "
   "L6.0 8.1 L4.5 6.2 L6.2 4.5 L8.1 6.0Z'/>"
   "<circle cx='12' cy='12' r='3'/></svg>"_s;
// The logo is in colour, with art of its own for the dark theme.
const String LOGO_LIGHT_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'>"
   "<circle cx='12' cy='12' r='10' fill='#2a6fdb'/><circle cx='12' cy='12' r='4' fill='#ffffff'/></svg>"_s;
const String LOGO_DARK_SVG =
   "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'>"
   "<circle cx='12' cy='12' r='10' fill='#9fd0ff'/><circle cx='12' cy='12' r='4' fill='#1b1f2a'/></svg>"_s;

// A file that is not an SVG document: its element is never closed. The
// registry reads it on first draw, fails, and draws nothing in its place.
const String BROKEN_SVG = "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 24 24'><path d='M4 4h16"_s;

/// The application's opener: a packaged one opens its files; this one has them in memory.
/// It has no icons/missing.svg, so asking for it answers a null-state stream.
SafePointer<InputStream> openResource(String name) {
   const String text = name.equals("icons/save.svg"_s) ? SAVE_SVG :
                       name.equals("icons/open.svg"_s) ? OPEN_SVG :
                       name.equals("icons/code.svg"_s) ? CODE_SVG :
                       name.equals("icons/settings.svg"_s) ? SETTINGS_SVG :
                       name.equals("icons/broken.svg"_s) ? BROKEN_SVG : String(null);

   if (text.isNull()) {
      return(SafePointer<InputStream>(null));   // not one of ours: drawn as nothing
   }
   return(SafePointer<InputStream>(SafePointer<ByteArrayInputStream>::create(text.getBytes())));
}

/// Every glyph the toolkit draws, in the order StandardIcon declares them.
Array<StandardIcon> glyphs() {
   return(Array<StandardIcon>::of(StandardIcon::ADD, StandardIcon::REMOVE, StandardIcon::CHECK,
                                  StandardIcon::CLOSE, StandardIcon::CHEVRON_DOWN, StandardIcon::CHEVRON_RIGHT,
                                  StandardIcon::MENU, StandardIcon::SEARCH, StandardIcon::INFORMATION,
                                  StandardIcon::WARNING, StandardIcon::CALENDAR, StandardIcon::COPY,
                                  StandardIcon::CHEVRON_LEFT, StandardIcon::CHEVRON_UP));
}
} // namespace

void IconLibrary::install() {
   IconRegistry::setOpener(Function<SafePointer<InputStream>(String)>(openResource));
   // Read the first time each is drawn, and kept.
   IconRegistry::putResource("demo.open"_s, "icons/open.svg"_s);
   IconRegistry::putResource("demo.save"_s, "icons/save.svg"_s);
   IconRegistry::putResource("demo.code"_s, "icons/code.svg"_s);
   IconRegistry::putResource("demo.settings"_s, "icons/settings.svg"_s);
   // The plain registration for every theme, and the dark theme's own art.
   IconRegistry::put("demo.logo"_s, Icon::of(SvgDocument::parse(LOGO_LIGHT_SVG)));
   IconRegistry::put("demo.logo"_s, "dark"_s, Icon::of(SvgDocument::parse(LOGO_DARK_SVG)));
}

Array<String> IconLibrary::applicationNames() {
   const Array<String>  registered = IconRegistry::names();
   DynamicArray<String> names(registered.length());

   // A built-in name the application registered over is listed by the
   // registry too; it is the toolkit's glyph, shown with the built-ins.
   for (sint i = 0_si; i < registered.length(); ++i) {
      if (!registered[i].startsWith(IconRegistry::BUILT_IN_PREFIX)) {
         names.add(registered[i]);
      }
   }
   Array<String> sorted = names.releaseAsArray();

   // The registry lists them in no particular order; a gallery wants one.
   Arrays::sort(sorted);
   return(sorted);
}

Array<String> IconLibrary::builtInNames() {
   const Array<StandardIcon> all = glyphs();
   DynamicArray<String>      names(all.length());

   for (sint i = 0_si; i < all.length(); ++i) {
      names.add(IconRegistry::builtIn(all[i]).name());
   }
   return(names.releaseAsArray());
}

String IconLibrary::shortName(const String& name) {
   // After the last dot: "demo.loaded.star" is the star, as "srishti.close" is the close cross.
   const sint dot = name.lastIndexOf('.');

   return(dot < 0_si ? name : name.substring(dot + 1_si));
}

String IconLibrary::registration(const String& name) {
   // Read from the registry as it stands, without loading anything.
   const IconRegistration about = IconRegistry::describe(name);

   switch (about.source()) {
   case IconRegistration::Source::BUILT_IN:
      return("The toolkit's own stroked glyph"_s);

   case IconRegistration::Source::RESOURCE:
      return(String::format("Resource {}, via the opener: {}"_s, about.resourceName(),
                            about.hasFailed() ? "it could not be read"_s :
                            about.isLoaded() ? "read"_s : "not read yet"_s));

   case IconRegistration::Source::ICON:
      if (about.isOverride()) {
         return("The application's icon, over the toolkit's glyph"_s);
      }
      return(about.themeVariants().length() > 0_si ? "An icon in hand, with art for other themes"_s :
             "An icon in hand"_s);

   default:
      return("Nothing registered for every theme"_s);
   }
}

sbool IconLibrary::isTemporary(const String& name) {
   return(name.startsWith(LOADED_PREFIX));
}

void IconLibrary::registerFailures(sbool missing, sbool broken) {
   // Each registered or taken back only when it is not as asked, so setting a
   // switch to what the registry already holds changes nothing.
   if (missing != contains("demo.missing"_s)) {
      if (missing) {
         IconRegistry::putResource("demo.missing"_s, "icons/missing.svg"_s);
      } else {
         (void)IconRegistry::remove("demo.missing"_s);
      }
   }
   if (broken != contains("demo.broken"_s)) {
      if (broken) {
         IconRegistry::putResource("demo.broken"_s, "icons/broken.svg"_s);
      } else {
         (void)IconRegistry::remove("demo.broken"_s);
      }
   }
}

void IconLibrary::registerLazily() {
   // Registered, and not drawn: nothing reads the file until something paints it.
   IconRegistry::putResource("demo.lazy"_s, "icons/code.svg"_s);
}

String IconLibrary::registerLoaded(const String& fileName, SvgDocument document) {
   const sint    dot  = fileName.lastIndexOf('.');
   const String  stem = (dot > 0_si ? fileName.substring(0_si, dot) : fileName).toLowerCase();
   StringBuilder name(LOADED_PREFIX);

   // A name from the file's own: letters and digits kept, anything else a hyphen.
   for (sint i = 0_si; i < stem.length(); ++i) {
      const schar c = stem.charAt(i);

      name.append((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ? c : '-');
   }
   const String registered = name.toString();

   IconRegistry::put(registered, Icon::of(document));
   return(registered);
}

sint IconLibrary::removeLoaded() {
   const Array<String> names = IconRegistry::names();
   sint removed = 0_si;

   for (sint i = 0_si; i < names.length(); ++i) {
      if (isTemporary(names[i]) && IconRegistry::remove(names[i])) {
         ++removed;
      }
   }
   return(removed);
}

sint IconLibrary::uninstall() {
   // The playground is the application, so every registration is its own:
   // its icons, the failures and loaded files it registered, and any built-in
   // glyph it overrode, which falls back to the toolkit's own once removed.
   const Array<String> names = IconRegistry::names();
   sint removed = 0_si;

   for (sint i = 0_si; i < names.length(); ++i) {
      removed += IconRegistry::remove(names[i]) ? 1_si : 0_si;
   }
   IconRegistry::setOpener(Function<SafePointer<InputStream>(String)>(null));
   return(removed);
}

sbool IconLibrary::contains(const String& name) {
   const Array<String> names = IconRegistry::names();

   for (sint i = 0_si; i < names.length(); ++i) {
      if (names[i].equals(name)) {
         return(true);
      }
   }
   return(false);
}
} // namespace com::example::iconplayground
