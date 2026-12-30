// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a rating control -- give a rating in half stars, or show one read-only.
//
// Point at the stars to preview, click to rate, click the same star again to clear. The keys work too: the arrows
// step, Home clears, End gives full marks, and a digit gives that many stars.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief A rating control -- give a rating in half stars, or show one read-only. */
class RatingControlDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Column>        content = SafePointer<Column>::create(12.0_sd);
      SafePointer<RatingControl> yours   = SafePointer<RatingControl>::create();
      SafePointer<Label>         said    = SafePointer<Label>::create("Not rated yet"_s);

      yours->setHalfStepsAllowed(true);
      yours->setAccessibleName("Your rating"_s);
      yours->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                 [yours, said](SafePointer<Event>) mutable {
            said->setText(yours->value() == 0.0_sd ? "Not rated yet"_s :
                          String::format("You gave it {} of {}"_s, yours->value(), yours->maximum()));
         }));
      content->addChild(SafePointer<Label>::create("Your rating"_s));
      content->addChild(alone(yours));
      content->addChild(said);

      SafePointer<RatingControl> average = SafePointer<RatingControl>::create();

      average->setHalfStepsAllowed(true);
      average->setValue(4.5_sd);
      average->setReadOnly(true);
      average->setAccessibleName("Average rating"_s);
      content->addChild(SafePointer<Label>::create("Average of 212 reviews (read-only)"_s));
      content->addChild(alone(average));
      content->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(content);
      Window::builder().title("Rating"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 380.0_sd, 260.0_sd))
      .content(page).build().show();
   }

private:
   static SafePointer<Component> alone(SafePointer<Component> control) {
      SafePointer<Row> row = SafePointer<Row>::create(0.0_sd);

      row->addChild(control);
      return(SafePointer<Component>(row));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::RatingControlDemo)
