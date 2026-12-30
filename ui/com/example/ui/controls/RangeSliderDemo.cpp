// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a range slider choosing a price band, with a gap kept between its two thumbs.
//
// Drag either thumb, or click the slider and use the arrow keys: Tab steps from the lower thumb to the upper one
// before it leaves the control. The list underneath follows every change through VALUE_CHANGED.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief A range slider choosing a price band, with a gap kept between its two thumbs. */
class RangeSliderDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Column>      content = SafePointer<Column>::create(12.0_sd);
      SafePointer<RangeSlider> price   = SafePointer<RangeSlider>::create(0.0_sd, 500.0_sd, 50.0_sd, 300.0_sd);
      SafePointer<Label>       result  = SafePointer<Label>::create(String::EMPTY);

      price->setStep(10.0_sd);
      price->setMinimumGap(20.0_sd);   // the band is never narrower than 20
      price->setAccessibleName("Price"_s);
      result->setText(summary(price));
      price->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                 [price, result](SafePointer<Event>) mutable {
            result->setText(summary(price));
         }));
      content->addChild(SafePointer<Label>::create("Price"_s));
      content->addChild(price);
      content->addChild(result);

      SafePointer<RangeSlider> level = SafePointer<RangeSlider>::create(0.0_sd, 1.0_sd, 0.25_sd, 0.75_sd,
                                                                        Orientation::VERTICAL);

      level->setAccessibleName("Level"_s);
      content->addChild(SafePointer<Label>::create("A vertical one rises from the bottom"_s));
      content->addChild(level);
      content->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(content);
      Window::builder().title("Range slider"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 460.0_sd, 380.0_sd))
      .content(page).build().show();
   }

private:
   /** @brief The items on offer, by price. */
   static Array<sint> prices() {
      return(Array<sint>::of(35_si, 60_si, 95_si, 120_si, 150_si, 210_si, 260_si, 340_si, 420_si, 480_si));
   }

   /** @brief How many items fall inside @p slider's band. */
   static String summary(const SafePointer<RangeSlider>& slider) {
      const Array<sint> all = prices();
      sint inBand           = 0_si;

      for (sint i = 0_si; i < all.length(); ++i) {
         if (all[i] >= slider->lowerValue() && all[i] <= slider->upperValue()) {
            ++inBand;
         }
      }
      return(String::format("{} to {}: {} of {} items"_s, static_cast<sint>(slider->lowerValue()),
                            static_cast<sint>(slider->upperValue()), inBand, all.length()));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::RangeSliderDemo)
