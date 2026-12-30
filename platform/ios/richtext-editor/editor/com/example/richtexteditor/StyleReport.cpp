// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/StyleReport.hpp"

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/ui/richtext/RichTextTable.hpp"
#include "com/srishticpp/unicode/CodePoint.hpp"
#include "com/srishticpp/unicode/WordBreaker.hpp"
#include "com/srishticpp/unicode/boundary/grapheme/GraphemeText.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::richtext::format;
using namespace com::srishticpp::unicode;
using com::srishticpp::unicode::boundary::grapheme::GraphemeText;

namespace {
/// Every character property, in the order the status line names them.
Array<CharacterProperty> allProperties() {
   return(Array<CharacterProperty>::of(CharacterProperty::FONT_FAMILY, CharacterProperty::FONT_SIZE,
                                       CharacterProperty::BOLD, CharacterProperty::ITALIC,
                                       CharacterProperty::UNDERLINE, CharacterProperty::STRIKE,
                                       CharacterProperty::BASELINE, CharacterProperty::COLOR,
                                       CharacterProperty::HIGHLIGHT, CharacterProperty::CODE,
                                       CharacterProperty::LINK));
}

/// @p names joined as a reader lists them: "a, b and c".
String listed(const DynamicArray<String>& names) {
   StringBuilder text;

   for (sint i = 0_si; i < names.size(); ++i) {
      if (i > 0_si) {
         text.append(i + 1_si == names.size() ? " and "_s : ", "_s);
      }
      text.append(names[i]);
   }
   return(text.toString());
}

/// "1 word", "2 words": @p count with its noun, singular for one.
String counted(sint count, const String& one, const String& many) {
   return(String::format("{} {}"_s, count, count == 1_si ? one : many));
}
} // namespace

String StyleReport::lossName(FormatLoss loss) {
   switch (loss) {
   case FormatLoss::BOLD:
      return("bold"_s);

   case FormatLoss::ITALIC:
      return("italics"_s);

   case FormatLoss::UNDERLINE:
      return("underlines"_s);

   case FormatLoss::STRIKE:
      return("strikethrough"_s);

   case FormatLoss::CODE:
      return("inline code"_s);

   case FormatLoss::LINK:
      return("links"_s);

   case FormatLoss::TEXT_COLOR:
      return("text colours"_s);

   case FormatLoss::HIGHLIGHT:
      return("highlights"_s);

   case FormatLoss::FONT_FAMILY:
      return("fonts"_s);

   case FormatLoss::FONT_SIZE:
      return("font sizes"_s);

   case FormatLoss::SUPERSCRIPT:
      return("superscripts"_s);

   case FormatLoss::SUBSCRIPT:
      return("subscripts"_s);

   case FormatLoss::PARAGRAPH_KIND:
      return("headings, lists, quotes and code blocks"_s);

   case FormatLoss::ALIGNMENT:
      return("alignment"_s);

   case FormatLoss::FORMATTING_IN_CODE_BLOCK:
      return("formatting inside code blocks"_s);

   case FormatLoss::IMAGE:
      return("images"_s);

   case FormatLoss::IMAGE_SIZE:
      return("image sizes"_s);

   case FormatLoss::IMAGE_SOURCE:
      return("image addresses or bytes"_s);

   case FormatLoss::TABLE:
      return("tables"_s);

   case FormatLoss::TABLE_CONTENT:
      return("paragraphs and blocks inside table cells"_s);

   case FormatLoss::TABLE_HEADER:
      return("tables without a header row"_s);

   case FormatLoss::TABLE_CELL_COLOR:
      return("table cell colors"_s);

   case FormatLoss::IMAGE_PLACEMENT:
      return("text wrapped around images"_s);

   case FormatLoss::IMAGE_BORDER:
      return("image borders"_s);

   case FormatLoss::IMAGE_CROP:
      return("image crops"_s);

   case FormatLoss::IMAGE_CAPTION:
      return("image captions"_s);

   case FormatLoss::HORIZONTAL_RULE:
      return("horizontal rules"_s);

   case FormatLoss::PARAGRAPH_SPACING:
      return("paragraph spacing"_s);

   case FormatLoss::INDENT:
      return("indents"_s);

   case FormatLoss::LIST_LEVEL:
      return("list levels"_s);

   case FormatLoss::TABLE_SPAN:
      return("merged table cells"_s);

   case FormatLoss::FORMULA:
      return("formulas"_s);

   case FormatLoss::TABLE_CAPTION:
      return("table captions"_s);

   case FormatLoss::TABLE_BORDER:
      return("table borders"_s);

   case FormatLoss::TABLE_CELL_PADDING:
      return("cell padding"_s);

   case FormatLoss::TABLE_CELL_VERTICAL_ALIGNMENT:
      return("cell vertical alignment"_s);

   case FormatLoss::CALLOUT:
      return("callouts"_s);

   case FormatLoss::CALLOUT_STYLE:
      return("callout styles"_s);

   case FormatLoss::PAGE_SETUP:
      return("page setup"_s);

   case FormatLoss::PAGE_BREAK:
      return("page breaks"_s);

   case FormatLoss::TABLE_OF_CONTENTS:
      return("tables of contents"_s);

   case FormatLoss::CROSS_REFERENCE:
      return("cross-references"_s);

   case FormatLoss::EQUATION_NUMBER:
      return("equation numbers"_s);

   case FormatLoss::FOOTNOTE:
      return("footnotes and endnotes"_s);
   }
   return("formatting"_s);
}

String StyleReport::losses(const Array<FormatLoss>& losses) {
   if (losses.length() == 0_si) {
      return(String::EMPTY);
   }
   DynamicArray<String> names(losses.length());

   for (sint i = 0_si; i < losses.length(); ++i) {
      names.add(lossName(losses[i]));
   }
   return(String::format("Markdown leaves out {}: saved as Markdown, they are lost."_s, listed(names)));
}

String StyleReport::propertyName(CharacterProperty property) {
   switch (property) {
   case CharacterProperty::BOLD:
      return("bold"_s);

   case CharacterProperty::ITALIC:
      return("italic"_s);

   case CharacterProperty::UNDERLINE:
      return("underline"_s);

   case CharacterProperty::STRIKE:
      return("strikethrough"_s);

   case CharacterProperty::CODE:
      return("code"_s);

   case CharacterProperty::LINK:
      return("link"_s);

   case CharacterProperty::COLOR:
      return("colour"_s);

   case CharacterProperty::FONT_FAMILY:
      return("font"_s);

   case CharacterProperty::FONT_SIZE:
      return("size"_s);

   case CharacterProperty::HIGHLIGHT:
      return("highlight"_s);

   case CharacterProperty::BASELINE:
      return("baseline"_s);
   }
   return("style"_s);
}

String StyleReport::mixed(const SelectionStyle& style) {
   if (!style.isAnyMixed()) {
      return(String::EMPTY);
   }
   const Array<CharacterProperty> all = allProperties();
   DynamicArray<String>           names(all.length());

   for (sint i = 0_si; i < all.length(); ++i) {
      if (style.isMixed(all[i])) {
         names.add(propertyName(all[i]));
      }
   }
   return(String::format("Mixed: {}"_s, listed(names)));
}

String StyleReport::position(const RichTextDocument& document, const RichTextRange& range) {
   if (range.kind() == RichTextRange::Kind::CELLS) {
      const sint cells = (range.lastRow() - range.firstRow() + 1_si) *
                         (range.lastColumn() - range.firstColumn() + 1_si);

      return(String::format("{} selected"_s, counted(cells, "cell"_s, "cells"_s)));
   }
   if (range.caret().isInCaption() || (range.caret().isInCell() && range.caret().inner().isInCaption())) {
      // In a caption -- a picture's or a table's, a picture's in a cell among them: the place among its words.
      const RichTextPosition caret = range.caret().isInCaption() ? range.caret() : range.caret().inner();

      if (!range.hasSelection()) {
         return(String::format("Caption, character {}"_s, caret.inner().offset() + 1_si));
      }
      return(String::format("Caption, {} selected"_s,
                            counted(GraphemeText::count(document.textBetween(range)), "character"_s,
                                    "characters"_s)));
   }
   if (range.caret().isInCell()) {
      // In a table: its row and column, counted from one, and the place in the cell.
      const RichTextPosition caret = range.caret();
      const String           where = String::format("Table row {}, column {}"_s, caret.row() + 1_si,
                                                    caret.column() + 1_si);
      const RichTextDocument cell = document.table(caret.block()).cell(caret.row(), caret.column());

      if (!range.hasSelection()) {
         return(String::format("{}, character {}"_s, where, caret.inner().offset() + 1_si));
      }
      return(String::format("{}, {} selected"_s, where,
                            // In graphemes, as the editor counts its places, not the bytes of the text.
                            counted(GraphemeText::count(cell.textBetween(
                                                           RichTextRange::text(range.start().inner(),
                                                                               range.end().inner()))),
                                    "character"_s, "characters"_s)));
   }
   const RichTextCursor cursor = range.toCursor();

   if (!cursor.hasSelection()) {
      return(String::format("Paragraph {} of {}, character {}"_s, cursor.caretBlock() + 1_si, document.blockCount(),
                            cursor.caretOffset() + 1_si));
   }
   // Counted in graphemes, as the editor moves; a paragraph break counts as one.
   sint selected = 0_si;

   for (sint b = cursor.startBlock(); b <= cursor.endBlock(); ++b) {
      const sint from = b == cursor.startBlock() ? cursor.startOffset() : 0_si;
      const sint to   = b == cursor.endBlock() ? cursor.endOffset() : document.block(b).length() + 1_si;

      selected += to - from;
   }
   const sint paragraphs = cursor.endBlock() - cursor.startBlock() + 1_si;

   if (paragraphs == 1_si) {
      return(String::format("{} selected"_s, counted(selected, "character"_s, "characters"_s)));
   }
   return(String::format("{} selected, in {} paragraphs"_s, counted(selected, "character"_s, "characters"_s),
                         paragraphs));
}

String StyleReport::words(const RichTextDocument& document) {
   // Unicode word segmentation, not runs between spaces: an ideographic space
   // separates, a dash or an ellipsis standing alone is not a word, and a
   // script written without spaces is counted by its own boundaries.
   const Array<String> segments = WordBreaker::split(document.toPlainText());
   sint count = 0_si;

   for (sint i = 0_si; i < segments.length(); ++i) {
      if (!segments[i].isEmpty() && CodePoint::isLetterOrDigit(segments[i].codePointAt(0_si))) {
         ++count;
      }
   }
   return(counted(count, "word"_s, "words"_s));
}

namespace {
/**
 * Adds @p document's paragraphs and characters to the counts: a table's, its
 * cells' own, not its one place; a rule, which is neither, none.
 */
void countIn(const RichTextDocument& document, sint& paragraphs, sint& characters) {
   for (sint b = 0_si; b < document.blockCount(); ++b) {
      const RichTextBlock block = document.block(b);

      if (block.isHorizontalRule()) {
         continue;
      }
      if (!block.isTable()) {
         ++paragraphs;
         characters += block.length();
         continue;
      }
      const RichTextTable table = block.table();

      for (sint r = 0_si; r < table.rowCount(); ++r) {
         for (sint c = 0_si; c < table.columnCount(); ++c) {
            countIn(table.cell(r, c), paragraphs, characters);
         }
      }
   }
}
} // namespace

String StyleReport::statistics(const RichTextDocument& document, const String& words) {
   sint paragraphs = 0_si;
   sint characters = 0_si;

   countIn(document, paragraphs, characters);
   return(String::format("{}, {}, {}"_s, counted(paragraphs, "paragraph"_s, "paragraphs"_s),
                         counted(characters, "character"_s, "characters"_s), words));
}
} // namespace com::example::richtexteditor
