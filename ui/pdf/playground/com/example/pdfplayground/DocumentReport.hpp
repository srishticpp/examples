/*
 * The playground's written accounts of a document and a page: facts, objects, content, annotations.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_DOCUMENTREPORT_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_DOCUMENTREPORT_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/PdfRectangle.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::pdf::PdfDocument;
using com::srishticpp::pdf::PdfRectangle;
/// @endcond

/**
 * @brief Writes what the pdf module reads of a document as text for the
 *        playground's tabs.
 *
 * @details Each report reads the document and changes nothing in it. A
 * damaged file may refuse a part of a report -- a content stream that cannot
 * be decoded, a resource that is not a dictionary -- and that part says so in
 * its place while the rest is written. Container objects are written to a
 * bounded depth, and references are named rather than followed, so a report
 * of a large or cyclic object graph stays a report. A static-only utility.
 *
 * @par Usage
 * @code
 *   DocumentReport::document(guide, "guide.pdf"_s, bytes.length());   // version, pages, info, issues
 *   DocumentReport::content(guide, 0_si);                              // the first page's operations
 * @endcode
 *
 * @since SCPP1.0
 */
class DocumentReport final {
public:

   /**
    * @brief The document's facts: where it came from, its version and size,
    *        its information dictionary, metadata, bookmarks, form, catalog,
    *        trailer, and the issues the parser noted.
    * @param document The document; must be non-null.
    * @param origin Where the bytes came from: a path, or words.
    * @param byteCount How many bytes the file is.
    * @return The report, one fact to a line.
    * @par Usage
    * @code
    *   DocumentReport::document(guide, "the sample"_s, 12345_sl);
    * @endcode
    */
   static String document(const PdfDocument& document, const String& origin, slong byteCount);

   /**
    * @brief One page's facts: its object, boxes, rotation, resources and the size of its content.
    * @param document The document; must be non-null.
    * @param index The page, from 0.
    * @return The report, one fact to a line.
    * @par Usage
    * @code
    *   DocumentReport::page(guide, 0_si);
    * @endcode
    */
   static String page(const PdfDocument& document, sint index);

   /**
    * @brief The page's content stream, one operation to a line, indented
    *        within text objects and saved graphics states.
    * @param document The document; must be non-null.
    * @param index The page, from 0.
    * @return The listing, with a first line counting the operations and the decoded bytes.
    * @par Usage
    * @code
    *   DocumentReport::content(guide, 0_si);   // "% 212 operations, 5330 decoded bytes" ...
    * @endcode
    */
   static String content(const PdfDocument& document, sint index);

   /**
    * @brief The objects behind the page: the trailer, the catalog, the page's
    *        dictionary, its content stream's dictionary and its resources.
    * @param document The document; must be non-null.
    * @param index The page, from 0.
    * @return The objects written as a file writes them, to a bounded depth.
    * @par Usage
    * @code
    *   DocumentReport::objects(guide, 0_si);   // "% Trailer" ... "/Type /Page" ...
    * @endcode
    */
   static String objects(const PdfDocument& document, sint index);

   /**
    * @brief The page's annotations, each with its type, rectangle, contents
    *        and flags, then the document's form fields.
    * @param document The document; must be non-null.
    * @param index The page, from 0.
    * @return The report.
    * @par Usage
    * @code
    *   DocumentReport::annotations(guide, 0_si);   // "1. Text at ..." ...
    * @endcode
    */
   static String annotations(const PdfDocument& document, sint index);

   /**
    * @brief A rectangle as the playground writes one: its corners and its size, in points.
    * @param rectangle The rectangle; null-state is written as `null`.
    * @return For example `[72.0 700.0 300.0 720.0]  228.0 × 20.0 pt`.
    * @par Usage
    * @code
    *   DocumentReport::describe(page.mediaBox());
    * @endcode
    */
   static String describe(const PdfRectangle& rectangle);

private:
   DocumentReport() = delete;
};
} // namespace com::example::pdfplayground

#endif
