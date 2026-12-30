/*
 * The playground's own icons, registered once, and the toolkit's built-in glyphs beside them.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_ICONLIBRARY_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_ICONLIBRARY_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/ui/svg/SvgDocument.hpp"

namespace com::example::iconplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The icons the playground shows: its own, registered with
 *        `IconRegistry` the way an application registers the icons it ships,
 *        and the toolkit's built-in glyphs.
 *
 * @details A static-only utility. `install()` sets the playground's opener
 * and registers each of its icons once: monochrome SVG files read through the
 * opener on first draw, written in `currentColor` so they follow the theme
 * and the control's state, and a coloured logo with art of its own for the
 * dark theme. The built-in glyphs need no registration -- each `StandardIcon`
 * resolves under its `"srishti."` name -- and are listed beside them.
 *
 * The opener is the registry's one opener: `IconRegistry::setOpener()`
 * replaces whatever was set before, so an application with resources from
 * several places composes them in one opener of its own.
 *
 * @par Usage
 * @code
 *   IconLibrary::install();
 *   IconLibrary::applicationNames();   // "demo.code", "demo.logo", "demo.open", ...
 *   IconLibrary::builtInNames();       // "srishti.add", "srishti.remove", ...
 * @endcode
 *
 * @since SCPP1.0
 */
class IconLibrary final {
public:

   /// The prefix of the names a file loaded with `registerLoaded()` is registered under.
   static const String LOADED_PREFIX;

   /**
    * @brief Sets the playground's opener and registers its icons.
    * @details Call once, on the UI thread, before any icon is drawn.
    * @par Usage
    * @code
    *   IconLibrary::install();
    *   IconRegistry::contains("demo.save"_s);   // true
    * @endcode
    */
   static void install();

   /**
    * @brief Returns the names the application registered, as the registry lists them, sorted.
    * @return The registered names. A built-in glyph is not among them, even
    *         one the application registered over: that stays with the built-ins.
    * @par Usage
    * @code
    *   IconLibrary::applicationNames()[0_si];   // "demo.code"
    * @endcode
    */
   static Array<String> applicationNames();

   /**
    * @brief Returns the name every built-in glyph is drawn through, in `StandardIcon` order.
    * @return One `"srishti."` name for each glyph.
    * @par Usage
    * @code
    *   IconLibrary::builtInNames()[0_si];   // "srishti.add"
    * @endcode
    */
   static Array<String> builtInNames();

   /**
    * @brief Returns the part of @p name a tile shows: what follows its last dot.
    * @param name A registered or built-in name.
    * @return `"save"` for `"demo.save"`, `"chevron-right"` for
    *         `"srishti.chevron-right"`, `"star"` for `"demo.loaded.star"`;
    *         @p name itself when it has no dot.
    * @par Usage
    * @code
    *   IconLibrary::shortName("srishti.close"_s);   // "close"
    * @endcode
    */
   static String shortName(const String& name);

   /**
    * @brief Says how the playground registered @p name.
    * @param name A registered or built-in name.
    * @return What it was registered from -- a resource and its file, an SVG
    *         with a variant for the dark theme, or the toolkit's own glyph.
    * @par Usage
    * @code
    *   IconLibrary::registration("demo.save"_s);
    *   // "Resource icons/save.svg, via the opener"
    * @endcode
    */
   static String registration(const String& name);

   /**
    * @brief Returns whether @p name is a loaded file's temporary registration.
    * @param name A registered name.
    * @return `true` for a name under `LOADED_PREFIX`.
    * @par Usage
    * @code
    *   IconLibrary::isTemporary("demo.loaded.star"_s);   // true
    * @endcode
    */
   static sbool isTemporary(const String& name);

   /**
    * @brief Registers, or takes back, the two failures the playground shows.
    * @details `demo.missing` is a resource the opener does not have;
    *          `demo.broken` is one whose text is not an SVG document. Each
    *          draws nothing, and the registry says it failed once it is drawn.
    *          A failure already as asked is left alone.
    * @param missing `true` to register `demo.missing`, `false` to remove it.
    * @param broken `true` to register `demo.broken`, `false` to remove it.
    * @par Usage
    * @code
    *   IconLibrary::registerFailures(true, true);
    *   IconRegistry::resolve("demo.broken"_s).isEmpty();   // true
    * @endcode
    */
   static void registerFailures(sbool missing, sbool broken);

   /**
    * @brief Registers `demo.lazy` as a resource and draws nothing, so the registry has not read it.
    * @par Usage
    * @code
    *   IconLibrary::registerLazily();
    *   IconRegistry::describe("demo.lazy"_s).isLoaded();   // false until it is drawn
    * @endcode
    */
   static void registerLazily();

   /**
    * @brief Registers @p document, read from a file called @p fileName, under a temporary name.
    * @details The name is `LOADED_PREFIX` and the file's name without its
    *          extension, in lower case, every character but a letter or a
    *          digit a hyphen. A file of the same name loaded again replaces it.
    * @param fileName The file's name, for the registered name.
    * @param document The document already parsed from the file.
    * @return The name it is registered under.
    * @par Usage
    * @code
    *   IconLibrary::registerLoaded("Star Badge.svg"_s, document);   // "demo.loaded.star-badge"
    * @endcode
    */
   static String registerLoaded(const String& fileName, com::srishticpp::ui::svg::SvgDocument document);

   /**
    * @brief Removes every loaded file's temporary registration.
    * @return How many were removed.
    * @par Usage
    * @code
    *   IconLibrary::removeLoaded();   // 0 when none was loaded
    * @endcode
    */
   static sint removeLoaded();

   /**
    * @brief Takes back everything the playground registered, and its opener.
    * @details The playground is the application, so every registration is
    *          its own: its icons, the failures and files it registered, and
    *          any built-in glyph it overrode, which is drawn as the toolkit's
    *          own again. Called as the window closes, so nothing the
    *          playground did outlives it.
    * @return How many registrations were taken back.
    * @par Usage
    * @code
    *   IconLibrary::uninstall();
    *   IconRegistry::names().length();   // 0
    * @endcode
    */
   static sint uninstall();

private:
   IconLibrary() = delete;

   /// Whether @p name is registered, as the registry lists it.
   static sbool contains(const String& name);
};
} // namespace com::example::iconplayground

#endif
