// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a tab is drawn as the blank it is.
//
// No font's character map holds a tab. Shaped like any other character it came
// back as glyph zero -- the empty box a reader sees as a fault -- so a file that
// merely indented with tabs was read through a column of small squares. The
// shaper draws it as this font's own space, four of them wide, which is what an
// editor gives it.
//
// Three panels, each the same claim seen from a different side: that a tab is
// four blanks, that it is four blanks rather than a stop the next one aligns to,
// and that the blanks are the text's own however the text is written. The window
// measures the first claim as it opens and reports the numbers in its status
// bar, so the demo says whether it holds rather than leaving it to the eye.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;

namespace com::example::ui::text {

/** @brief Three panels showing that a tab is shaped as four of the font's own spaces. */
class TabsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Tabs"_s);

      shell->setSubtitle("A tab is drawn as the blank it is, not as the missing-glyph box"_s);

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(14.0_sd))
                                .withGrow(1.0_sd));
      body->addChild(note("Four blanks wide -- the tabbed line and the spaced line "
                          "below it start their second word in the same place"_s));
      body->addChild(grown(width()));
      body->addChild(note("A width, not a stop -- the tab after a longer word does "
                          "not carry the text to a column, by design"_s));
      body->addChild(grown(notAStop()));
      body->addChild(note("The blanks are the text's own -- every line is indented "
                          "by one tab, whatever script follows it"_s));
      body->addChild(grown(scripts()));
      shell->setContent(body);
      shell->setStatusText(measured());
      shell->setCentredBounds(880.0_sd, 700.0_sd);
      shell->open();
   }

private:

   /**
    * @brief A tab above four spaces, so the two indents can be compared.
    *
    * @details The claim is a width, and a width is read off against another
    * width: the line under each tabbed line is the same words with four spaces
    * where the tab was. They start their second word at the same x, or the tab
    * is not what it says it is.
    */
   static SafePointer<Component> width() {
      return(reading("alpha\tbeta          <- one tab\n"
                     "alpha    beta          <- four spaces\n"
                     "\n"
                     "\tindented once\n"
                     "    indented once\n"
                     "\n"
                     "\t\tindented twice\n"
                     "        indented twice\n"_s));
   }

   /**
    * @brief The nuance a reader would otherwise discover as a bug.
    *
    * @details A tab is a fixed four blanks, not a stop the text after it aligns
    * to. A run is shaped without knowing where in its line it begins, so a stop
    * measured from the wrong origin would put the text after it in the wrong
    * column -- worse than not aligning at all. These lines are here so the
    * demo shows that decision rather than letting it look like a defect.
    */
   static SafePointer<Component> notAStop() {
      return(reading("id\tname\n"
                     "licence\tname\n"
                     "entitlement\tname\n"
                     "\n"
                     "Each line is one tab, so each name sits four blanks\n"
                     "past a word of its own length -- not in a column.\n"_s));
   }

   /**
    * @brief The tab keeps the font of the text it indents.
    *
    * @details A character no cmap holds would otherwise be handed to whichever
    * face the platform reached for, and the blank drawn in its place would be
    * that stranger's rather than this text's. Every line here is indented by a
    * single tab: the indents match down the whole panel, however the line
    * that follows is written.
    */
   static SafePointer<Component> scripts() {
      return(reading(String(u8"\tLatin, and the blank before it\n"
                            u8"\tతెలుగు -- Telugu\n"
                            u8"\tहिन्दी -- Devanagari\n"
                            u8"\tالعربية -- Arabic\n"
                            u8"\t中文 -- Han\n"
                            u8"\tHello \U0001F30D -- and an emoji\n"_s)));
   }

   /**
    * @brief What the first panel claims, measured rather than looked at.
    *
    * @details The same question the eye is being asked to answer, put to the
    * shaper: how wide is a tab, and how wide are four of this font's blanks.
    */
   static String measured() {
      const Font    face  = ThemeManager::theme().font();
      const sdouble tab   = advanceOf("\t"_s, face);
      const sdouble blank = advanceOf(" "_s, face);
      const sdouble four  = blank * 4.0_sd;
      // A tenth of a point is finer than any face's blank is defined to, so
      // two widths agreeing to within it are the same width.
      const sdouble gap = tab > four ? tab - four : four - tab;

      return(String::format(
                "A tab measures {}, four blanks measure {} -- {}"_s,
                points(tab), points(four), String(gap < 0.1_sd ? "the same width" : "NOT the same width")));
   }

   static sdouble advanceOf(const String& text, const Font& face) {
      return(TextLayout::shape(text, face).metrics().advance());
   }

   /** @brief A width in points, to a tenth, which is as fine as this needs. */
   static String points(sdouble value) {
      const sdouble tenths = Math::round(value * 10.0_sd) / 10.0_sd;

      return(String::valueOf(tenths) + "pt"_s);
   }

   /**
    * @brief A panel of text to be read rather than typed in.
    *
    * @details A CodeView, because it numbers its lines: the indent of line 4 is
    * being compared with the indent of line 5, and a reader should not have to
    * count. Plain text, since nothing here is a language and colouring it would
    * only distract from the blanks.
    */
   static SafePointer<Component> reading(const String& text) {
      SafePointer<CodeView> view = SafePointer<CodeView>::create();

      view->setLanguage(CodeLanguage::PLAIN_TEXT);
      view->setLineNumbered(true);
      view->setText(text);
      return(view);
   }

   static SafePointer<Component> grown(SafePointer<Component> value) {
      value->setLayoutParameters(value->layoutParameters().withGrow(1.0_sd));
      return(value);
   }

   static SafePointer<Component> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }
};
} // namespace com::example::ui::text

SRISHTI_UI_MAIN(com::example::ui::text::TabsDemo)
