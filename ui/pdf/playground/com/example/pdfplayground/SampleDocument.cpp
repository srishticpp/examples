// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/pdfplayground/SampleDocument.hpp"

#include "com/example/pdfplayground/GuidePages.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/PdfDocumentInfo.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/PdfRectangle.hpp"
#include "com/srishticpp/pdf/navigation/destination/PdfDestination.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutlineItem.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutlineWriter.hpp"
#include "com/srishticpp/pdf/object/PdfArray.hpp"
#include "com/srishticpp/pdf/object/PdfDictionary.hpp"
#include "com/srishticpp/pdf/object/PdfInteger.hpp"
#include "com/srishticpp/pdf/object/PdfName.hpp"
#include "com/srishticpp/pdf/object/PdfObjectReference.hpp"
#include "com/srishticpp/pdf/object/PdfReal.hpp"
#include "com/srishticpp/pdf/object/PdfString.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::pdf;
using namespace com::srishticpp::pdf::navigation::destination;
using namespace com::srishticpp::pdf::navigation::outline;
using namespace com::srishticpp::pdf::object;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::print;

const String SampleDocument::TITLE("PDF Playground Guide");
const sint   SampleDocument::PAGE_COUNT = 3_si;

namespace {
PdfName key(const String& name) {
   return(PdfName::of(name));
}

/// A destination showing the whole of @p page.
PdfDestination fit(const PdfPage& page) {
   PdfArray array = PdfArray::create();

   array.add(PdfObjectReference::of(page.id()));
   array.add(key("Fit"_s));
   return(PdfDestination::read(array).get());
}

/// @p box, given in the canvas's points from the text area's top left, as the page's own rectangle.
PdfRectangle onPage(const PageSetup& paper, const Rectangle& box) {
   const sdouble left = paper.leftMargin() + box.x();
   const sdouble top  = paper.pageHeight() - paper.topMargin() - box.y();

   return(PdfRectangle::of(left, top - box.height(), left + box.width(), top));
}

PdfArray numbers(const Array<sdouble>& values) {
   PdfArray array = PdfArray::create();

   for (sint i = 0_si; i < values.length(); ++i) {
      array.add(PdfReal::of(values[i]));
   }
   return(array);
}

/// An annotation of @p subtype over @p rectangle, printed, in @p colour.
PdfDictionary annotation(const String& subtype, const PdfRectangle& rectangle, const String& contents,
                         const Array<sdouble>& colour) {
   PdfDictionary made = PdfDictionary::create();

   made.put(key("Type"_s), key("Annot"_s));
   made.put(key("Subtype"_s), key(subtype));
   made.put(key("Rect"_s), numbers(Array<sdouble>::of(rectangle.lowerLeftX(), rectangle.lowerLeftY(),
                                                      rectangle.upperRightX(), rectangle.upperRightY())));
   made.put(key("Contents"_s), PdfString::ofText(contents));
   made.put(key("C"_s), numbers(colour));
   made.put(key("F"_s), PdfInteger::of(4_sl));   // Print
   return(made);
}

/// Puts the note, the square and the link on @p first; the link goes to @p third.
void annotate(PdfDocument& document, const PdfPage& first, const PdfPage& third, const PageSetup& paper) {
   PdfDictionary note = annotation("Text"_s, onPage(paper, GuidePages::noteBox(paper)),
                                   "A sticky note. The pdf module put it here after PdfPrinter wrote the page."_s,
                                   Array<sdouble>::of(1.0_sd, 0.8_sd, 0.2_sd));

   note.put(key("T"_s), PdfString::ofText("Playground"_s));
   note.put(key("Name"_s), key("Comment"_s));

   PdfDictionary square = annotation("Square"_s, onPage(paper, GuidePages::figureFrame()),
                                     "Figure 1, framed by a Square annotation."_s,
                                     Array<sdouble>::of(0.2_sd, 0.4_sd, 0.8_sd));
   PdfDictionary link = annotation("Link"_s, onPage(paper, GuidePages::linkBox()), "Goes to the third page."_s,
                                   Array<sdouble>::of(0.1_sd, 0.45_sd, 0.9_sd));

   link.put(key("Dest"_s), fit(third).toArray());
   link.put(key("Border"_s), numbers(Array<sdouble>::of(0.0_sd, 0.0_sd, 1.0_sd)));

   PdfArray annotations = PdfArray::create();

   annotations.add(PdfObjectReference::of(document.add(note)));
   annotations.add(PdfObjectReference::of(document.add(square)));
   annotations.add(PdfObjectReference::of(document.add(link)));
   first.dictionary().put(key("Annots"_s), annotations);
   document.markChanged(first.id());
}
} // namespace

Array<subyte> SampleDocument::bytes() {
   // The pages, painted and written as a PDF by the ui module...
   const PageSetup paper = PageSetup::a4();
   const PrintJob  job(TITLE, SafePointer<Printable>(SafePointer<GuidePages>::create()), paper);
   PdfDocument     document = PdfDocument::load(PdfPrinter::toBytes(job));
   // ...and the rest by the pdf module: the information dictionary, the bookmarks, the annotations.
   PdfDocumentInfo info = document.info();

   info.setTitle(Optional<String>::of(TITLE));
   info.setAuthor(Optional<String>::of("Srishti UI examples"_s));
   info.setSubject(Optional<String>::of("What the pdf module reads and writes"_s));
   info.setKeywords(Optional<String>::of("pdf, playground, srishti"_s));

   const PdfPages pages = document.pages();
   const PdfPage  first = pages.get(0_si);
   const PdfPage  third = pages.get(2_si);
   const Array<PdfOutlineItem> sections = Array<PdfOutlineItem>::of(
      PdfOutlineItem::of("Figure 1"_s).withDestination(fit(first)));
   const Array<PdfOutlineItem> chapters = Array<PdfOutlineItem>::of(
      PdfOutlineItem::of("PDF Playground"_s).withDestination(fit(first)).withOpen(true).withChildren(sections),
      PdfOutlineItem::of("Pages and text"_s).withDestination(fit(pages.get(1_si))),
      PdfOutlineItem::of("Annotations and bookmarks"_s).withDestination(fit(third)));

   (void)PdfOutlineWriter::write(document, chapters);
   annotate(document, first, third, paper);
   return(document.save());
}
} // namespace com::example::pdfplayground
