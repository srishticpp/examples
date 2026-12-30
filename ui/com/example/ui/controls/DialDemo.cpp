// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: dials -- a volume knob with ends, and a compass bearing that turns all the way round.
//
// Drag around a knob to turn it, scroll the wheel over it, or click it and use the arrow keys, PageUp and PageDown.
// The volume stops at its ends; the bearing carries on past 359 to 0.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief Dials -- a volume knob with ends, and a compass bearing that turns all the way round. */
class DialDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Row>  content = SafePointer<Row>::create(32.0_sd);
      SafePointer<Dial> volume  = SafePointer<Dial>::create(0.0_sd, 100.0_sd, 40.0_sd);
      SafePointer<Dial> bearing = SafePointer<Dial>::create(0.0_sd, 360.0_sd, 90.0_sd);

      bearing->setWrapping(true);
      bearing->setStep(5.0_sd);
      content->addChild(captioned(volume, "Volume"_s, "%"_s));
      content->addChild(captioned(bearing, "Bearing"_s, String("\xC2\xB0", 2_si)));
      content->setLayoutParameters(LayoutParameters().withMargin(Insets(20.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(content);
      Window::builder().title("Dials"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 420.0_sd, 240.0_sd))
      .content(page).build().show();
   }

private:
   /** @brief A dial with a caption under it that reads its value. */
   static SafePointer<Component> captioned(SafePointer<Dial> dial, const String& name, const String& unit) {
      SafePointer<Column> column = SafePointer<Column>::create(6.0_sd);
      SafePointer<Label>  value  = SafePointer<Label>::create(String::EMPTY);
      auto show = Function<void()>([dial, value, name, unit]() mutable {
            value->setText(String::format("{}: {}{}"_s, name, static_cast<sint>(dial->value()), unit));
         });

      show.apply();
      dial->setAccessibleName(name);
      dial->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                [show](SafePointer<Event>) mutable {
            show.apply();
         }));
      dial->setLayoutParameters(LayoutParameters().withAlignment(LayoutParameters::Alignment::CENTER,
                                                                 LayoutParameters::Alignment::START));
      column->addChild(dial);
      column->addChild(value);
      return(SafePointer<Component>(column));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::DialDemo)
