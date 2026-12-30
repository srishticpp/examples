// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/pdfplayground/DocumentEditor.hpp"

#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/IndexOutOfBoundsException.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/pdf/PdfDocumentInfo.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/PdfRotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotation.hpp"
#include "com/srishticpp/pdf/common/PdfDate.hpp"
#include "com/srishticpp/pdf/object/PdfArray.hpp"
#include "com/srishticpp/pdf/object/PdfDictionary.hpp"
#include "com/srishticpp/pdf/object/PdfInteger.hpp"
#include "com/srishticpp/pdf/object/PdfName.hpp"
#include "com/srishticpp/pdf/object/PdfObject.hpp"
#include "com/srishticpp/pdf/object/PdfObjectReference.hpp"
#include "com/srishticpp/pdf/object/PdfObjectType.hpp"
#include "com/srishticpp/pdf/object/PdfReal.hpp"
#include "com/srishticpp/pdf/object/PdfString.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/SimpleDateFormat.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::pdf;
using namespace com::srishticpp::pdf::annotation;
using namespace com::srishticpp::pdf::common;
using namespace com::srishticpp::pdf::object;
using namespace com::srishticpp::time;

namespace {
/// A note's icon is this many points square.
const sdouble NOTE_SIZE = 20.0_sd;

PdfName key(const String& name) {
   return(PdfName::of(name));
}

PdfArray numbers(const Array<sdouble>& values) {
   PdfArray array = PdfArray::create();

   for (sint i = 0_si; i < values.length(); ++i) {
      array.add(PdfReal::of(values[i]));
   }
   return(array);
}

PdfPage pageAt(const PdfDocument& document, sint index) {
   const PdfPages pages = document.pages();

   if (index < 0_si || index >= pages.size()) {
      throw IndexOutOfBoundsException(String::format("Page index out of range [index={}, pages={}]"_s, index,
                                                     pages.size()));
   }
   return(pages.get(index));
}

/// The page's /Annots array, followed through a reference; null-state when the page lists none.
PdfArray annotationsOf(const PdfDocument& document, const PdfPage& page) {
   const Optional<PdfObject> entry = page.dictionary().find(key("Annots"_s));

   if (!entry.isPresent()) {
      return(PdfArray(null));
   }
   const PdfObject resolved = document.resolve(entry.get());

   return(resolved.is(PdfObjectType::ARRAY) ? resolved.asArray() : PdfArray(null));
}

/// Tells the document that the page, and the array its /Annots names if indirect, changed.
void changed(PdfDocument& document, const PdfPage& page) {
   const Optional<PdfObject> entry = page.dictionary().find(key("Annots"_s));

   if (entry.isPresent() && entry.get().is(PdfObjectType::REFERENCE)) {
      document.markChanged(entry.get().asReference().id());
   }
   document.markChanged(page.id());
}

Optional<String> presentOrEmpty(const String& value) {
   return(value.isEmpty() ? Optional<String>::empty() : Optional<String>::of(value));
}
} // namespace

void DocumentEditor::rotate(PdfDocument document, sint pageIndex, sint quarterTurns) {
   document.requireNonNull("document");
   PdfPage           page     = pageAt(document, pageIndex);
   const PdfRotation step     = quarterTurns >= 0_si ? PdfRotation::CLOCKWISE_90 : PdfRotation::CLOCKWISE_270;
   PdfRotation       rotation = page.rotation();

   for (sint i = 0_si; i < (quarterTurns < 0_si ? -quarterTurns : quarterTurns) % 4_si; ++i) {
      rotation = rotation.plus(step);
   }
   page.setRotation(rotation);
   touched(document);
}

void DocumentEditor::removePage(PdfDocument document, sint pageIndex) {
   document.requireNonNull("document");
   (void)pageAt(document, pageIndex);
   if (document.pages().size() == 1_si) {
      throw IllegalStateException("Cannot remove the only page: a PDF must have a page"_s);
   }
   document.pages().removeAt(pageIndex);
   touched(document);
}

PdfObjectId DocumentEditor::addNote(PdfDocument document, sint pageIndex, const PdfPosition& at,
                                    const String& text) {
   document.requireNonNull("document");
   at.requireNonNull("at");
   text.requireNonNull("text");
   PdfPage       page = pageAt(document, pageIndex);
   PdfDictionary note = PdfDictionary::create();

   note.put(key("Type"_s), key("Annot"_s));
   note.put(key("Subtype"_s), key("Text"_s));
   note.put(key("Rect"_s), numbers(Array<sdouble>::of(at.x(), at.y() - NOTE_SIZE, at.x() + NOTE_SIZE, at.y())));
   note.put(key("Contents"_s), PdfString::ofText(text));
   note.put(key("T"_s), PdfString::ofText("Playground"_s));
   note.put(key("Name"_s), key("Comment"_s));
   note.put(key("C"_s), numbers(Array<sdouble>::of(1.0_sd, 0.9_sd, 0.3_sd)));
   note.put(key("F"_s), PdfInteger::of(4_sl));   // Print
   const PdfObjectId id          = document.add(note);
   PdfArray          annotations = annotationsOf(document, page);

   if (annotations.isNull()) {
      annotations = PdfArray::create();
      page.dictionary().put(key("Annots"_s), annotations);
   }
   annotations.add(PdfObjectReference::of(id));
   changed(document, page);
   touched(document);
   return(id);
}

void DocumentEditor::removeAnnotation(PdfDocument document, sint pageIndex, sint annotationIndex) {
   document.requireNonNull("document");
   PdfPage page = pageAt(document, pageIndex);
   const Array<PdfAnnotation> listed = page.annotations();

   if (annotationIndex < 0_si || annotationIndex >= listed.length()) {
      throw IndexOutOfBoundsException(String::format("Annotation index out of range [index={}, annotations={}]"_s,
                                                     annotationIndex, listed.length()));
   }
   PdfArray annotations = annotationsOf(document, page);

   if (annotations.isNull()) {
      return;
   }
   // The listing keeps the entries that resolve to a dictionary and skips the rest, so the array is
   // walked with that one test and nothing else: an entry the listing skipped is not counted here
   // either, whatever it is, or every index after it would name the wrong annotation. Where the
   // listed annotation came by reference, the entry found must be that reference.
   const PdfObjectId wanted = listed[annotationIndex].id();
   sint seen = 0_si;

   for (sint i = 0_si; i < annotations.size(); ++i) {
      const PdfObject element = annotations.get(i);

      if (!document.resolve(element).is(PdfObjectType::DICTIONARY)) {
         continue;
      }
      if (seen == annotationIndex) {
         if (!wanted.isNull() &&
             !(element.is(PdfObjectType::REFERENCE) && element.asReference().id().equals(wanted))) {
            throw IllegalStateException(String::format(
                                           "Annotation array does not match the page's listing [index={}, object={}]"_s,
                                           annotationIndex, wanted.toString()));
         }
         annotations.removeAt(i);
         break;
      }
      ++seen;
   }
   changed(document, page);
   touched(document);
}

void DocumentEditor::setInformation(PdfDocument document, const String& title, const String& author,
                                    const String& subject, const String& keywords) {
   document.requireNonNull("document");
   title.requireNonNull("title");
   author.requireNonNull("author");
   subject.requireNonNull("subject");
   keywords.requireNonNull("keywords");
   PdfDocumentInfo info = document.info();

   info.setTitle(presentOrEmpty(title));
   info.setAuthor(presentOrEmpty(author));
   info.setSubject(presentOrEmpty(subject));
   info.setKeywords(presentOrEmpty(keywords));
   touched(document);
}

void DocumentEditor::touched(PdfDocument& document) {
   // A PDF date is D:YYYYMMDDHHmmSS; the local time, with no zone written, is what most writers put.
   const SimpleDateFormat  format("yyyyMMddHHmmss"_s);
   const Optional<PdfDate> now = PdfDate::parse("D:"_s + format.format(Date()));

   if (now.isPresent()) {
      document.info().setModificationDate(now);
   }
}
} // namespace com::example::pdfplayground
