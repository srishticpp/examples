// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti PDF: read the conversation a commented document has with itself.
//
// A commented PDF is a flat list of annotations in the page's /Annots, and the
// conversation is written in the entries pointing backwards: each reply names
// what it answers in /IRT. PdfAnnotationReplies reads that list once and
// answers the question the list cannot -- given a remark, what answers it.
//
// Two things the format makes easy to get wrong, and this demo shows both:
// a reply may answer a reply, so a thread is a TREE; and an /RT of Group is
// not a reply at all, but the review status of the remark it names.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotationReplies.hpp"
#include "com/srishticpp/pdf/annotation/PdfMarkupAnnotation.hpp"
#include "com/srishticpp/pdf/object/PdfArray.hpp"
#include "com/srishticpp/pdf/object/PdfBoolean.hpp"
#include "com/srishticpp/pdf/object/PdfDictionary.hpp"
#include "com/srishticpp/pdf/object/PdfInteger.hpp"
#include "com/srishticpp/pdf/object/PdfName.hpp"
#include "com/srishticpp/pdf/object/PdfObject.hpp"
#include "com/srishticpp/pdf/object/PdfObjectId.hpp"
#include "com/srishticpp/pdf/object/PdfObjectReference.hpp"
#include "com/srishticpp/pdf/object/PdfString.hpp"

using namespace com::srishticpp::pdf::annotation;
using namespace com::srishticpp::pdf::object;
using namespace com::srishticpp::pdf;
// lang namespace: Array, String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::pdf {

/// Builds a commented document and prints its annotation threads as trees.
class CommentsDemo {
public:
   static void main(sunused const Array<String>& args) {
      PdfDocument   document = commented();
      const PdfPage page     = document.pages().get(0_si);

      System::out.println("annotations = "_s +
                          String::valueOf(page.annotations().length()));

      // A popup window is machinery belonging to the note that opens it, so it
      // is not a remark and appears in no thread.
      const PdfAnnotationReplies threads =
         PdfAnnotationReplies::of(page.annotations());

      System::out.println("remarks     = "_s + String::valueOf(threads.size()));

      const Array<PdfAnnotation> started = threads.topLevel();

      for (sint i = 0_si; i < started.length(); ++i) {
         show(threads, started[i], "* "_s);
      }
   }

private:
   /** Prints one remark, its status, and -- recursively -- its replies. */
   static void show(const PdfAnnotationReplies& threads,
                    const PdfAnnotation& annotation, const String& indent) {
      const PdfMarkupAnnotation remark = PdfMarkupAnnotation::of(annotation);

      System::out.formatln("{}{}: {}"_s, indent, remark.title(), annotation.contents());

      // Not replies: an /RT of Group shares the properties of the remark it
      // names, which is how a review status is written.
      const Array<PdfAnnotation> shared = threads.groupedWith(annotation);

      for (sint i = 0_si; i < shared.length(); ++i) {
         System::out.formatln("{}  [status: {}]"_s, indent, PdfMarkupAnnotation::of(shared[i]).state());
      }

      // Direct replies only; a reply of its own may have replies.
      const Array<PdfAnnotation> answers = threads.repliesTo(annotation);

      for (sint i = 0_si; i < answers.length(); ++i) {
         show(threads, answers[i], "  "_s + indent);
      }
   }

   static void put(PdfDictionary& dictionary, const String& key,
                   const PdfObject& value) {
      dictionary.put(PdfName::of(key), value);
   }

   /** A text annotation by @p author saying @p text. */
   static PdfDictionary remarkOf(const String& author, const String& text) {
      PdfDictionary annotation = PdfDictionary::create();

      put(annotation, "Type"_s, PdfName::of("Annot"_s));
      put(annotation, "Subtype"_s, PdfName::of("Text"_s));
      put(annotation, "T"_s, PdfString::ofText(author));
      put(annotation, "Contents"_s, PdfString::ofText(text));
      return(annotation);
   }

   /** A one-page document carrying a note, its window, and a conversation. */
   static PdfDocument commented() {
      PdfDocument   document = PdfDocument::create();
      PdfDictionary note     = remarkOf("Reviewer A"_s,
                                        "This figure needs a caption."_s);
      const PdfObjectId noteId = document.add(note);

      // The window carries whether the note is shown open, which is where a
      // producer writes it rather than on the note itself.
      PdfDictionary window = PdfDictionary::create();

      put(window, "Type"_s, PdfName::of("Annot"_s));
      put(window, "Subtype"_s, PdfName::of("Popup"_s));
      put(window, "Parent"_s, PdfObjectReference::of(noteId));
      put(window, "Open"_s, PdfBoolean::of(true));

      const PdfObjectId windowId = document.add(window);

      put(note, "Popup"_s, PdfObjectReference::of(windowId));

      PdfDictionary reply = remarkOf("Reviewer B"_s,
                                     "Agreed, and it needs a number too."_s);

      put(reply, "IRT"_s, PdfObjectReference::of(noteId));
      put(reply, "RT"_s, PdfName::of("R"_s));

      const PdfObjectId replyId = document.add(reply);
      // A reply to the reply, which states no /RT at all -- and /R is what
      // that means.
      PdfDictionary deeper = remarkOf("Reviewer A"_s,
                                      "Numbered in the next revision."_s);

      put(deeper, "IRT"_s, PdfObjectReference::of(replyId));

      // The status entry: /RT /Group, an empty remark, and /State is the point
      // of it.
      PdfDictionary status = remarkOf("Reviewer B"_s, String::EMPTY);

      put(status, "IRT"_s, PdfObjectReference::of(noteId));
      put(status, "RT"_s, PdfName::of("Group"_s));
      put(status, "State"_s, PdfString::ofText("Accepted"_s));
      put(status, "StateModel"_s, PdfString::ofText("Review"_s));

      PdfArray annotations = PdfArray::create();

      annotations.add(PdfObjectReference::of(noteId));
      annotations.add(PdfObjectReference::of(windowId));
      annotations.add(PdfObjectReference::of(replyId));
      annotations.add(PdfObjectReference::of(document.add(deeper)));
      annotations.add(PdfObjectReference::of(document.add(status)));

      const PdfObject treeRef =
         document.catalog().find(PdfName::of("Pages"_s)).get();
      PdfDictionary tree = document.resolve(treeRef).asDictionary();
      PdfDictionary page = PdfDictionary::create();

      put(page, "Type"_s, PdfName::of("Page"_s));
      put(page, "Parent"_s, treeRef);
      put(page, "Annots"_s, annotations);

      PdfArray kids = PdfArray::create();

      kids.add(PdfObjectReference::of(document.add(page)));
      tree.put(PdfName::of("Kids"_s), kids);
      tree.put(PdfName::of("Count"_s), PdfInteger::of(1_sl));
      return(document);
   }
};
} // namespace com::example::pdf

SRISHTI_MAIN(com::example::pdf::CommentsDemo)
