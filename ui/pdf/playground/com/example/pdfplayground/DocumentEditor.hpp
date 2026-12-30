/*
 * The playground's edits to an open document: page rotation and removal, notes, information.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_DOCUMENTEDITOR_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_DOCUMENTEDITOR_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/PdfPosition.hpp"
#include "com/srishticpp/pdf/object/PdfObjectId.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::pdf::PdfDocument;
using com::srishticpp::pdf::PdfPosition;
using com::srishticpp::pdf::object::PdfObjectId;
/// @endcond

/**
 * @brief The edits the playground makes to an open document, each through
 *        the pdf module's public API and each leaving the document ready to
 *        save.
 *
 * @details Every edit works on the live `PdfDocument`: a page's rotation is
 * set through `PdfPage::setRotation`, a page is removed through
 * `PdfPages::removeAt`, a note is a `/Text` annotation dictionary added to
 * the document and named from the page's `/Annots`, an annotation is removed
 * from that array, and the information dictionary is written through
 * `PdfDocumentInfo`. Each edit stamps the information dictionary's
 * modification date, so a viewer sees when the file last changed. The
 * document decides what the next `save()` rewrites.
 *
 * A static-only utility class: it is never instantiated and holds no state.
 *
 * @par Usage
 * @code
 *   PdfDocument document = PdfDocument::load(bytes);
 *   DocumentEditor::rotate(document, 0_si, 1_si);
 *   DocumentEditor::addNote(document, 0_si, PdfPosition::of(72.0_sd, 700.0_sd), "Reviewed"_s);
 *   DocumentEditor::setInformation(document, "Revised"_s, "A. Reader"_s, String::EMPTY, String::EMPTY);
 *   Files::write(file, document.save());   // the edits are in the file
 * @endcode
 *
 * @since SCPP1.0
 */
class DocumentEditor final {
public:
   DocumentEditor() = delete;

   /**
    * @brief Turns a page by quarter turns, clockwise for a positive count.
    * @param document  The document; must not be null-state.
    * @param pageIndex The page's zero-based index.
    * @param quarterTurns How many quarter turns; negative turns anticlockwise.
    * @throws NullPointerException      if @p document is null-state.
    * @throws IndexOutOfBoundsException if @p pageIndex is out of range.
    * @par Usage
    * @code
    *   DocumentEditor::rotate(document, 0_si, 1_si);   // the first page's /Rotate grows by 90
    * @endcode
    */
   static void rotate(PdfDocument document, sint pageIndex, sint quarterTurns);

   /**
    * @brief Removes a page from the document.
    * @details The last page is never removed: a PDF must have a page.
    * @param document  The document; must not be null-state.
    * @param pageIndex The page's zero-based index.
    * @throws NullPointerException      if @p document is null-state.
    * @throws IndexOutOfBoundsException if @p pageIndex is out of range.
    * @throws IllegalStateException     if the document has only that page.
    * @par Usage
    * @code
    *   DocumentEditor::removePage(document, 1_si);
    *   document.pages().size();   // one fewer
    * @endcode
    */
   static void removePage(PdfDocument document, sint pageIndex);

   /**
    * @brief Adds a sticky note at a point of a page.
    * @details The note is a `/Text` annotation with a 20 by 20 point
    *          rectangle whose top left corner is @p at, printed, drawn in
    *          yellow, with the `Comment` icon and the playground as its
    *          author. Where the page lists no annotations yet, its `/Annots`
    *          array is made.
    * @param document  The document; must not be null-state.
    * @param pageIndex The page's zero-based index.
    * @param at        The note's top left corner in the page's coordinates.
    * @param text      The note's contents.
    * @return The identity of the annotation's object in the document.
    * @throws NullPointerException      if @p document, @p at or @p text is null-state.
    * @throws IndexOutOfBoundsException if @p pageIndex is out of range.
    * @par Usage
    * @code
    *   DocumentEditor::addNote(document, 0_si, PdfPosition::of(72.0_sd, 700.0_sd), "Check this figure"_s);
    *   document.pages().get(0_si).annotations().length();   // one more
    * @endcode
    */
   static PdfObjectId addNote(PdfDocument document, sint pageIndex, const PdfPosition& at, const String& text);

   /**
    * @brief Removes an annotation from a page.
    * @details The annotation is the one at @p annotationIndex of
    *          `PdfPage::annotations()`. Its entry is taken out of the page's
    *          `/Annots`; its object stays in the file until a save that
    *          leaves unreferenced objects out.
    * @param document        The document; must not be null-state.
    * @param pageIndex       The page's zero-based index.
    * @param annotationIndex The annotation's index among the page's.
    * @throws NullPointerException      if @p document is null-state.
    * @throws IndexOutOfBoundsException if either index is out of range.
    * @par Usage
    * @code
    *   DocumentEditor::removeAnnotation(document, 0_si, 2_si);
    * @endcode
    */
   static void removeAnnotation(PdfDocument document, sint pageIndex, sint annotationIndex);

   /**
    * @brief Writes the document's title, author, subject and keywords.
    * @details An empty value removes the entry rather than writing an empty
    *          string.
    * @param document The document; must not be null-state.
    * @param title    The title.
    * @param author   The author.
    * @param subject  The subject.
    * @param keywords The keywords, as one string.
    * @throws NullPointerException if any argument is null-state.
    * @par Usage
    * @code
    *   DocumentEditor::setInformation(document, "Revised"_s, "A. Reader"_s, String::EMPTY, String::EMPTY);
    *   document.info().title().get();   // "Revised"
    * @endcode
    */
   static void setInformation(PdfDocument document, const String& title, const String& author,
                              const String& subject, const String& keywords);

private:
   /// Stamps the information dictionary with the present moment as the modification date.
   static void touched(PdfDocument& document);
};
} // namespace com::example::pdfplayground

#endif // COM_EXAMPLE_PDFPLAYGROUND_DOCUMENTEDITOR_HPP
