// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/StatesPanel.hpp"

#include "com/example/iconplayground/PanelParts.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::accessibility;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;

struct StatesPanel::Data {
   SafePointer<ScrollView>            dScroll;
   DynamicArray<SafePointer<Button> > dButtons;
};

namespace {
/// Each state's caption, in the order buttonFor() makes them.
Array<String> captions() {
   return(Array<String>::of("Normal"_s, "Hover: point at it"_s, "Pressed: press and hold"_s, String::EMPTY,
                            "Disabled"_s, "Primary: an action"_s));
}

/// What the toggle's caption says: whether it is checked, as a reader is told.
String selectedCaption(sbool selected) {
   return(selected ? "Selected: on, click to clear"_s : "Selected: off, click to set"_s);
}

/// The button for state @p index: a toggle held on for "Selected", disabled
/// for "Disabled", primary for "Primary", an ordinary button otherwise.
SafePointer<Button> buttonFor(sint index, sbool withText) {
   const String        text = withText ? "Save"_s : String::EMPTY;
   SafePointer<Button> button(null);

   if (index == 3_si) {
      SafePointer<ToggleButton> toggle = SafePointer<ToggleButton>::create(text);

      toggle->setSelected(true);
      button = SafePointer<Button>(toggle);
   } else {
      button = SafePointer<Button>::create(text);
   }
   if (index == 4_si) {
      button->setEnabled(false);
   } else if (index == 5_si) {
      button->setPrimary(true);
   }
   if (!withText) {
      // An icon-only button is named for a reader as a toolbar names its own.
      button->setAccessibleName("Save"_s);
      button->setTooltip("Save"_s);
   }
   return(button);
}
} // namespace

StatesPanel::StatesPanel(String name) : mData(SafePointer<Data>::create()) {
   const Array<String> all    = captions();
   SafePointer<Column> column = SafePointer<Column>::create(14.0_sd);

   column->addChild(PanelParts::lines(Array<String>::of(
                                         "Real buttons, drawn by the toolkit: point at and press the ones captioned "
                                         "for it."_s,
                                         "Each draws its icon in its text's ink, so one monochrome icon follows "
                                         "every state."_s)));
   for (sint row = 0_si; row < 2_si; ++row) {
      const sbool             withText = row == 0_si;
      SafePointer<WrapLayout> buttons  = SafePointer<WrapLayout>::create(28.0_sd, 16.0_sd);

      for (sint i = 0_si; i < all.length(); ++i) {
         SafePointer<Button> button = buttonFor(i, withText);

         mData->dButtons.add(button);
         if (i != 3_si) {
            buttons->addChild(PanelParts::captioned(SafePointer<Component>(button), all[i]));
            continue;
         }
         // The toggle: a state it keeps, set and cleared by a click, and said
         // as it changes -- unlike Primary, which is emphasis on an action.
         SafePointer<Label> state = PanelParts::note(selectedCaption(true));

         (void)button->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                           [state](SafePointer<Event> event) mutable {
               state->setText(selectedCaption(event->currentTarget()->hasAccessibleState(
                                                 AccessibleState::CHECKED)));
            }));
         buttons->addChild(PanelParts::captioned(SafePointer<Component>(button), state));
      }
      column->addChild(SafePointer<Component>(PanelParts::heading(withText ? "With text"_s : "Icon only"_s)));
      column->addChild(SafePointer<Component>(buttons));
   }
   column->setLayoutParameters(column->layoutParameters().withMargin(Insets(4.0_sd, 4.0_sd, 16.0_sd, 4.0_sd)));
   mData->dScroll = SafePointer<ScrollView>::create(SafePointer<Component>(column));
   mData->dScroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
   showIcon(name);
}

StatesPanel::StatesPanel(snull) : Container(null), mData(null) {
}

StatesPanel::~StatesPanel() = default;

void StatesPanel::showIcon(const String& name) {
   const Icon icon = Icon::named(name);

   for (sint i = 0_si; i < mData->dButtons.size(); ++i) {
      mData->dButtons[i]->setIcon(icon);
   }
}

sbool StatesPanel::isNull() const {
   return(!mData || Container::isNull());
}

Size StatesPanel::onMeasure(Constraints constraints) {
   attach();
   return(mData->dScroll->measure(constraints));
}

void StatesPanel::onArrange(Rectangle localBounds) {
   attach();
   mData->dScroll->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void StatesPanel::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dScroll));
   }
}
} // namespace com::example::iconplayground
