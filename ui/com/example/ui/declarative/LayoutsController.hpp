// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LayoutsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's layouts page controller: logs every action, adds chips to the wrap, and
 *              switches the direction, theme, style sheet and enabled state the whole page shows.
 */

#pragma once

#ifndef COM_EXAMPLE_UI_DECLARATIVE_LAYOUTSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_LAYOUTSCONTROLLER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/event/ActionEvent.hpp"
#include "com/srishticpp/ui/event/ValueEvent.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/layout/Grid.hpp"
#include "com/srishticpp/ui/layout/LayoutParameters.hpp"
#include "com/srishticpp/ui/layout/WrapLayout.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::event::ActionEvent;
using com::srishticpp::ui::event::ValueEvent;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::layout::Grid;
using com::srishticpp::ui::layout::LayoutParameters;
using com::srishticpp::ui::layout::WrapLayout;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The layouts page's controller. The document names it with `s:controller`; the loader creates it, injects the grid
 * of layouts, the wrap and the event log, connects every button's and chip's `onAction`, and calls `initialize` last.
 * Every handler writes a line to the log; Reset takes away the chips Add chip put in the wrap and puts the page's
 * direction, theme, style sheet and enabled state back as the document made them.
 */
class LayoutsController : public DefaultObject {
public:
   LayoutsController();

   /// Injection point `layouts`: the grid of layouts the page's switches act on.
   SafePointer<Grid> layouts() const;

   /// Sets injection point `layouts`.
   void setLayouts(SafePointer<Grid> layouts);

   /// Injection point `wrap`: the wrap layout Add chip adds to.
   SafePointer<WrapLayout> wrap() const;

   /// Sets injection point `wrap`.
   void setWrap(SafePointer<WrapLayout> wrap);

   /// Injection point `log`: the column the event log's lines go into.
   SafePointer<Column> log() const;

   /// Sets injection point `log`.
   void setLog(SafePointer<Column> log);

   /// Handler of every button's and chip's action: logs its class and caption, and where the layout put it.
   void acted(SafePointer<ActionEvent> event);

   /// Adds a chip to the wrap, from code, as markup's children were added.
   void addChip();

   /// Turns the layouts right to left, or back to the application's direction.
   void toggleDirection();

   /// Moves to the next theme: light, dark, high contrast, then the system's again.
   void nextTheme();

   /// Installs the page's style sheet, or takes it away, while the layouts are on screen.
   void toggleStyleSheet();

   /// Disables the layouts' grid, or enables it again.
   void toggleEnabled();

   /// Puts the page back as the document made it, and empties the log.
   void reset();

   /// Logs the arrangement a reader's fold, unfold or drag left a split in: what `onValueChanged` reports.
   void splitChanged(SafePointer<ValueEvent> event);

   /// Takes the page's style sheet back out of the application as the window closes.
   void closing();

   /// The initializer: counts the wrap's chips, for Reset, and installs the page's style sheet.
   void initialize(const LoadedUi& loaded);

private:
   struct Data;

   /// The log keeps the newest lines; the oldest is removed when another arrives.
   static const sint LOG_LINES;
   /// The themes Next theme steps through; past the last, the system's theme again.
   static const sint THEMES;

   /// Writes @p line to the log, numbered.
   void append(const String& line);

   /// Collects every pane of every split under @p root, with the parameters it holds now.
   static void collectPanes(const SafePointer<Component>& root, DynamicArray<SafePointer<Component> >& panes,
                            DynamicArray<LayoutParameters>& parameters);

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_LAYOUTSCONTROLLER_HPP
