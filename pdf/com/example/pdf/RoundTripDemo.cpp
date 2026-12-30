// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti PDF: write a one-page document, save it, read it back, extract it.
//
// The `pdf` module is a document model rather than a page-description toolkit:
// a PdfDocument owns the objects, a page is a dictionary inside it, and what
// the page draws is a content stream the page names. `PdfDocument::create()`
// makes a catalog and an EMPTY page tree, so a caller that wants a page builds
// one -- which is what the first half of this demo does, once, in full.
//
// The second half is the part most callers reach for: load bytes, ask for the
// pages, extract the text.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/PdfDocumentInfo.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/object/PdfArray.hpp"
#include "com/srishticpp/pdf/object/PdfDictionary.hpp"
#include "com/srishticpp/pdf/object/PdfInteger.hpp"
#include "com/srishticpp/pdf/object/PdfName.hpp"
#include "com/srishticpp/pdf/object/PdfObject.hpp"
#include "com/srishticpp/pdf/object/PdfObjectReference.hpp"
#include "com/srishticpp/pdf/object/PdfReal.hpp"
#include "com/srishticpp/pdf/object/PdfStream.hpp"
#include "com/srishticpp/pdf/object/PdfStreamData.hpp"
#include "com/srishticpp/pdf/text/PdfDocumentTextExtractor.hpp"
#include "com/srishticpp/pdf/text/PdfTextExtractionResult.hpp"

using namespace com::srishticpp::pdf::object;
using namespace com::srishticpp::pdf::text;
using namespace com::srishticpp::pdf;
// lang namespace: Array, String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::pdf {

/// Writes a one-page PDF, reads it back, and extracts its text.
class RoundTripDemo {
public:
   static void main(sunused const Array<String>& args) {
      // --- write ------------------------------------------------------------
      PdfDocument document = PdfDocument::create();

      // Helvetica is one of the standard 14: no font file is embedded, and the
      // module carries its metrics, so the text still measures correctly.
      PdfDictionary font = PdfDictionary::create();

      put(font, "Type"_s, PdfName::of("Font"_s));
      put(font, "Subtype"_s, PdfName::of("Type1"_s));
      put(font, "BaseFont"_s, PdfName::of("Helvetica"_s));
      put(font, "Encoding"_s, PdfName::of("WinAnsiEncoding"_s));

      PdfDictionary fonts     = PdfDictionary::create();
      PdfDictionary resources = PdfDictionary::create();

      put(fonts, "F1"_s, font);
      put(resources, "Font"_s, fonts);

      // A content stream is instructions, not text: begin text, choose a font
      // and size, move to a point, show a string, end text.
      const String drawing =
         "BT /F1 24 Tf 72 700 Td (Hello from the Srishti PDF module.) Tj ET"_s;
      const PdfStream contents =
         PdfStream::create(PdfDictionary::create(),
                           PdfStreamData::of(drawing.getBytes()));

      // create() leaves the page tree empty, so the page is wired in by hand.
      const PdfObject treeRef =
         document.catalog().find(PdfName::of("Pages"_s)).get();
      PdfDictionary tree = document.resolve(treeRef).asDictionary();
      PdfDictionary page = PdfDictionary::create();
      PdfArray      box  = PdfArray::create();

      box.add(PdfReal::of(0.0));
      box.add(PdfReal::of(0.0));
      box.add(PdfReal::of(612.0)); // US Letter, in points
      box.add(PdfReal::of(792.0));
      put(page, "Type"_s, PdfName::of("Page"_s));
      put(page, "Parent"_s, treeRef);
      put(page, "MediaBox"_s, box);
      put(page, "Resources"_s, resources);
      // A stream is always an object of its own -- the writer refuses one
      // written inside another object -- so it is added and referenced.
      put(page, "Contents"_s,
          PdfObjectReference::of(document.add(contents)));

      PdfArray kids = PdfArray::create();

      kids.add(PdfObjectReference::of(document.add(page)));
      tree.put(PdfName::of("Kids"_s), kids);
      tree.put(PdfName::of("Count"_s), PdfInteger::of(1_sl));

      document.info().setTitle(Optional<String>::of("A one-page document"_s));

      const Array<subyte> bytes = document.save();

      System::out.formatln("saved     = {} bytes"_s, bytes.length());

      // --- read it back -----------------------------------------------------
      PdfDocument   reloaded = PdfDocument::load(bytes);
      const PdfPage first    = reloaded.pages().get(0_si);

      System::out.println("version   = "_s + reloaded.versionText());
      // Optional rather than a string: a file that states no title and one
      // stating an empty one are different, and only the file can say which.
      System::out.println("title     = "_s +
                          reloaded.info().title().orElse("(none)"_s));
      System::out.println("pages     = "_s +
                          String::valueOf(reloaded.pages().size()));
      System::out.println("width     = "_s +
                          String::valueOf(first.mediaBox().width()));
      System::out.println("height    = "_s +
                          String::valueOf(first.mediaBox().height()));

      // Extraction walks the content stream and reports the glyphs the page
      // draws, in the order it draws them.
      const PdfTextExtractionResult text =
         PdfDocumentTextExtractor::extract(reloaded);

      System::out.println("text      = "_s + text.text());
   }

private:
   static void put(PdfDictionary& dictionary, const String& key,
                   const PdfObject& value) {
      dictionary.put(PdfName::of(key), value);
   }
};
} // namespace com::example::pdf

SRISHTI_MAIN(com::example::pdf::RoundTripDemo)
