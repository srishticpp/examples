// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/pdfplayground/DocumentReport.hpp"

#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/pdf/PdfDocumentInfo.hpp"
#include "com/srishticpp/pdf/PdfPage.hpp"
#include "com/srishticpp/pdf/PdfPages.hpp"
#include "com/srishticpp/pdf/PdfRotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotation.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotationFlags.hpp"
#include "com/srishticpp/pdf/annotation/PdfAnnotationType.hpp"
#include "com/srishticpp/pdf/annotation/PdfMarkupAnnotation.hpp"
#include "com/srishticpp/pdf/common/PdfDate.hpp"
#include "com/srishticpp/pdf/contentstream/PdfContentOperation.hpp"
#include "com/srishticpp/pdf/contentstream/PdfContentOperationSequence.hpp"
#include "com/srishticpp/pdf/contentstream/PdfContentStreamReader.hpp"
#include "com/srishticpp/pdf/contentstream/PdfPageContentStream.hpp"
#include "com/srishticpp/pdf/form/PdfFieldType.hpp"
#include "com/srishticpp/pdf/form/PdfForm.hpp"
#include "com/srishticpp/pdf/form/PdfFormField.hpp"
#include "com/srishticpp/pdf/metadata/PdfDocumentMetadata.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutline.hpp"
#include "com/srishticpp/pdf/object/PdfArray.hpp"
#include "com/srishticpp/pdf/object/PdfDictionary.hpp"
#include "com/srishticpp/pdf/object/PdfName.hpp"
#include "com/srishticpp/pdf/object/PdfObject.hpp"
#include "com/srishticpp/pdf/object/PdfObjectId.hpp"
#include "com/srishticpp/pdf/object/PdfObjectType.hpp"
#include "com/srishticpp/pdf/object/PdfStream.hpp"
#include "com/srishticpp/pdf/object/PdfString.hpp"
#include "com/srishticpp/pdf/parser/PdfParseIssue.hpp"
#include "com/srishticpp/pdf/text/PdfDocumentTextExtractor.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::pdf;
using namespace com::srishticpp::pdf::annotation;
using namespace com::srishticpp::pdf::contentstream;
using namespace com::srishticpp::pdf::form;
using namespace com::srishticpp::pdf::metadata;
using namespace com::srishticpp::pdf::navigation::outline;
using namespace com::srishticpp::pdf::object;
using namespace com::srishticpp::pdf::parser;
using namespace com::srishticpp::pdf::text;

namespace {
/// How deep into nested containers the object listing goes before summarising.
const sint MAXIMUM_DEPTH = 6_si;
/// How many entries of one dictionary or array the object listing writes.
const sint MAXIMUM_ENTRIES = 200_si;
/// How many operations the content listing writes before counting the rest.
const sint MAXIMUM_OPERATIONS = 20000_si;
/// A scalar array of at most this many elements is written on one line.
const sint INLINE_ARRAY = 8_si;
/// How many operations a page's content may hold before it is refused: sixteen times the reader's
/// default, which real pages exceed (a printer test form draws its grid in 70,000 operations) and
/// which a desktop has the memory for.
const sint OPERATION_LIMIT = 1048576_si;

PdfName key(const String& name) {
   return(PdfName::of(name));
}

/// The page's operations, read under the playground's own limit rather than the reader's default.
PdfContentOperationSequence operationsOf(const PdfPageContentStream& stream) {
   return(PdfContentStreamReader::read(stream.decodedBytes(), OPERATION_LIMIT));
}

/// One fact: the label in a column, then the value.
void fact(StringBuilder& out, const String& label, const String& value) {
   out.append(String::format("{:<16}{}\n"_s, label, value));
}

String orDash(const Optional<String>& value) {
   return(value.isPresent() && !value.get().isEmpty() ? value.get() : "-"_s);
}

String dateText(const Optional<PdfDate>& value) {
   return(value.isPresent() ? value.get().toString() : "-"_s);
}

String number(sdouble value) {
   // Whole points as whole numbers, the rest to a tenth: a box is rarely finer.
   return(value == Math::floor(value) ? String::format("{:.0f}"_s, value) : String::format("{:.1f}"_s, value));
}

String idText(const PdfObjectId& id) {
   return(String::format("{} {} obj"_s, id.objectNumber(), id.generation()));
}

/// The names of @p names, comma-separated.
String joined(const Array<PdfName>& names) {
   StringBuilder out;

   for (sint i = 0_si; i < names.length(); ++i) {
      if (i > 0_si) {
         out.append(", "_s);
      }
      out.append('/').append(names[i].value());
   }
   return(names.length() == 0_si ? "-"_s : out.toString());
}

String joined(const Array<sdouble>& values) {
   StringBuilder out;

   for (sint i = 0_si; i < values.length(); ++i) {
      if (i > 0_si) {
         out.append(' ');
      }
      out.append(number(values[i]));
   }
   return(out.toString());
}

void indentTo(StringBuilder& out, sint indent) {
   for (sint i = 0_si; i < indent; ++i) {
      out.append(' ');
   }
}

sbool isContainer(const PdfObject& object) {
   return(object.is(PdfObjectType::ARRAY) || object.is(PdfObjectType::DICTIONARY) ||
          object.is(PdfObjectType::STREAM));
}

/**
 * A scalar as the file spells it. A string is `<hex>` when it was written in
 * hexadecimal -- glyph codes, mostly -- and `(text)` otherwise, with the
 * delimiters escaped; names, numbers, booleans, null and references already
 * print that way.
 */
void scalar(StringBuilder& out, const PdfObject& object) {
   if (!object.is(PdfObjectType::STRING)) {
      out.append(object.toString());
      return;
   }
   const PdfString string = object.asString();

   if (string.isHexadecimal()) {
      const Array<subyte> bytes = string.bytes();

      // A table indexed to produce one character at a time, as the convention allows: a format call per byte
      // was a third of the Content Stream tab's time on a page of hexadecimal strings.
      const schar DIGITS[] = "0123456789ABCDEF";

      out.append('<');
      for (sint i = 0_si; i < bytes.length(); ++i) {
         out.append(DIGITS[(bytes[i] >> 4_sui) & 0x0F_sui]).append(DIGITS[bytes[i] & 0x0F_sui]);
      }
      out.append('>');
      return;
   }
   const String text = string.text();

   out.append('(');
   for (sint i = 0_si; i < text.length(); ++i) {
      const schar c = text.charAt(i);

      if ((c == '(') || (c == ')') || (c == '\\')) {
         out.append('\\');
      }
      out.append(c);
   }
   out.append(')');
}

void write(StringBuilder& out, const PdfObject& object, sint indent, sint depth);

/// Any object on one line, as an operand or a value in a fact is read: containers nested in brackets.
void inlineWrite(StringBuilder& out, const PdfObject& object, sint depth) {
   if (depth >= MAXIMUM_DEPTH) {
      out.append("..."_s);
   } else if (object.is(PdfObjectType::ARRAY)) {
      const PdfArray array = object.asArray();

      out.append('[');
      for (sint i = 0_si; i < array.size(); ++i) {
         if (i > 0_si) {
            out.append(' ');
         }
         inlineWrite(out, array.get(i), depth + 1_si);
      }
      out.append(']');
   } else if (object.is(PdfObjectType::DICTIONARY) || object.is(PdfObjectType::STREAM)) {
      const PdfDictionary dictionary = object.is(PdfObjectType::STREAM) ? object.asStream().dictionary()
                                                                        : object.asDictionary();
      const Array<PdfName> keys = dictionary.keys();

      out.append("<<"_s);
      for (sint i = 0_si; i < keys.length(); ++i) {
         out.append(" /"_s).append(keys[i].value()).append(' ');
         inlineWrite(out, dictionary.find(keys[i]).get(), depth + 1_si);
      }
      out.append(" >>"_s);
   } else {
      scalar(out, object);
   }
}

/// A dictionary as a file writes one, an entry to a line; summarised past the depth limit.
void writeDictionary(StringBuilder& out, const PdfDictionary& dictionary, sint indent, sint depth) {
   if (depth >= MAXIMUM_DEPTH) {
      out.append(String::format("<< ... {} entries >>"_s, dictionary.size()));
      return;
   }
   const Array<PdfName> keys = dictionary.keys();

   out.append("<<\n"_s);
   for (sint i = 0_si; i < keys.length() && i < MAXIMUM_ENTRIES; ++i) {
      indentTo(out, indent + 2_si);
      out.append('/').append(keys[i].value()).append(' ');
      write(out, dictionary.find(keys[i]).get(), indent + 2_si, depth + 1_si);
      out.append('\n');
   }
   if (keys.length() > MAXIMUM_ENTRIES) {
      indentTo(out, indent + 2_si);
      out.append(String::format("... {} more entries\n"_s, keys.length() - MAXIMUM_ENTRIES));
   }
   indentTo(out, indent);
   out.append(">>"_s);
}

void writeArray(StringBuilder& out, const PdfArray& array, sint indent, sint depth) {
   if (depth >= MAXIMUM_DEPTH) {
      out.append(String::format("[ ... {} elements ]"_s, array.size()));
      return;
   }
   sbool flat = array.size() <= INLINE_ARRAY;

   for (sint i = 0_si; flat && i < array.size(); ++i) {
      flat = !isContainer(array.get(i));
   }
   if (flat) {
      out.append('[');
      for (sint i = 0_si; i < array.size(); ++i) {
         if (i > 0_si) {
            out.append(' ');
         }
         scalar(out, array.get(i));
      }
      out.append(']');
      return;
   }
   out.append("[\n"_s);
   for (sint i = 0_si; i < array.size() && i < MAXIMUM_ENTRIES; ++i) {
      indentTo(out, indent + 2_si);
      write(out, array.get(i), indent + 2_si, depth + 1_si);
      out.append('\n');
   }
   if (array.size() > MAXIMUM_ENTRIES) {
      indentTo(out, indent + 2_si);
      out.append(String::format("... {} more elements\n"_s, array.size() - MAXIMUM_ENTRIES));
   }
   indentTo(out, indent);
   out.append(']');
}

/// Any object: containers through the writers above, a reference as `n g R`, a scalar as the file spells it.
void write(StringBuilder& out, const PdfObject& object, sint indent, sint depth) {
   if (object.is(PdfObjectType::DICTIONARY)) {
      writeDictionary(out, object.asDictionary(), indent, depth);
   } else if (object.is(PdfObjectType::STREAM)) {
      const PdfStream stream = object.asStream();

      writeDictionary(out, stream.dictionary(), indent, depth);
      out.append(String::format(" stream, {} encoded bytes"_s, stream.encodedLength()));
   } else if (object.is(PdfObjectType::ARRAY)) {
      writeArray(out, object.asArray(), indent, depth);
   } else {
      scalar(out, object);
   }
}

/// A report section that may be refused by a damaged file: the refusal is written in its place.
void section(StringBuilder& out, const String& heading, Function<void(StringBuilder&)> body) {
   out.append("% "_s).append(heading).append('\n');
   try {
      body.apply(out);
   } catch (const Throwable& refused) {
      out.append("(unavailable: "_s).append(refused.getMessage()).append(")\n"_s);
   }
   out.append('\n');
}

/// Whether @p symbol closes what an earlier operator opened.
sbool closes(const String& symbol) {
   return(symbol.equals("ET"_s) || symbol.equals("Q"_s) || symbol.equals("EMC"_s));
}

sbool opens(const String& symbol) {
   return(symbol.equals("BT"_s) || symbol.equals("q"_s) || symbol.equals("BMC"_s) || symbol.equals("BDC"_s));
}

PdfPage pageAt(const PdfDocument& document, sint index) {
   return(document.pages().get(index));
}
} // namespace

String DocumentReport::describe(const PdfRectangle& rectangle) {
   if (rectangle.isNull()) {
      return("null"_s);
   }
   return(String::format("[{} {} {} {}]  {} × {} pt"_s, number(rectangle.lowerLeftX()),
                         number(rectangle.lowerLeftY()), number(rectangle.upperRightX()),
                         number(rectangle.upperRightY()), number(rectangle.width()), number(rectangle.height())));
}

String DocumentReport::document(const PdfDocument& document, const String& origin, slong byteCount) {
   document.requireNonNull("document");
   StringBuilder out;

   section(out, "Document"_s, Function<void(StringBuilder&)>([&document, &origin, byteCount](StringBuilder& o) {
         fact(o, "Source"_s, origin);
         fact(o, "Size"_s, String::format("{:,d} bytes"_s, byteCount));
         fact(o, "Version"_s, document.versionText());
         fact(o, "Pages"_s, String::valueOf(document.pages().size()));
         fact(o, "Objects"_s, String::valueOf(document.objectCount()));
      }));
   section(out, "Information dictionary"_s, Function<void(StringBuilder&)>([&document](StringBuilder& o) {
         const Optional<PdfDocumentInfo> info = document.findInfo();

         if (!info.isPresent()) {
            o.append("none\n"_s);
            return;
         }
         fact(o, "Title"_s, orDash(info.get().title()));
         fact(o, "Author"_s, orDash(info.get().author()));
         fact(o, "Subject"_s, orDash(info.get().subject()));
         fact(o, "Keywords"_s, orDash(info.get().keywords()));
         fact(o, "Creator"_s, orDash(info.get().creator()));
         fact(o, "Producer"_s, orDash(info.get().producer()));
         fact(o, "Created"_s, dateText(info.get().creationDate()));
         fact(o, "Modified"_s, dateText(info.get().modificationDate()));
      }));
   section(out, "Metadata, bookmarks and form"_s, Function<void(StringBuilder&)>([&document](StringBuilder& o) {
         const PdfDocumentMetadata metadata = PdfDocumentMetadata::of(document);
         const Optional<PdfOutline> outline = PdfOutline::read(document);
         const Optional<PdfForm>    form    = document.findForm();

         fact(o, "XMP metadata"_s, metadata.hasXmp() ? "present"_s : "none"_s);
         fact(o, "Bookmarks"_s, String::valueOf(outline.isPresent() ? outline.get().size() : 0_si));
         fact(o, "Form fields"_s, String::valueOf(form.isPresent() ? form.get().allFields().length() : 0_si));
         if (form.isPresent() && form.get().hasXfa()) {
            fact(o, "XFA"_s, "present; the module reads the AcroForm fields beside it"_s);
         }
      }));
   section(out, "Catalog and trailer"_s, Function<void(StringBuilder&)>([&document](StringBuilder& o) {
         fact(o, "Catalog"_s, joined(document.catalog().keys()));
         fact(o, "Trailer"_s, joined(document.trailer().keys()));
      }));
   section(out, "Parser issues"_s, Function<void(StringBuilder&)>([&document](StringBuilder& o) {
         const Array<PdfParseIssue> issues = document.issues();

         if (issues.length() == 0_si) {
            o.append("none\n"_s);
            return;
         }
         for (sint i = 0_si; i < issues.length(); ++i) {
            const PdfParseIssue& issue = issues[i];

            o.append(String::format("{}  {}"_s, issue.severity().toString(), issue.message()));
            if (issue.offset().isPresent()) {
               o.append(String::format("  at byte {}"_s, issue.offset().get()));
            }
            if (issue.objectId().isPresent()) {
               o.append("  in "_s).append(idText(issue.objectId().get()));
            }
            o.append('\n');
         }
      }));
   return(out.toString());
}

String DocumentReport::page(const PdfDocument& document, sint index) {
   document.requireNonNull("document");
   StringBuilder out;

   section(out, String::format("Page {} of {}"_s, index + 1_si, document.pages().size()),
           Function<void(StringBuilder&)>([&document, index](StringBuilder& o) {
         const PdfPage page = pageAt(document, index);

         fact(o, "Object"_s, idText(page.id()));
         fact(o, "MediaBox"_s, describe(page.mediaBox()));
         fact(o, "CropBox"_s, describe(page.cropBox()));
         fact(o, "Rotation"_s, String::format("{}°"_s, page.rotation().degrees()));
         fact(o, "UserUnit"_s, number(page.userUnit()));
         fact(o, "Annotations"_s, String::valueOf(page.annotations().length()));
         fact(o, "Entries"_s, joined(page.dictionary().keys()));
      }));
   section(out, "Resources"_s, Function<void(StringBuilder&)>([&document, index](StringBuilder& o) {
         const PdfPage page                  = pageAt(document, index);
         const PdfDictionary resources       = PdfDocumentTextExtractor::resourcesOf(document, page);
         const Optional<PdfDictionary> fonts = resources.findDictionary(key("Font"_s));

         fact(o, "Kinds"_s, joined(resources.keys()));
         if (fonts.isPresent()) {
            const Array<PdfName> names = fonts.get().keys();

            for (sint i = 0_si; i < names.length(); ++i) {
               const PdfObject font = document.resolve(fonts.get().find(names[i]).get());
               String said          = font.toString();

               if (font.is(PdfObjectType::DICTIONARY)) {
                  const PdfDictionary dictionary   = font.asDictionary();
                  const Optional<PdfName> subtype  = dictionary.findName(key("Subtype"_s));
                  const Optional<PdfName> baseFont = dictionary.findName(key("BaseFont"_s));

                  said = String::format("{} {}"_s, subtype.isPresent() ? subtype.get().value() : "?"_s,
                                        baseFont.isPresent() ? baseFont.get().value() : "(no BaseFont)"_s);
               }
               fact(o, "Font /"_s + names[i].value(), said);
            }
         }
         const Optional<PdfDictionary> xobjects = resources.findDictionary(key("XObject"_s));

         if (xobjects.isPresent()) {
            fact(o, "XObjects"_s, joined(xobjects.get().keys()));
         }
      }));
   section(out, "Content"_s, Function<void(StringBuilder&)>([&document, index](StringBuilder& o) {
         const PdfPage page = pageAt(document, index);
         const PdfPageContentStream stream = PdfPageContentStream::of(document, page);

         fact(o, "Operations"_s, String::valueOf(operationsOf(stream).size()));
         fact(o, "Decoded"_s, String::format("{:,d} bytes"_s, stream.decodedBytes().length()));
      }));
   return(out.toString());
}

String DocumentReport::content(const PdfDocument& document, sint index) {
   document.requireNonNull("document");
   StringBuilder out;

   try {
      const PdfPageContentStream        stream     = PdfPageContentStream::of(document, pageAt(document, index));
      const PdfContentOperationSequence operations = operationsOf(stream);
      sint depth = 0_si;

      out.append(String::format("% {:,d} operations, {:,d} decoded bytes\n"_s, operations.size(),
                                stream.decodedBytes().length()));
      for (sint i = 0_si; i < operations.size() && i < MAXIMUM_OPERATIONS; ++i) {
         const PdfContentOperation operation = operations.get(i);
         const String symbol = operation.symbol();

         if (closes(symbol)) {
            depth = Math::max(0_si, depth - 1_si);
         }
         indentTo(out, depth * 2_si);
         for (sint k = 0_si; k < operation.operandCount(); ++k) {
            inlineWrite(out, operation.operand(k), 0_si);
            out.append(' ');
         }
         out.append(symbol).append('\n');
         if (opens(symbol)) {
            ++depth;
         }
      }
      if (operations.size() > MAXIMUM_OPERATIONS) {
         out.append(String::format("% ... {:,d} more operations\n"_s, operations.size() - MAXIMUM_OPERATIONS));
      }
   } catch (const Throwable& refused) {
      out.append("% The content stream could not be read: "_s).append(refused.getMessage()).append('\n');
   }
   return(out.toString());
}

String DocumentReport::objects(const PdfDocument& document, sint index) {
   document.requireNonNull("document");
   StringBuilder out;

   section(out, "Trailer"_s, Function<void(StringBuilder&)>([&document](StringBuilder& o) {
         write(o, document.trailer(), 0_si, 0_si);
         o.append('\n');
      }));
   section(out, "Catalog"_s, Function<void(StringBuilder&)>([&document](StringBuilder& o) {
         write(o, document.catalog(), 0_si, 0_si);
         o.append('\n');
      }));
   const PdfPage page = pageAt(document, index);

   section(out, String::format("Page {}: {}"_s, index + 1_si, idText(page.id())),
           Function<void(StringBuilder&)>([&page](StringBuilder& o) {
         write(o, page.dictionary(), 0_si, 0_si);
         o.append('\n');
      }));
   section(out, "Contents"_s, Function<void(StringBuilder&)>([&document, &page](StringBuilder& o) {
         const Optional<PdfObject> contents = page.dictionary().find(key("Contents"_s));

         if (!contents.isPresent()) {
            o.append("none: the page draws nothing\n"_s);
            return;
         }
         const PdfObject resolved = document.resolve(contents.get());

         // One stream, or an array of streams read as one: each one's dictionary says how it is encoded.
         if (resolved.is(PdfObjectType::ARRAY)) {
            const PdfArray parts = resolved.asArray();

            for (sint i = 0_si; i < parts.size(); ++i) {
               o.append(String::format("part {}: "_s, i + 1_si));
               write(o, document.resolve(parts.get(i)), 0_si, 0_si);
               o.append('\n');
            }
            return;
         }
         write(o, resolved, 0_si, 0_si);
         o.append('\n');
      }));
   section(out, "Resources"_s, Function<void(StringBuilder&)>([&document, &page](StringBuilder& o) {
         write(o, PdfDocumentTextExtractor::resourcesOf(document, page), 0_si, 0_si);
         o.append('\n');
      }));
   return(out.toString());
}

String DocumentReport::annotations(const PdfDocument& document, sint index) {
   document.requireNonNull("document");
   StringBuilder out;

   section(out, String::format("Annotations on page {}"_s, index + 1_si),
           Function<void(StringBuilder&)>([&document, index](StringBuilder& o) {
         const Array<PdfAnnotation> list = pageAt(document, index).annotations();

         if (list.length() == 0_si) {
            o.append("none\n"_s);
            return;
         }
         for (sint i = 0_si; i < list.length(); ++i) {
            const PdfAnnotation&    annotation = list[i];
            const PdfAnnotationType type       = annotation.type();

            o.append(String::format("{}. {}  {}  {}\n"_s, i + 1_si, type.subtype(), describe(annotation.rectangle()),
                                    idText(annotation.id())));
            if (!annotation.contents().isEmpty()) {
               fact(o, "   Contents"_s, annotation.contents());
            }
            if (type.isMarkup()) {
               const PdfMarkupAnnotation markup = PdfMarkupAnnotation::of(annotation);

               if (!markup.title().isEmpty()) {
                  fact(o, "   Author"_s, markup.title());
               }
            }
            if (!annotation.name().isEmpty()) {
               fact(o, "   Name"_s, annotation.name());
            }
            fact(o, "   Flags"_s, annotation.flags().toString());
            fact(o, "   Appearance"_s, annotation.hasAppearance() ? "stream present"_s : "none; a viewer draws it"_s);
            if (annotation.color().length() > 0_si) {
               fact(o, "   Colour"_s, joined(annotation.color()));
            }
            if (annotation.modified().isPresent()) {
               fact(o, "   Modified"_s, annotation.modified().get().toString());
            }
            const Optional<PdfObject> destination = annotation.find("Dest"_s);
            const Optional<PdfObject> action      = annotation.find("A"_s);

            if (destination.isPresent()) {
               StringBuilder dest;

               inlineWrite(dest, document.resolve(destination.get()), 0_si);
               fact(o, "   Dest"_s, dest.toString());
            }
            if (action.isPresent()) {
               const PdfObject resolved = document.resolve(action.get());

               if (resolved.is(PdfObjectType::DICTIONARY)) {
                  const Optional<PdfName> kind = resolved.asDictionary().findName(key("S"_s));

                  StringBuilder said;

                  inlineWrite(said, resolved, 0_si);
                  fact(o, "   Action"_s, kind.isPresent()
                       ? String::format("/{}  {}"_s, kind.get().value(), said.toString()) : said.toString());
               }
            }
         }
      }));
   section(out, "Form fields"_s, Function<void(StringBuilder&)>([&document](StringBuilder& o) {
         const Optional<PdfForm> form = document.findForm();

         if (!form.isPresent()) {
            o.append("none: the document has no AcroForm\n"_s);
            return;
         }
         const Array<PdfFormField> fields = form.get().allFields();

         if (form.get().isNeedAppearances()) {
            o.append("NeedAppearances is set: a viewer draws the fields' values itself\n"_s);
         }
         for (sint i = 0_si; i < fields.length(); ++i) {
            const PdfFormField& field = fields[i];
            const String value        = field.valueAsText();

            o.append(String::format("{}. {}  {}  {}\n"_s, i + 1_si, field.fullyQualifiedName(),
                                    field.type().toString(), value.isEmpty() ? "-"_s : value));
         }
         if (fields.length() == 0_si) {
            o.append("none\n"_s);
         }
      }));
   return(out.toString());
}
} // namespace com::example::pdfplayground
