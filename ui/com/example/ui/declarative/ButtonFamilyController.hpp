// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ButtonFamilyController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's button-family page controller: logs every action, supplies the copy
 *              button's text, and switches the direction, theme, style sheet and enabled state the whole page shows.
 */

#pragma once

#ifndef COM_EXAMPLE_UI_DECLARATIVE_BUTTONFAMILYCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_BUTTONFAMILYCONTROLLER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/event/ActionEvent.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::event::ActionEvent;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The button-family page's controller. The document names it with `s:controller`; the loader creates it, injects the
 * page's matrix and its event log, connects every control's `onAction` and the copy button's `contentSupplier`, binds
 * the Wi-Fi switches to `wifi`, and calls `initialize` last. Every handler writes a line to the log, so what the reader
 * does shows on screen; Reset puts every control, and the page's direction, theme, style sheet and enabled state, back
 * as the document made them.
 */
class ButtonFamilyController : public DefaultObject {
public:
   ButtonFamilyController();

   /// Binding source `wifi`: two Wi-Fi controls follow it both ways and a third shows it read-only.
   Property<sbool> wifiProperty();

   /// Injection point `matrix`: the grid of controls the page's switches act on.
   SafePointer<Column> matrix() const;

   /// Sets injection point `matrix`.
   void setMatrix(SafePointer<Column> matrix);

   /// Injection point `log`: the column the event log's lines go into.
   SafePointer<Column> log() const;

   /// Sets injection point `log`.
   void setLog(SafePointer<Column> log);

   /// Handler of every control's action: logs its class, caption, command id and, for a toggle, its state.
   void acted(SafePointer<ActionEvent> event);

   /// Handler of the links: logs the activation and consumes it, so the playground opens no browser.
   void followed(SafePointer<ActionEvent> event);

   /// Callback `contentSupplier` of the supplied copy button: answers the text to copy at the moment of the press.
   String currentKey();

   /// Turns the matrix right to left, or back to the application's direction.
   void toggleDirection();

   /// Moves to the next theme: light, dark, high contrast, then the system's again.
   void nextTheme();

   /// Installs the page's style sheet, or takes it away, while the controls are on screen.
   void toggleStyleSheet();

   /// Disables the matrix's container, or enables it again.
   void toggleEnabled();

   /// Turns `wifi` over from code, so the bound controls follow it.
   void flipWifi();

   /// Puts the page back as the document made it, and empties the log.
   void reset();

   /// The initializer: records each control's state, for Reset, and installs the page's style sheet.
   void initialize(const LoadedUi& loaded);

private:
   struct Data;
   /// One control's state as the document made it, for Reset.
   struct Initial;

   /// The log keeps the newest lines; the oldest is removed when another arrives.
   static const sint LOG_LINES;
   /// The themes Next theme steps through; past the last, the system's theme again.
   static const sint THEMES;

   /// Records every toggle and link under @p root, in tree order, with its state now.
   static void record(const SafePointer<Component>& root, DynamicArray<Initial>& out);

   /// Adds a line to the event log, dropping the oldest past its length.
   void append(const String& line);

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_BUTTONFAMILYCONTROLLER_HPP
