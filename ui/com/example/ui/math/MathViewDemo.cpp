// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: LaTeX math typeset natively -- no browser, no web view.
//
// A gallery of formulas rendered by MathView through the framework's own
// shaper and the OpenType MATH font that ships inside the library: rows of
// symbols with TeX's spacing, scripts at the font's own sizes, the three
// fractions, radicals with degrees, and one deliberately broken formula
// shown in every error mode -- because exam content authored elsewhere
// must degrade readably, never to a blank. Each family stands in a card
// of its own, the page keeping a margin around them.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::math;

namespace com::example::ui::math {

/** @brief A gallery of formulas typeset by MathView, with one broken formula shown in every error mode. */
class MathViewDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("LaTeX Math"_s);

      shell->setSubtitle("Typeset by the framework, identically everywhere"_s);

      SafePointer<Column> body = SafePointer<Column>::create(14.0_sd);
      // The CANONICAL COMPARISON CORPUS of the Srishti Math Reference
      // Profile: render this same list through LuaLaTeX + unicode-math
      // over the bundled STIX Two Math and compare geometry by eye -
      // that pairing, not any web renderer, is the norm.
      body->addChild(pane("1. Atom spacing"_s,
                          Array<String>::of("a+b=c-d"_s,
                                            "a=b<c"_s,
                                            "a,b;c"_s),
                          false));
      body->addChild(pane("2. Scripts"_s,
                          Array<String>::of("x_i^2"_s,
                                            "x^{n+1}"_s,
                                            "x_{i+j}^{n+1}"_s),
                          false));
      body->addChild(pane("3. Fractions"_s,
                          Array<String>::of("\\frac{a}{b}"_s,
                                            "\\dfrac{x+1}{y^2+3}"_s,
                                            "\\frac{1}{1+\\frac{x}{y}}"_s),
                          true));
      body->addChild(pane("4. Radicals"_s,
                          Array<String>::of("\\sqrt{x}"_s,
                                            "\\sqrt{x^2+y^2}"_s,
                                            "\\sqrt[3]{x}"_s),
                          false));
      body->addChild(pane("5. Operators"_s,
                          Array<String>::of("\\sum_{i=1}^n"_s,
                                            "\\prod_{k=1}^n"_s,
                                            "\\int_0^\\infty"_s),
                          true));
      body->addChild(pane("6. Limits"_s,
                          Array<String>::of(
                             "\\lim_{x\\to 0}\\frac{\\sin x}{x}"_s),
                          true));
      body->addChild(pane("7. Delimiters"_s,
                          Array<String>::of(
                             "\\left(\\frac{x}{y}\\right)"_s),
                          true));
      body->addChild(pane("8. Accents"_s,
                          Array<String>::of("\\hat{x}"_s,
                                            "\\vec{x}"_s,
                                            "\\overline{AB}"_s),
                          false));
      body->addChild(pane("9. Binomial"_s,
                          Array<String>::of("\\binom{n}{r}"_s),
                          false));
      body->addChild(pane("10. Matrices"_s,
                          Array<String>::of(
                             "\\begin{bmatrix}a&b\\\\c&d\\end{bmatrix}"_s),
                          true));
      body->addChild(pane("11. Cases"_s,
                          Array<String>::of(
                             "\\begin{cases}x^2 & x\\ge 0 \\\\ -x & x<0\\end{cases}"_s),
                          true));
      body->addChild(pane("Beyond the corpus"_s,
                          Array<String>::of(
                             "x = \\frac{-b \\pm \\sqrt{b^2-4ac}}{2a}"_s,
                             "\\alpha, \\beta \\in \\mathbb{R}"_s,
                             "\\textcolor{red}{x^2} = \\boxed{r^2}"_s),
                          true));
      body->addChild(errorPane());
      // The page's own margin, so no card touches the window edge.
      body->setLayoutParameters(body->layoutParameters()
                                .withMargin(Insets(16.0_sd)));

      SafePointer<ScrollView> scroll =
         SafePointer<ScrollView>::create(SafePointer<Component>(body));
      scroll->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      shell->setContent(SafePointer<Component>(scroll));
      shell->setCentredBounds(760.0_sd, 1000.0_sd);
      shell->open();
   }

private:
   /** @brief One family of formulas in a bordered card of its own. */
   static SafePointer<Component> pane(const String& title,
                                      const Array<String>& formulas, sbool display) {
      SafePointer<Card> card = SafePointer<Card>::create();

      card->setTitle(title);
      SafePointer<Row> row = SafePointer<Row>::create(28.0_sd);
      for (sint i = 0_si; i < formulas.length(); ++i) {
         SafePointer<MathView> view = SafePointer<MathView>::create(formulas[i]);
         view->setDisplayMode(display);
         view->setFontSize(18.0_sd);
         row->addChild(SafePointer<Component>(view));
      }
      card->body()->addChild(SafePointer<Component>(row));
      return(SafePointer<Component>(card));
   }

   static SafePointer<Component> errorPane() {
      const String      broken = "a + \\frac{x+1 \\foo"_s;
      SafePointer<Card> card   = SafePointer<Card>::create();

      card->setTitle("Error modes"_s);
      SafePointer<Column> column = SafePointer<Column>::create(10.0_sd);

      // What an authoring pipeline would see before storing this question.
      const LatexValidationResult verdict = LatexSupport::validate(broken);
      SafePointer<Label>          report  = SafePointer<Label>::create(
         String::format(
            "LatexSupport::validate: {} error(s), {} unsupported command(s)"_s,
            verdict.errors().length(), verdict.unsupportedCommands().length()));
      report->setSecondary(true);
      column->addChild(SafePointer<Component>(report));

      const MathErrorMode modes[3] = { MathErrorMode::DISPLAY_ERROR,
                                       MathErrorMode::DISPLAY_SOURCE,
                                       MathErrorMode::IGNORE };
      const Array<String> names = Array<String>::of("DISPLAY_ERROR"_s, "DISPLAY_SOURCE"_s, "IGNORE"_s);
      for (sint i = 0_si; i < 3_si; ++i) {
         SafePointer<Row>   row   = SafePointer<Row>::create(16.0_sd);
         SafePointer<Label> label = SafePointer<Label>::create(names[i]);
         label->setSecondary(true);
         SafePointer<MathView> view = SafePointer<MathView>::create(broken);
         view->setErrorMode(modes[i]);
         view->setFontSize(16.0_sd);
         row->addChild(SafePointer<Component>(label));
         row->addChild(SafePointer<Component>(view));
         column->addChild(SafePointer<Component>(row));
      }
      card->body()->addChild(SafePointer<Component>(column));
      return(SafePointer<Component>(card));
   }
};
} // namespace com::example::ui::math

SRISHTI_UI_MAIN(com::example::ui::math::MathViewDemo)
