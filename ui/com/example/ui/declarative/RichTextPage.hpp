// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: RichTextPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's rich text page: document, resources, registrations, window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_RICHTEXTPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_RICHTEXTPAGE_HPP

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
 * The rich text components of P8 batch 15 declared in markup: an editor whose document and editable flag are bound
 * both ways, with a toolbar and an outline that name it by reference; a ready-made field whose document is a Markdown
 * resource read through the load's opener; and an empty editor showing its placeholder. The bench switches direction,
 * theme, style sheet, the enabled state and reduced motion, and Reset puts everything back. A static-only class.
 */
class RichTextPage final {
public:
   RichTextPage() = delete;

   /// Names the application. Later calls do nothing.
   static void prepareApplication();

   /// The page's document.
   static String document();

   /// The options the page loads with: an opener over the page's own resources, held in memory.
   static MarkupLoadOptions options();

   /// The bytes of the page's resource @p name, or a null array where it has none.
   static Array<subyte> resource(const String& name);

   /// The Markdown the bound editor starts with, and goes back to on Reset.
   static String notes();

   /// The page's style sheet: the components' grounds, frames and inks.
   static String styleSheet();

   /// The size the window asks to open at.
   static Size openingSize();

   /// Opens the loaded document's window at openingSize().
   static void open(const LoadedUi& loaded);
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_RICHTEXTPAGE_HPP
