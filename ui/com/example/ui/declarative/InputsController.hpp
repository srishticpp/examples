// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: InputsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's inputs page controller: bindings, handlers, the bar's switches and Reset.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_INPUTSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_INPUTSCONTROLLER_HPP

#include "com/srishticpp/image/Color.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/event/ActionEvent.hpp"
#include "com/srishticpp/ui/event/KeyGesture.hpp"
#include "com/srishticpp/ui/event/ValueEvent.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::image::Color;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::event::ActionEvent;
using com::srishticpp::ui::event::KeyGesture;
using com::srishticpp::ui::event::ValueEvent;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The inputs page's controller. The document names it with `s:controller`; the loader creates it, injects the page's
 * matrix and its event log, connects every input's `onValueChanged` and `onAction`, binds each row's two-way and
 * read-only columns to the values here, and calls `initialize` last. Every handler writes a line to the log; the bar's
 * buttons change the values from code, the direction, the theme, the style sheet and the enabled state, and Reset puts
 * every control and value back as the document made them.
 */
class InputsController : public DefaultObject {
public:
   InputsController();

   /// Binding source `machines`: a numeric field follows it both ways, a second shows it read-only.
   Property<sdouble> machinesProperty();

   /// Binding source `level`: sliders, a dial and a scroll bar follow it both ways or read-only.
   Property<sdouble> levelProperty();

   /// Binding source `low`: a range slider's lower value.
   Property<sdouble> lowProperty();

   /// Binding source `high`: a range slider's upper value.
   Property<sdouble> highProperty();

   /// Binding source `stars`: a rating control's value.
   Property<sdouble> starsProperty();

   /// Binding source `shortcut`: a shortcut field's gesture.
   Property<KeyGesture> shortcutProperty();

   /// Binding source `accent`: a swatch's colour.
   Property<Color> accentProperty();

   /// Binding source `name`: the text inputs' text.
   Property<String> nameProperty();

   /// Injection point `matrix`: the grid of inputs the page's switches act on.
   SafePointer<Column> matrix() const;

   /// Sets injection point `matrix`.
   void setMatrix(SafePointer<Column> matrix);

   /// Injection point `log`: the column the event log's lines go into.
   SafePointer<Column> log() const;

   /// Sets injection point `log`.
   void setLog(SafePointer<Column> log);

   /// Handler of every input's value change: logs the class and the old and new values.
   void valueChanged(SafePointer<ValueEvent> event);

   /// Handler of every input's action: logs the class and the command id.
   void acted(SafePointer<ActionEvent> event);

   /// Moves every bound value from code, so the inputs bound to them follow.
   void changeValues();

   /// Turns the matrix right to left, or back to the application's direction.
   void toggleDirection();

   /// Moves to the next theme: light, dark, high contrast, then the system's again.
   void nextTheme();

   /// Installs the page's style sheet, or takes it away, while the inputs are on screen.
   void toggleStyleSheet();

   /// Disables the matrix's container, or enables it again.
   void toggleEnabled();

   /// Puts the page back as the document made it, and empties the log.
   void reset();

   /// The initializer: records each input's state, for Reset, and installs the page's style sheet.
   void initialize(const LoadedUi& loaded);

private:
   struct Data;

   /// The log keeps the newest lines; the oldest is removed when another arrives.
   static const sint LOG_LINES;
   /// The themes Next theme steps through; past the last, the system's theme again.
   static const sint THEMES;

   /// Records, for every input under @p root not bound to a source, a function that puts its state back.
   static void record(const SafePointer<Component>& root, DynamicArray<Function<void()> >& out);

   /// Puts every bound value back as the controller made it.
   void resetValues();

   /// Adds a line to the event log, dropping the oldest past its length.
   void append(const String& line);

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_INPUTSCONTROLLER_HPP
