// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: render transforms -- turn, scale and slide a component without disturbing the layout around it.
//
// The sliders turn, scale and slide the card in the middle; the cards beside it stay where they are, because a
// render transform moves what is drawn and what a pointer reaches, never the layout. The card's button still
// answers where the card is drawn. The buttons underneath animate the same three parts on the Animator.
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::animation {

class TransformsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Row>    cards  = SafePointer<Row>::create(24.0_sd);
      SafePointer<Card>   middle = cardOf("Transformed"_s);
      SafePointer<Column> page   = SafePointer<Column>::create(14.0_sd);

      cards->addChild(cardOf("Left"_s));
      cards->addChild(middle);
      cards->addChild(cardOf("Right"_s));
      page->addChild(cards);
      page->addChild(sliderRow("Turn"_s, -180.0_sd, 180.0_sd, 0.0_sd, Function<void(sdouble)>(
                                  [middle](sdouble degrees) mutable {
            middle->setRotation(degrees);
         })));
      page->addChild(sliderRow("Scale"_s, 0.25_sd, 2.0_sd, 1.0_sd, Function<void(sdouble)>(
                                  [middle](sdouble factor) mutable {
            middle->setScale(factor, factor);
         })));
      page->addChild(sliderRow("Slide"_s, -150.0_sd, 150.0_sd, 0.0_sd, Function<void(sdouble)>(
                                  [middle](sdouble offset) mutable {
            middle->setTranslation(Point(offset, 0.0_sd));
         })));

      SafePointer<Row>    buttons = SafePointer<Row>::create(8.0_sd);
      SafePointer<Button> spin    = SafePointer<Button>::create("Spin"_s);
      SafePointer<Button> pop     = SafePointer<Button>::create("Pop"_s);
      SafePointer<Button> drop    = SafePointer<Button>::create("Drop in"_s);

      spin->addEventListener(EventType::ACTION, onEvent(Function<void()>([middle]() {
            Animation::ofRotation(middle, 0.0_sd, 360.0_sd, Duration::ofMillis(600_sl))
            .setEasing(Easing::easeInOutCubic()).start();
         })));
      pop->addEventListener(EventType::ACTION, onEvent(Function<void()>([middle]() {
            Animation::ofScale(middle, 0.6_sd, 1.0_sd, Duration::ofMillis(400_sl)).setEasing(Easing::spring()).start();
         })));
      drop->addEventListener(EventType::ACTION, onEvent(Function<void()>([middle]() {
            Animation::ofTranslation(middle, Point(0.0_sd, -120.0_sd), Point(), Duration::ofMillis(350_sl))
            .setEasing(Easing::easeOutCubic()).start();
         })));
      buttons->addChild(spin);
      buttons->addChild(pop);
      buttons->addChild(drop);
      page->addChild(buttons);
      page->setLayoutParameters(LayoutParameters().withMargin(Insets(24.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> frame = SafePointer<Column>::create();

      frame->addChild(page);
      Window::builder().title("Render transforms"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 760.0_sd, 460.0_sd))
      .content(frame).build().show();
   }

private:
   /** @brief A card with a heading and a button that counts its presses. */
   static SafePointer<Card> cardOf(const String& title) {
      SafePointer<Card>   card    = SafePointer<Card>::create(title);
      SafePointer<Button> press   = SafePointer<Button>::create("Press me"_s);
      SafePointer<Label>  counted = SafePointer<Label>::create("Pressed 0 times"_s);
      SafePointer<sint>   presses = SafePointer<sint>::create(0_si);

      press->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                 [counted, presses](SafePointer<Event>) mutable {
            ++presses.get();
            counted->setText(String::format("Pressed {} times"_s, presses.get()));
         }));
      card->body()->addChild(press);
      card->body()->addChild(counted);
      card->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      return(card);
   }

   /** @brief A labelled slider whose every change calls @p apply with its value. */
   static SafePointer<Component> sliderRow(const String& name, sdouble minimum, sdouble maximum, sdouble start,
                                           Function<void(sdouble)> apply) {
      SafePointer<Row>    row    = SafePointer<Row>::create(10.0_sd);
      SafePointer<Label>  label  = SafePointer<Label>::create(name);
      SafePointer<Slider> slider = SafePointer<Slider>::create(minimum, maximum, start);

      slider->setAccessibleName(name);
      slider->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      slider->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                  [slider, apply](SafePointer<Event>) mutable {
            apply.apply(slider->value());
         }));
      row->addChild(label);
      row->addChild(slider);
      return(SafePointer<Component>(row));
   }

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }
};
} // namespace com::example::ui::animation

SRISHTI_UI_MAIN(com::example::ui::animation::TransformsDemo)
