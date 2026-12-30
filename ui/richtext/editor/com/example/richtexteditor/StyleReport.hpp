/*
 * What the status line and Markdown pane say: where the caret is, what is mixed, what Markdown loses.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_STYLEREPORT_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_STYLEREPORT_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/richtext/CharacterProperty.hpp"
#include "com/srishticpp/ui/richtext/format/FormatLoss.hpp"
#include "com/srishticpp/ui/richtext/RichTextCursor.hpp"
#include "com/srishticpp/ui/richtext/RichTextDocument.hpp"
#include "com/srishticpp/ui/richtext/RichTextRange.hpp"
#include "com/srishticpp/ui/richtext/SelectionStyle.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::richtext;
using namespace com::srishticpp::ui::richtext::format;
/// @endcond

/**
 * @brief What the editor says about its document in words: where the caret
 *        is, which properties a selection holds mixed, and what saving as
 *        Markdown would leave out.
 *
 * @details A static-only utility; every answer is plain text for a label.
 *
 * @par Usage
 * @code
 *   StyleReport::losses(MarkdownFormat().losses(document));   // "Markdown leaves out font sizes and highlights: ..."
 *   StyleReport::mixed(editor->selectionStyle());     // "Mixed: size and bold"
 * @endcode
 *
 * @since SCPP1.0
 */
class StyleReport final {
public:

   /**
    * @brief Names a kind of formatting Markdown cannot hold.
    * @param loss The kind.
    * @return Its name, plural and in lower case, such as `"highlights"`.
    * @par Usage
    * @code
    *   StyleReport::lossName(FormatLoss::FONT_SIZE);   // "font sizes"
    * @endcode
    */
   static String lossName(FormatLoss loss);

   /**
    * @brief Says what Markdown would leave out of a document.
    * @param losses What `MarkdownFormat::losses()` answered.
    * @return One sentence naming each; empty when nothing is lost.
    * @par Usage
    * @code
    *   StyleReport::losses(Array<FormatLoss>());   // ""
    * @endcode
    */
   static String losses(const Array<FormatLoss>& losses);

   /**
    * @brief Names a character property as the status line does.
    * @param property The property.
    * @return Its name in lower case, such as `"size"`.
    * @par Usage
    * @code
    *   StyleReport::propertyName(CharacterProperty::FONT_FAMILY);   // "font"
    * @endcode
    */
   static String propertyName(CharacterProperty property);

   /**
    * @brief Says which properties a selection holds mixed.
    * @param style The selection's style.
    * @return `"Mixed: "` and the properties; empty when nothing is mixed.
    * @par Usage
    * @code
    *   StyleReport::mixed(SelectionStyle(CharacterStyle()));   // ""
    * @endcode
    */
   static String mixed(const SelectionStyle& style);

   /**
    * @brief Says where the caret is and how much is selected.
    * @param document The document.
    * @param range The caret and selection in it, in full.
    * @return Such as `"Paragraph 2 of 7, character 5"`, `"12 characters selected"`,
    *         `"Table row 2, column 1, character 3"` or `"4 cells selected"`.
    * @par Usage
    * @code
    *   StyleReport::position(editor->document(), editor->selectionRange());
    * @endcode
    */
   static String position(const RichTextDocument& document, const RichTextRange& range);

   /**
    * @brief Counts the words of a document's text.
    * @param document The document.
    * @return Such as `"84 words"`.
    * @par Usage
    * @code
    *   StyleReport::words(RichTextDocument::fromPlainText("two words"_s));   // "2 words"
    * @endcode
    */
   static String words(const RichTextDocument& document);

   /**
    * @brief Counts a document's paragraphs and characters, after its words as words() counted them.
    * @param document The document.
    * @param words What words() answered for @p document: counting a long document's words is not free, and
    *        the caller has them already.
    * @return Such as `"11 paragraphs, 612 characters, 109 words"`.
    * @par Usage
    * @code
    *   const RichTextDocument hi = RichTextDocument::fromPlainText("hi"_s);
    *
    *   StyleReport::statistics(hi, StyleReport::words(hi));   // "1 paragraph, 2 characters, 1 word"
    * @endcode
    */
   static String statistics(const RichTextDocument& document, const String& words);

private:
   StyleReport() = delete;
};
} // namespace com::example::richtexteditor

#endif
