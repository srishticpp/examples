// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: SlotsPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's slots and images page: images, effects, rich tooltips, a custom cursor
 *              and the PDF editor.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_SLOTSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_SLOTSPAGE_HPP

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
 * The slots and images page: the tags no other page shows that a component takes in a slot or reads as a resource --
 * ImageView in its scale modes, every Effect factory, both Tooltip factories, a CustomCursor -- and the PdfEditor.
 * Its images are drawn by the page and read through the load's opener, as its PDF is. A static-only class.
 */
class SlotsPage final {
public:
   SlotsPage() = delete;

   /// Names the application. Later calls do nothing.
   static void prepareApplication();

   /// The page's document.
   static String document();

   /// The load's options: the opener that answers the page's images and its PDF.
   static MarkupLoadOptions options();

   /// The bytes of the resource @p name: `art/badge.png`, `art/pointer.png` or `docs/sample.pdf`; null otherwise.
   static Array<subyte> resource(const String& name);

   /// The page's style sheet.
   static String styleSheet();

   /// The size the window asks to open at: the playground's work area.
   static Size openingSize();

   /// Opens the loaded document's window at openingSize().
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_SLOTSPAGE_HPP
