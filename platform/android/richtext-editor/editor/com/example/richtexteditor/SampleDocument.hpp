/*
 * The document the editor opens with: every typographic property set somewhere in it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_SAMPLEDOCUMENT_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_SAMPLEDOCUMENT_HPP

#include "com/srishticpp/ui/richtext/RichTextDocument.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using namespace com::srishticpp::ui::richtext;
/// @endcond

/**
 * @brief The document the editor opens with: headings, lists and code, a
 *        table with a header row, and text set in other families and sizes,
 *        coloured, highlighted, raised and lowered -- and in a family no
 *        system has, to show what a document from another machine looks like.
 *
 * @details A static-only utility. The document is built from runs rather than
 * read from Markdown, since Markdown holds none of the typography it shows;
 * the Markdown pane says so as soon as the editor opens.
 *
 * @par Usage
 * @code
 *   SafePointer<RichTextEditor> editor = SafePointer<RichTextEditor>::create(SampleDocument::create());
 * @endcode
 *
 * @since SCPP1.0
 */
class SampleDocument final {
public:

   /// The family the sample asks for that no system has.
   static const String MISSING_FAMILY;

   /**
    * @brief Builds the sample.
    * @return A new document.
    * @par Usage
    * @code
    *   SampleDocument::create().blockCount();   // 25
    * @endcode
    */
   static RichTextDocument create();

private:
   SampleDocument() = delete;
};
} // namespace com::example::richtexteditor

#endif
