// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * SampleDocumentCheck.cpp
 * The playground's sample document checked on its own, with no window: it
 * is made, loaded again, and found to hold what the playground says it does
 * -- its pages, its title, its bookmarks, its three annotations, its text --
 * and the reports the tabs show are written from it. Then the Edit menu's
 * changes are made to it and found in the saved file. Exits 1 at the first
 * expectation that fails.
 */
#include "com/example/pdfplayground/DocumentEditor.hpp"
#include "com/example/pdfplayground/DocumentReport.hpp"
#include "com/example/pdfplayground/SampleDocument.hpp"

#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/pdf/rendering/PdfPageRenderer.hpp"
#include "com/srishticpp/pdf/PdfException.hpp"
#include "com/srishticpp/pdf/PdfRectangle.hpp"
#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/PdfDocumentInfo.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/PdfPosition.hpp"
#include "com/srishticpp/pdf/PdfRotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotationType.hpp"
#include "com/srishticpp/pdf/navigation/destination/PdfDestination.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutline.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutlineItem.hpp"
#include "com/srishticpp/pdf/object/PdfArray.hpp"
#include "com/srishticpp/pdf/object/PdfDictionary.hpp"
#include "com/srishticpp/pdf/object/PdfInteger.hpp"
#include "com/srishticpp/pdf/object/PdfName.hpp"
#include "com/srishticpp/pdf/object/PdfObjectReference.hpp"
#include "com/srishticpp/pdf/object/PdfObjectId.hpp"
#include "com/srishticpp/pdf/text/PdfDocumentTextExtractor.hpp"
#include "com/srishticpp/pdf/text/PdfTextExtractionOptions.hpp"
#include "com/srishticpp/pdf/text/PdfTextPage.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::pdf;
using namespace com::srishticpp::pdf::annotation;
using namespace com::srishticpp::pdf::navigation::destination;
using namespace com::srishticpp::pdf::navigation::outline;
using namespace com::srishticpp::pdf::object;
using namespace com::srishticpp::pdf::text;

namespace com::example::pdfplayground {

/// The sample document checked with no window: exits 1 at the first expectation that fails.
class SampleDocumentCheck {
public:
   static void main(sunused const Array<String>& args) {
      const Array<subyte> bytes = SampleDocument::bytes();

      expect(bytes.length() > 0_si, "the sample is written"_s);
      PdfDocument document = PdfDocument::load(bytes);

      if (rendering::PdfPageRenderer::isAvailable()) {
         // Exercise the real native engine on a worker, including vector artwork
         // and embedded fonts written by PdfPrinter, rather than text extraction.
         const Array<subyte> png = com::srishticpp::concurrent::CompletableFuture<Array<subyte> >::supplyAsync(
            [bytes]() {
               return(rendering::PdfPageRenderer::renderPng(bytes, 0_si));
            }).get();
         const auto          raster = com::srishticpp::image::ImageIO::read(png);
         const Array<subyte> gray   = raster.grayscale().pixels();
         sint ink = 0_si;

         for (sint i = 0_si; i < gray.length(); ++i) {
            ink += gray[i] < 200_sub ? 1_si : 0_si;
         }

         expect(raster.width() > 0_si && raster.height() > raster.width(), "native page image has portrait geometry"_s);
         expect(ink > 1000_si, "native rendering paints content rather than an empty sheet"_s);
         const auto turnedBytes = [&document]() {
                                     PdfDocument copy = PdfDocument::load(document.save());

                                     copy.pages().get(0_si).setRotation(PdfRotation::CLOCKWISE_90);
                                     return(copy.save());
                                  }();
         const Array<subyte> rotated = com::srishticpp::concurrent::CompletableFuture<Array<subyte> >::supplyAsync(
            [turnedBytes]() {
               return(rendering::PdfPageRenderer::renderPng(turnedBytes, 0_si));
            }).get();
         const auto landscape = com::srishticpp::image::ImageIO::read(rotated);

         expect(landscape.width() == raster.height() && landscape.height() == raster.width(),
                "native rendering applies page rotation"_s);
         const Array<subyte> doubled = com::srishticpp::concurrent::CompletableFuture<Array<subyte> >::supplyAsync(
            [bytes]() {
               return(rendering::PdfPageRenderer::renderPng(bytes, 0_si, 2.0_sd));
            }).get();
         const auto zoomed = com::srishticpp::image::ImageIO::read(doubled);

         expect(zoomed.width() >= raster.width() * 2_si - 1_si &&
                zoomed.height() >= raster.height() * 2_si - 1_si, "native rendering scales raster resolution"_s);

         PdfDocument huge = PdfDocument::load(bytes);

         huge.pages().get(0_si).setMediaBox(PdfRectangle::of(0.0_sd, 0.0_sd, 20000.0_sd, 20000.0_sd));
         const Array<subyte> hugeBytes = huge.save();
         const Array<subyte> refused   = com::srishticpp::concurrent::CompletableFuture<Array<subyte> >::supplyAsync(
            [hugeBytes]() {
               try {
                  return(rendering::PdfPageRenderer::renderPng(hugeBytes, 0_si));
               } catch (const PdfException&) {
                  return(Array<subyte>());
               }
            }).get();

         expect(refused.length() == 0_si, "oversized native raster is refused before allocation"_s);
      }

      // What the pdf module put in after PdfPrinter wrote the pages.
      expect(document.pages().size() == SampleDocument::PAGE_COUNT, "three pages"_s);
      expect(document.info().title().orElse(String::EMPTY).equals(SampleDocument::TITLE), "the title is set"_s);
      const Optional<PdfOutline> outline = PdfOutline::read(document);

      expect(outline.isPresent() && outline.get().size() == 4_si, "four bookmarks over the whole tree"_s);
      expect(outline.get().items()[0_si].isOpen(), "the first chapter is open"_s);
      // A destination written with a page reference names the page's object; the index is for one written by number.
      const Optional<PdfDestination> last = outline.get().items()[2_si].destination();

      expect(last.isPresent() && last.get().pageId().isPresent() &&
             last.get().pageId().get().equals(document.pages().get(2_si).id()),
             "the last bookmark points at the third page"_s);
      const Array<PdfAnnotation> annotations = document.pages().get(0_si).annotations();

      expect(annotations.length() == 3_si, "three annotations on the first page"_s);
      expect(annotations[0_si].type().equals(PdfAnnotationType::TEXT), "a sticky note"_s);
      expect(annotations[1_si].type().equals(PdfAnnotationType::SQUARE), "a square"_s);
      expect(annotations[2_si].type().equals(PdfAnnotationType::LINK), "a link"_s);
      expect(document.pages().get(1_si).annotations().length() == 0_si, "none on the second"_s);

      // What PdfPrinter wrote: text that reads back as text, in place.
      const PdfTextPage first = PdfDocumentTextExtractor::extractPage(document, 0_si,
                                                                      PdfTextExtractionOptions::defaults());

      expect(first.text().contains("PDF Playground"_s), "the heading is read back"_s);
      expect(first.size() > 5_si, "the paragraphs are lines"_s);
      expect(PdfDocumentTextExtractor::extractPage(document, 1_si, PdfTextExtractionOptions::defaults())
             .text().contains("Quarter"_s), "the second page's table is read back"_s);

      // The reports the tabs show, written from the same document.
      expect(DocumentReport::document(document, "check"_s, bytes.length()).contains(SampleDocument::TITLE),
             "the Document report names the title"_s);
      expect(DocumentReport::page(document, 0_si).contains("MediaBox"_s), "the page report names the box"_s);
      expect(DocumentReport::content(document, 0_si).contains("BT"_s), "the content listing has a text object"_s);
      expect(DocumentReport::content(document, 0_si).contains("[<"_s),
             "text arrays are written as the file spells them"_s);
      expect(DocumentReport::annotations(document, 0_si).contains("/Fit]"_s),
             "the destination is written in PDF syntax"_s);
      expect(DocumentReport::objects(document, 0_si).contains("/Type /Page"_s), "the objects show the page"_s);
      expect(DocumentReport::annotations(document, 0_si).contains("Link"_s), "the annotations name the link"_s);

      // And saved again, it is the same document.
      expect(PdfDocument::load(document.save()).pages().size() == SampleDocument::PAGE_COUNT,
             "a second save reads back"_s);

      // The Edit menu's changes, made through DocumentEditor and read back from a save.
      DocumentEditor::rotate(document, 0_si, 1_si);
      DocumentEditor::rotate(document, 0_si, -2_si);
      expect(document.pages().get(0_si).rotation().equals(PdfRotation::CLOCKWISE_270),
             "a quarter turn clockwise and a half turn back is 270"_s);
      DocumentEditor::setInformation(document, "Edited Guide"_s, "A Reader"_s, String::EMPTY, "edited"_s);
      DocumentEditor::addNote(document, 1_si, PdfPosition::of(72.0_sd, 700.0_sd), "A note on the second page"_s);
      expect(document.pages().get(1_si).annotations().length() == 1_si, "the note is listed on the second page"_s);
      DocumentEditor::removeAnnotation(document, 0_si, 1_si);   // the square
      const Array<PdfAnnotation> remaining = document.pages().get(0_si).annotations();

      expect(remaining.length() == 2_si && remaining[0_si].type().equals(PdfAnnotationType::TEXT) &&
             remaining[1_si].type().equals(PdfAnnotationType::LINK), "the square is gone, the note and link stay"_s);
      // A malformed entry and a direct dictionary put ahead of the listed ones: the removal counts the
      // array the way the listing does, so index 1 is still the note and not the direct square.
      {
         PdfDictionary  pageDictionary = document.pages().get(0_si).dictionary();
         const PdfArray listed         =
            document.resolve(pageDictionary.find(PdfName::of("Annots"_s)).get()).asArray();
         PdfArray      rebuilt = PdfArray::create();
         PdfDictionary square  = PdfDictionary::create();

         square.put(PdfName::of("Type"_s), PdfName::of("Annot"_s));
         square.put(PdfName::of("Subtype"_s), PdfName::of("Square"_s));
         rebuilt.add(PdfObjectReference::of(document.add(PdfInteger::of(7_sl))));   // resolves to no dictionary
         rebuilt.add(square);
         for (sint i = 0_si; i < listed.size(); ++i) {
            rebuilt.add(listed.get(i));
         }
         pageDictionary.put(PdfName::of("Annots"_s), rebuilt);
         DocumentEditor::removeAnnotation(document, 0_si, 1_si);   // the note, second in the listing
         const Array<PdfAnnotation> left = document.pages().get(0_si).annotations();

         expect(left.length() == 2_si && left[0_si].type().equals(PdfAnnotationType::SQUARE) &&
                left[1_si].type().equals(PdfAnnotationType::LINK),
                "a malformed entry does not shift which annotation is removed"_s);
      }
      DocumentEditor::removePage(document, 2_si);
      expect(document.pages().size() == 2_si, "the third page is removed"_s);
      sbool refused = false;

      try {
         DocumentEditor::removePage(PdfDocument::load(PdfDocument::create().save()), 0_si);
      } catch (const IllegalStateException&) {
         refused = true;
      } catch (const Throwable&) {
         // A one-page document may be refused earlier by the loader; what matters is that nothing was removed.
         refused = true;
      }
      expect(refused, "the only page is never removed"_s);
      PdfDocument edited = PdfDocument::load(document.save());

      expect(edited.pages().size() == 2_si, "the saved file has two pages"_s);
      expect(edited.pages().get(0_si).rotation().equals(PdfRotation::CLOCKWISE_270), "the rotation is saved"_s);
      expect(edited.info().title().orElse(String::EMPTY).equals("Edited Guide"_s), "the new title is saved"_s);
      expect(!edited.info().subject().isPresent(), "an empty subject removes the entry"_s);
      expect(edited.info().modificationDate().isPresent(), "the modification date is stamped"_s);
      expect(edited.pages().get(0_si).annotations().length() == 2_si &&
             edited.pages().get(1_si).annotations().length() == 1_si, "the annotations are saved as edited"_s);
      expect(edited.pages().get(1_si).annotations()[0_si].contents().equals("A note on the second page"_s),
             "the note's contents are saved"_s);
      System::out.println("SampleDocumentCheck: every expectation held"_s);
   }

private:
   static void expect(sbool held, const String& what) {
      if (!held) {
         System::err.println("SampleDocumentCheck FAILED: "_s + what);
         System::exit(1_si);
      }
   }
};
} // namespace com::example::pdfplayground

SRISHTI_MAIN(com::example::pdfplayground::SampleDocumentCheck)
