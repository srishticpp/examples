// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MediaPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's media and graphics views page: document, resources, registrations, window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_MEDIAPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_MEDIAPAGE_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"
#include "com/srishticpp/ui/markup/MarkupLoadOptions.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoadOptions;
/// @endcond

/**
 * The media and graphics views of P8 batch 13 declared in markup: a video read as a data resource and played on
 * request, a camera with no device, a Lottie animation read as a data resource, particles, a graphics scene of items, a
 * 3D scene, a map whose tiles the controller draws with its centre and zoom bound both ways, a diagram whose selection
 * is bound both ways, and a virtual keyboard with its layout and shift bound both ways. The bench switches direction,
 * theme, style sheet, the enabled state and reduced motion, and Reset puts everything back. A static-only class.
 */
class MediaPage final {
public:
   MediaPage() = delete;

   /// Names the application. Later calls do nothing.
   static void prepareApplication();

   /// The page's document.
   static String document();

   /// The options the page loads with: an opener over the page's own resources, held in memory.
   static MarkupLoadOptions options();

   /// The bytes of the page's resource @p name, or a null array where it has none.
   static Array<subyte> resource(const String& name);

   /// The page's style sheet: the views' grounds, frames and inks.
   static String styleSheet();

   /// The size the window asks to open at.
   static Size openingSize();

   /// Opens the loaded document's window at openingSize().
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_MEDIAPAGE_HPP
