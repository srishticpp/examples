// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DocumentsPage.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's text and document views page: document, resources, registrations, window.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_DOCUMENTSPAGE_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_DOCUMENTSPAGE_HPP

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
 * The text and document views of P8 batch 12 declared in markup: a code view and a diff bound both ways, a log, an
 * HTML fragment, Markdown and SVG read from resources through the load's opener, a formula and prose with formulas, a
 * web view whose pages the controller serves, a PDF read as a data resource with its zoom bound both ways, and a
 * browser view. The bench switches direction, theme, style sheet, the enabled state and reduced motion, and Reset
 * puts everything back. A static-only class.
 */
class DocumentsPage final {
public:
   DocumentsPage() = delete;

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

#endif // COM_EXAMPLE_UI_DECLARATIVE_DOCUMENTSPAGE_HPP
