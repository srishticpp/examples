// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: exam questions as they are stored -- prose with LaTeX inside.
//
// MathTextView takes the mixed source a question database keeps: sentences
// with \( .. \) math flowing mid-line and \[ .. \] equations on lines of
// their own. Words wrap like any paragraph, every piece of a line stands on
// one shared baseline, a formula moves whole, selection copies the SOURCE,
// and a bad run degrades without taking the question with it.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::math;

namespace com::example::ui::math {

/** @brief Exam questions rendered by MathTextView: prose and math sharing one baseline per line. */
class MathTextDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Exam Questions"_s);

      shell->setSubtitle("Mixed prose and mathematics, one baseline per line"_s);

      SafePointer<Column> body = SafePointer<Column>::create(14.0_sd);
      body->addChild(question("Question 1"_s,
                              "If \\( \\alpha \\) and \\( \\beta \\) are the roots of "
                              "\\( ax^2+bx+c=0 \\), then find the value of "
                              "\\( \\alpha^2+\\beta^2 \\) in terms of the coefficients."_s));
      body->addChild(question("Question 2"_s,
                              "Evaluate the limit \\[ \\lim_{x\\to 0} "
                              "\\frac{\\sin x}{x} \\] and justify each step of the "
                              "argument you use."_s));
      body->addChild(question("Question 3"_s,
                              "The number of ways of choosing \\( r \\) objects from "
                              "\\( n \\) is \\( \\binom{n}{r} \\), so show that "
                              "\\( \\sum_{r=0}^{n} \\binom{n}{r} = 2^n \\)."_s));
      body->addChild(question("A broken record survives"_s,
                              "This question's math \\( \\foo{x} \\) was mangled "
                              "upstream, and the prose around it still reads."_s));
      // One scope, so a drag runs the selection across every question.
      body->setLayoutParameters(body->layoutParameters()
                                .withMargin(Insets(16.0_sd)));
      SafePointer<SelectionScope> scope =
         SafePointer<SelectionScope>::create(SafePointer<Component>(body));

      SafePointer<ScrollView> scroll =
         SafePointer<ScrollView>::create(SafePointer<Component>(scope));
      scroll->setVerticalPolicy(ScrollBarPolicy::AS_NEEDED);
      shell->setContent(SafePointer<Component>(scroll));
      shell->setCentredBounds(680.0_sd, 620.0_sd);
      shell->open();
   }

private:
   static SafePointer<Component> question(const String& title, const String& text) {
      SafePointer<Card> card = SafePointer<Card>::create();

      card->setTitle(title);
      SafePointer<MathTextView> view = SafePointer<MathTextView>::create(text);
      card->body()->addChild(SafePointer<Component>(view));
      return(SafePointer<Component>(card));
   }
};
} // namespace com::example::ui::math

SRISHTI_UI_MAIN(com::example::ui::math::MathTextDemo)
