// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/SampleDocument.hpp"

#include "com/srishticpp/image/AlphaType.hpp"
#include "com/srishticpp/image/ColorSpace.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageFormat.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/PixelFormat.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/graphics/Color.hpp"
#include "com/srishticpp/ui/graphics/FontManager.hpp"
#include "com/srishticpp/ui/richtext/RichTextBlock.hpp"
#include "com/srishticpp/ui/richtext/RichTextCaption.hpp"
#include "com/srishticpp/ui/richtext/RichTextRun.hpp"
#include "com/srishticpp/ui/richtext/RichTextTable.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::lang;
namespace image = com::srishticpp::image;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::richtext;

const String SampleDocument::MISSING_FAMILY("Srishti Imaginary Script");

namespace {
/// A run of @p text in @p style.
RichTextRun run(const String& text, const CharacterStyle& style = CharacterStyle()) {
   return(RichTextRun(text, style));
}

/// A paragraph of @p kind holding @p runs.
RichTextBlock paragraph(ParagraphStyle::Kind kind, const Array<RichTextRun>& runs) {
   return(RichTextBlock(ParagraphStyle(kind), runs));
}

/// A paragraph of @p kind holding plain @p text.
RichTextBlock paragraph(ParagraphStyle::Kind kind, const String& text) {
   return(paragraph(kind, Array<RichTextRun>::of(run(text))));
}

/// A cell of plain @p text, or of @p text in @p style.
RichTextDocument cell(const String& text, const CharacterStyle& style = CharacterStyle()) {
   return(RichTextDocument().insert(0_si, 0_si, text, style));
}

/**
 * A small picture made here rather than read from a file, so the sample has
 * one wherever it runs: a blue-to-green band, as a PNG the document embeds.
 */
RichTextImage samplePicture() {
   const sint           wide = 96_si;
   const sint           tall = 48_si;
   DynamicArray<subyte> pixels(wide * tall * 3_si);

   for (sint y = 0_si; y < tall; ++y) {
      for (sint x = 0_si; x < wide; ++x) {
         pixels.add(static_cast<subyte>(30_si + x));            // red rises across
         pixels.add(static_cast<subyte>(90_si + 2_si * y));     // green rises down
         pixels.add(static_cast<subyte>(220_si - x));           // blue falls across
      }
   }
   const image::Image picture = image::Image::of(wide, tall, image::PixelFormat::RGB8, image::ColorSpace::sRGB(),
                                                 image::AlphaType::Opaque, pixels.releaseAsArray());

   return(RichTextImage::embedded(image::ImageIO::encode(picture, image::ImageFormat::Png))
          .withAlt("A blue-to-green band"_s).withSize(96.0_sd, 48.0_sd)
          .withCaption(RichTextCaption(Array<RichTextRun>::of(RichTextRun("Figure 1. "_s,
                                                                          CharacterStyle().withBold(true)),
                                                              RichTextRun("A band"_s, CharacterStyle())),
                                       ParagraphStyle::Alignment::CENTER)));
}

/// What the editor does with a table: a header row, then a row for each thing.
RichTextTable features() {
   const CharacterStyle strong = CharacterStyle().withBold(true);

   return(RichTextTable(Array<Array<RichTextDocument> >::of(
                           Array<RichTextDocument>::of(cell("What"_s), cell("How"_s)),
                           Array<RichTextDocument>::of(cell("Cells"_s, strong),
                                                       cell("Arrows, Tab and Shift+Tab walk them in reading order."_s)),
                           Array<RichTextDocument>::of(cell("Selection"_s, strong),
                                                       cell("Drag from one cell into another to select the cells "
                                                            "between."_s)),
                           Array<RichTextDocument>::of(cell("Structure"_s, strong),
                                                       cell("The table button, or the context menu, adds and "
                                                            "removes rows and columns."_s)),
                           Array<RichTextDocument>::of(cell("Select cells, then Merge Cells in the table menu; "
                                                            "Split Cells takes a merged cell apart again."_s),
                                                       cell(""_s))), 1_si)
          .mergeCells(4_si, 0_si, 4_si, 1_si)   // a merged cell across both columns
          // A caption is edited where it is drawn, formatted as any words are; Add Caption gives a table or a
          // picture one.
          .withCaption(RichTextCaption(Array<RichTextRun>::of(RichTextRun("Table 1. "_s, strong),
                                                              RichTextRun("What a table does -- click here to edit "
                                                                          "this caption"_s,
                                                                          CharacterStyle().withItalic(true))),
                                       ParagraphStyle::Alignment::CENTER))
          .withCaptionSide(RichTextTable::CaptionSide::BELOW));
}
} // namespace

RichTextDocument SampleDocument::create() {
   const Color          yellow = Color::fromArgb(0xfffff59d_sui);
   const Color          red    = Color::fromArgb(0xffc62828_sui);
   const Color          blue   = Color::fromArgb(0xff1565c0_sui);
   const CharacterStyle plain;

   return(RichTextDocument(Array<RichTextBlock>::of(
                              RichTextBlock(ParagraphStyle(ParagraphStyle::Kind::HEADING_1)
                                            .withAlignment(ParagraphStyle::Alignment::CENTER),
                                            Array<RichTextRun>::of(run("Release notes"_s))),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("This build brings "_s), run("shared undo"_s, plain.withBold(true)),
                                           run(", "_s), run("static SVG"_s, plain.withItalic(true)),
                                           run(" and rich text that keeps its typography."_s))),
                              paragraph(ParagraphStyle::Kind::HEADING_2, "Typography"_s),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("Set text in "_s),
                                           run("a serif face"_s, plain.withFontFamily(FontManager::SERIF)),
                                           run(", in "_s),
                                           run("a monospaced one"_s, plain.withFontFamily(FontManager::MONOSPACE)),
                                           run(", at "_s), run("twenty points"_s, plain.withFontSize(20.0_sd)),
                                           run(" or at "_s), run("nine"_s, plain.withFontSize(9.0_sd)), run("."_s))),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("Highlight "_s), run("what matters"_s, plain.withHighlight(yellow)),
                                           run(", colour "_s), run("a warning"_s, plain.withColor(red).withBold(true)),
                                           run(" or "_s), run("a note"_s, plain.withColor(blue)),
                                           run(", and write H"_s),
                                           run("2"_s, plain.withBaseline(TextBaseline::SUBSCRIPT)),
                                           run("O or E = mc"_s),
                                           run("2"_s, plain.withBaseline(TextBaseline::SUPERSCRIPT)), run("."_s))),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("A document from another machine may ask for "_s),
                                           run("a font this one lacks"_s,
                                               plain.withFontFamily(SampleDocument::MISSING_FAMILY)),
                                           run(": it is drawn in a fallback face, and the font list says so."_s))),
                              paragraph(ParagraphStyle::Kind::HEADING_2, "Formulas"_s),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("A formula is LaTeX typeset in the line: the roots "_s),
                                           RichTextRun(RichTextFormula::of(
                                                          "x = \\frac{-b \\pm \\sqrt{b^2 - 4ac}}{2a}"_s), plain),
                                           run(", the reaction "_s),
                                           RichTextRun(RichTextFormula::of("\\ce{2H2 + O2 -> 2H2O}"_s), plain),
                                           run(" and the constant "_s),
                                           RichTextRun(RichTextFormula::of("\\pu{6.022e23 mol-1}"_s), plain),
                                           run(". Double-click one to edit it; Insert > Symbol types "_s),
                                           run(u8"\u03C0"_s), run(" or "_s), run(u8"\u2264"_s),
                                           run(" as ordinary text."_s))),
                              RichTextBlock(ParagraphStyle(ParagraphStyle::Kind::BODY)
                                            .withAlignment(ParagraphStyle::Alignment::CENTER),
                                            Array<RichTextRun>::of(
                                               RichTextRun(RichTextFormula::display(
                                                              "\\int_0^\\infty e^{-x^2}\\,dx = "
                                                              "\\frac{\\sqrt{\\pi}}{2}"_s),
                                                           plain))),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("A formula takes the style of its text: "_s),
                                           RichTextRun(RichTextFormula::of("\\frac{1}{x}"_s), plain.withColor(red)),
                                           run(" in red, "_s), run("underlined "_s, plain.withUnderline(true)),
                                           RichTextRun(RichTextFormula::of("x^2 + y^2"_s),
                                                       plain.withUnderline(true)),
                                           run(" with its words"_s, plain.withUnderline(true)), run(", "_s),
                                           run("struck through "_s, plain.withStrike(true)),
                                           RichTextRun(RichTextFormula::of("\\sqrt{2}"_s), plain.withStrike(true)),
                                           run(", raised in e"_s),
                                           RichTextRun(RichTextFormula::of("i\\pi"_s),
                                                       plain.withBaseline(TextBaseline::SUPERSCRIPT)),
                                           run(" and lowered in a"_s),
                                           RichTextRun(RichTextFormula::of("n+1"_s),
                                                       plain.withBaseline(TextBaseline::SUBSCRIPT)),
                                           run(". An underline reaches every letter of "_s),
                                           run(u8"\u00C9mile"_s, plain.withUnderline(true)), run(" and "_s),
                                           run(u8"caf\u00E9"_s, plain.withUnderline(true)), run("."_s))),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("Chemistry and units, from Insert > Equation: "_s),
                                           RichTextRun(RichTextFormula::of("\\ce{N2 + 3H2 <=> 2NH3}"_s), plain),
                                           run(", "_s),
                                           RichTextRun(RichTextFormula::of("\\ce{SO4^2-}"_s), plain),
                                           run(", "_s),
                                           RichTextRun(RichTextFormula::of("\\ce{CuSO4.5H2O}"_s), plain),
                                           run(", "_s),
                                           RichTextRun(RichTextFormula::of("\\ce{CaCO3 ->[\\Delta] CaO + CO2}"_s),
                                                       plain),
                                           run(", "_s),
                                           RichTextRun(RichTextFormula::of("\\pu{9.81 m/s^2}"_s), plain),
                                           run(", "_s),
                                           RichTextRun(RichTextFormula::of(u8"\\pu{25 \u00B0C}"_s), plain),
                                           run(" and "_s),
                                           RichTextRun(RichTextFormula::of("\\pu{-285.8 kJ//mol}"_s), plain),
                                           run("."_s))),
                              paragraph(ParagraphStyle::Kind::HEADING_2, "Images and links"_s),
                              paragraph(ParagraphStyle::Kind::BODY, Array<RichTextRun>::of(
                                           run("A picture the document carries itself "_s),
                                           RichTextRun(samplePicture(), plain),
                                           run(" and a link to "_s),
                                           run("the Srishti documentation"_s,
                                               plain.withLink("https://docs.srishticpp.com/"_s)),
                                           run(": Primary and a click follows it. Both are kept by a "
                                               ".sdoc file and by a copy into another program."_s))),
                              paragraph(ParagraphStyle::Kind::HEADING_2, "Tables"_s),
                              RichTextBlock::ofTable(features()),
                              paragraph(ParagraphStyle::Kind::HEADING_2, "Callouts"_s),
                              RichTextBlock::ofTable(RichTextTable::callout(
                                                        RichTextCalloutKind::TIP,
                                                        RichTextDocument::fromPlainText(
                                                           "A callout sets a note, tip, warning or important point "
                                                           "apart. Its words are its own: type, format and paste in "
                                                           "it as anywhere. The Insert menu puts one of each kind in; its "
                                                           "own menu changes its kind and its look."_s))),
                              paragraph(ParagraphStyle::Kind::HEADING_2, "Try it"_s),
                              paragraph(ParagraphStyle::Kind::BULLET,
                                        "Select across styles: the ribbon marks what the selection holds mixed."_s),
                              paragraph(ParagraphStyle::Kind::BULLET,
                                        "Grow and shrink step each run from its own size."_s),
                              paragraph(ParagraphStyle::Kind::BULLET,
                                        "In the table, Tab moves to the next cell; in the last one it adds a row."_s),
                              RichTextBlock(ParagraphStyle(ParagraphStyle::Kind::NUMBERED).withListLevel(1_si),
                                            Array<RichTextRun>::of(run(
                                                                      "In a list, Tab steps an item in a level and "
                                                                      "Shift+Tab out."_s))),
                              RichTextBlock(ParagraphStyle(ParagraphStyle::Kind::NUMBERED).withListLevel(1_si),
                                            Array<RichTextRun>::of(run(
                                                                      "Enter on an empty item steps it out, and at "
                                                                      "the outermost ends the list."_s))),
                              RichTextBlock(ParagraphStyle(ParagraphStyle::Kind::CHECKLIST).withChecked(true),
                                            Array<RichTextRun>::of(run("Click a box to check it off."_s))),
                              paragraph(ParagraphStyle::Kind::CHECKLIST,
                                        "Primary+Enter checks or unchecks the items selected."_s),
                              paragraph(ParagraphStyle::Kind::QUOTE,
                                        "The Markdown pane says what saving as Markdown would lose."_s),
                              paragraph(ParagraphStyle::Kind::CODE, "editor->setFontSize(18.0_sd);"_s))));
}
} // namespace com::example::richtexteditor
