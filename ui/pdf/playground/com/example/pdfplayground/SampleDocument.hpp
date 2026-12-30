/*
 * The three-page guide the PDF Playground opens with, made by the playground itself.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_SAMPLEDOCUMENT_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_SAMPLEDOCUMENT_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The sample document: a three-page guide to the playground, written
 *        by the two halves of the framework that make PDFs.
 *
 * @details The pages are painted on a `Canvas` by a `Printable` and written
 * as a PDF through the ui module's `PdfPrinter`, with their text as text. The
 * pdf module then loads those bytes and edits them: it sets the information
 * dictionary, writes bookmarks through `PdfOutlineWriter`, each with a `Fit`
 * destination, and puts three annotations on the first page -- a sticky
 * note, a square around the figure, and a link to the third page -- before
 * `PdfDocument::save()` writes the file out again. What comes back is what
 * every tab of the playground then reads. A static-only utility.
 *
 * @par Usage
 * @code
 *   PdfDocument guide = PdfDocument::load(SampleDocument::bytes());
 *   guide.pages().size();                 // 3
 *   guide.info().title().get();           // SampleDocument::TITLE
 * @endcode
 *
 * @since SCPP1.0
 */
class SampleDocument final {
public:

   /// The document's title, in its information dictionary and on every page's footer.
   static const String TITLE;

   /// How many pages the guide has.
   static const sint PAGE_COUNT;

   /**
    * @brief Makes the guide and returns it as the bytes of a PDF file.
    * @details Built afresh on each call: the pages are painted, written,
    *          loaded, edited and saved. Call on the UI thread, where the
    *          printer paints its pages.
    * @return The file's bytes.
    * @par Usage
    * @code
    *   Files::write(File("guide.pdf"_s), SampleDocument::bytes());
    * @endcode
    */
   static Array<subyte> bytes();

private:
   SampleDocument() = delete;
};
} // namespace com::example::pdfplayground

#endif
