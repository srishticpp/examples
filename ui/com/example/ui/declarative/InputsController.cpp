// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: InputsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's inputs page controller: bindings, handlers, the bar's switches and Reset.
 */

#include "com/example/ui/declarative/InputsController.hpp"
#include "com/example/ui/declarative/InputsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/LayoutDirection.hpp"
#include "com/srishticpp/ui/control/ColorSwatch.hpp"
#include "com/srishticpp/ui/control/Dial.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/NumericField.hpp"
#include "com/srishticpp/ui/control/RangeSlider.hpp"
#include "com/srishticpp/ui/control/RatingControl.hpp"
#include "com/srishticpp/ui/control/ShortcutField.hpp"
#include "com/srishticpp/ui/control/Slider.hpp"
#include "com/srishticpp/ui/control/TextInputControl.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::LayoutDirection;
using com::srishticpp::ui::control::ColorSwatch;
using com::srishticpp::ui::control::Dial;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::NumericField;
using com::srishticpp::ui::control::RangeSlider;
using com::srishticpp::ui::control::RatingControl;
using com::srishticpp::ui::control::ShortcutField;
using com::srishticpp::ui::control::Slider;
using com::srishticpp::ui::control::TextInputControl;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::Theme;
using com::srishticpp::ui::theme::ThemeManager;

const sint InputsController::LOG_LINES = 6_si;
const sint InputsController::THEMES    = 3_si;

namespace {
const sdouble MACHINES = 12.0_sd;
const sdouble LEVEL    = 40.0_sd;
const sdouble LOW      = 20.0_sd;
const sdouble HIGH     = 70.0_sd;
const sdouble STARS    = 3.5_sd;
} // namespace

struct InputsController::Data {
   Property<sdouble>               dMachines { MACHINES };
   Property<sdouble>               dLevel { LEVEL };
   Property<sdouble>               dLow { LOW };
   Property<sdouble>               dHigh { HIGH };
   Property<sdouble>               dStars { STARS };
   Property<KeyGesture>            dShortcut { KeyGesture("Primary+S"_s) };
   Property<Color>                 dAccent { Color::fromArgb(0xFF1A7F37_sui) };
   Property<String>                dName { "Ada Lovelace"_s };
   SafePointer<Column>             dMatrix { null };
   SafePointer<Column>             dLog { null };
   DynamicArray<Function<void()> > dRestore;
   StyleSheet                      dSheet { StyleSheet::parse(InputsPage::styleSheet()) };
   sbool                           dSheetOn { false };
   sint                            dTheme { -1_si };   // -1: the system's theme
   sint                            dEvents { 0_si };
};

InputsController::InputsController() : mData(SafePointer<Data>::create()) {
}

Property<sdouble> InputsController::machinesProperty() {
   return(mData->dMachines);
}

Property<sdouble> InputsController::levelProperty() {
   return(mData->dLevel);
}

Property<sdouble> InputsController::lowProperty() {
   return(mData->dLow);
}

Property<sdouble> InputsController::highProperty() {
   return(mData->dHigh);
}

Property<sdouble> InputsController::starsProperty() {
   return(mData->dStars);
}

Property<KeyGesture> InputsController::shortcutProperty() {
   return(mData->dShortcut);
}

Property<Color> InputsController::accentProperty() {
   return(mData->dAccent);
}

Property<String> InputsController::nameProperty() {
   return(mData->dName);
}

SafePointer<Column> InputsController::matrix() const {
   return(mData->dMatrix);
}

void InputsController::setMatrix(SafePointer<Column> matrix) {
   mData->dMatrix = matrix;
}

SafePointer<Column> InputsController::log() const {
   return(mData->dLog);
}

void InputsController::setLog(SafePointer<Column> log) {
   mData->dLog = log;
}

void InputsController::valueChanged(SafePointer<ValueEvent> event) {
   const SafePointer<Component> target = event->target();

   append(String::format("{} value \"{}\" -> \"{}\""_s, target ? target->getClass().getSimpleName() : "?"_s,
                         event->oldValue(), event->newValue()));
}

void InputsController::acted(SafePointer<ActionEvent> event) {
   const SafePointer<Component> target = event->target();

   append(String::format("{} action, command \"{}\""_s, target ? target->getClass().getSimpleName() : "?"_s,
                         event->commandId()));
}

void InputsController::changeValues() {
   Data& data = mData.get();

   data.dMachines.set(data.dMachines.get() + 5.0_sd);
   data.dLevel.set(data.dLevel.get() >= 90.0_sd ? 10.0_sd : data.dLevel.get() + 15.0_sd);
   data.dLow.set(10.0_sd);
   data.dHigh.set(90.0_sd);
   data.dStars.set(data.dStars.get() >= 5.0_sd ? 1.0_sd : data.dStars.get() + 1.0_sd);
   data.dShortcut.set(KeyGesture("Primary+Shift+P"_s));
   data.dAccent.set(Color::fromArgb(0xFF8E5AD6_sui));
   data.dName.set("Grace Hopper"_s);
   append("Values changed from code: every bound input follows"_s);
}

void InputsController::toggleDirection() {
   const sbool rightToLeft = mData->dMatrix->layoutDirection() != LayoutDirection::RIGHT_TO_LEFT;

   mData->dMatrix->setLayoutDirection(rightToLeft ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::INHERIT);
   append(rightToLeft ? "Matrix right to left"_s : "Matrix in the application's direction"_s);
}

void InputsController::nextTheme() {
   Data& data = mData.get();

   data.dTheme = data.dTheme + 1_si >= THEMES ? -1_si : data.dTheme + 1_si;
   if (data.dTheme == 0_si) {
      ThemeManager::setTheme(Theme::light());
      append("Theme: light"_s);
   } else if (data.dTheme == 1_si) {
      ThemeManager::setTheme(Theme::dark());
      append("Theme: dark"_s);
   } else if (data.dTheme == 2_si) {
      ThemeManager::setTheme(Theme::highContrast());
      append("Theme: high contrast"_s);
   } else {
      ThemeManager::clearOverride();
      append("Theme: the system's"_s);
   }
}

void InputsController::toggleStyleSheet() {
   Data& data = mData.get();

   data.dSheetOn = !data.dSheetOn;
   if (data.dSheetOn) {
      Application::addStyleSheet(data.dSheet);
   } else {
      (void)Application::removeStyleSheet(data.dSheet);
   }
   append(data.dSheetOn ? "Style sheet installed: the Styled columns apply"_s :
          "Style sheet removed: every input paints with the theme"_s);
}

void InputsController::toggleEnabled() {
   const sbool enabled = !mData->dMatrix->isEnabled();

   mData->dMatrix->setEnabled(enabled);
   append(enabled ? "Matrix enabled"_s : "Matrix disabled: every input in it refuses the pointer and the keys"_s);
}

void InputsController::reset() {
   Data& data = mData.get();

   resetValues();
   for (sint i = 0_si; i < data.dRestore.size(); ++i) {
      Function<void()> restore = data.dRestore[i];

      restore.apply();
   }
   data.dMatrix->setEnabled(true);
   data.dMatrix->setLayoutDirection(LayoutDirection::INHERIT);
   data.dTheme = -1_si;
   ThemeManager::clearOverride();
   if (!data.dSheetOn) {
      data.dSheetOn = true;
      Application::addStyleSheet(data.dSheet);
   }
   for (const SafePointer<Component>& line : data.dLog->children()) {
      (void)data.dLog->removeChild(line);
   }
   data.dEvents = 0_si;
   append("Reset"_s);
}

void InputsController::initialize(const LoadedUi& loaded) {
   Data& data = mData.get();

   record(SafePointer<Component>(data.dMatrix), data.dRestore);
   data.dSheetOn = true;
   Application::addStyleSheet(data.dSheet);
   append(String::format("Initialized: {} ids, {} inputs recorded for Reset"_s, loaded.ids().length(),
                         data.dRestore.size()));
}

void InputsController::record(const SafePointer<Component>& root, DynamicArray<Function<void()> >& out) {
   // An input bound to a source is put back by putting the source back; the rest are put back one by one. The most
   // derived type is asked first: a numeric field is a text field whose state is its number.
   SafePointer<NumericField>     number = Class::tryCast<NumericField>(root);
   SafePointer<TextInputControl> text   = Class::tryCast<TextInputControl>(root);
   SafePointer<RangeSlider>      range  = Class::tryCast<RangeSlider>(root);
   SafePointer<Slider>           slider = Class::tryCast<Slider>(root);
   SafePointer<Dial>             dial   = Class::tryCast<Dial>(root);
   SafePointer<RatingControl>    stars  = Class::tryCast<RatingControl>(root);
   SafePointer<ShortcutField>    keys   = Class::tryCast<ShortcutField>(root);
   SafePointer<ColorSwatch>      swatch = Class::tryCast<ColorSwatch>(root);

   if (number && !number->valueProperty().isBound()) {
      const sdouble value = number->value();

      out.add(Function<void()>([number, value]() mutable {
            number->setValue(value);
         }));
   } else if (!number && text && !text->textProperty().isBound()) {
      const String value = text->text();

      out.add(Function<void()>([text, value]() mutable {
            text->setText(value);
         }));
   } else if (range && !range->lowerValueProperty().isBound() && !range->upperValueProperty().isBound()) {
      const sdouble lower = range->lowerValue();
      const sdouble upper = range->upperValue();

      out.add(Function<void()>([range, lower, upper]() mutable {
            range->setValues(lower, upper);
         }));
   } else if (slider && !slider->valueProperty().isBound()) {
      const sdouble value = slider->value();

      out.add(Function<void()>([slider, value]() mutable {
            slider->setValue(value);
         }));
   } else if (dial && !dial->valueProperty().isBound()) {
      const sdouble value = dial->value();

      out.add(Function<void()>([dial, value]() mutable {
            dial->setValue(value);
         }));
   } else if (stars && !stars->valueProperty().isBound()) {
      const sdouble value = stars->value();

      out.add(Function<void()>([stars, value]() mutable {
            stars->setValue(value);
         }));
   } else if (keys && !keys->gestureProperty().isBound()) {
      const KeyGesture value = keys->gesture();

      out.add(Function<void()>([keys, value]() mutable {
            keys->setGesture(value);
         }));
   } else if (swatch && !swatch->selectedProperty().isBound()) {
      const sbool value = swatch->isSelected();

      out.add(Function<void()>([swatch, value]() mutable {
            swatch->setSelected(value);
         }));
   }
   const SafePointer<Container> container = Class::tryCast<Container>(root);

   if (container) {
      for (const SafePointer<Component>& child : container->children()) {
         record(child, out);
      }
   }
}

void InputsController::resetValues() {
   Data& data = mData.get();

   data.dMachines.set(MACHINES);
   data.dLevel.set(LEVEL);
   data.dLow.set(LOW);
   data.dHigh.set(HIGH);
   data.dStars.set(STARS);
   data.dShortcut.set(KeyGesture("Primary+S"_s));
   data.dAccent.set(Color::fromArgb(0xFF1A7F37_sui));
   data.dName.set("Ada Lovelace"_s);
}

void InputsController::append(const String& line) {
   Data& data = mData.get();

   ++data.dEvents;
   if (data.dLog->childCount() >= LOG_LINES) {
      (void)data.dLog->removeChild(data.dLog->children()[0_si]);
   }
   data.dLog->addChild(SafePointer<Component>(SafePointer<Label>::create(String::format("{}. {}"_s, data.dEvents,
                                                                                        line))));
}
} // namespace com::example::ui::declarative
