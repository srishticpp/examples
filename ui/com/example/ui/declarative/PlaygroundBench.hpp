// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundBench.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: What every page of the declarative playground does the same way: the bar's switches, the event log
 *              and Reset.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_PLAYGROUNDBENCH_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_PLAYGROUNDBENCH_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/event/ActionEvent.hpp"
#include "com/srishticpp/ui/event/ValueEvent.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::event::ActionEvent;
using com::srishticpp::ui::event::ValueEvent;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The part of a playground page's controller every page shares. A page's document injects its matrix and its event
 * log by `s:id`, names these handlers from its bar -- right to left, the next theme, its style sheet, the enabled
 * state, reduced motion, Reset -- and from its controls' events, and a page's controller derives from this class, adding its binding
 * sources and saying how its controls are put back (`record`) and its values reset (`resetValues`). Its handlers and
 * injection points are reflected here, so every page's document names them alike.
 */
class PlaygroundBench : public DefaultObject {
public:
   PlaygroundBench(const PlaygroundBench&)            = delete;
   PlaygroundBench& operator=(const PlaygroundBench&) = delete;

   ~PlaygroundBench() override;

   /// Injection point `matrix`: the controls the page's switches act on.
   SafePointer<Column> matrix() const;

   /// Sets injection point `matrix`.
   void setMatrix(SafePointer<Column> matrix);

   /// Injection point `log`: the column the event log's lines go into.
   SafePointer<Column> log() const;

   /// Sets injection point `log`.
   void setLog(SafePointer<Column> log);

   /// Handler of a control's value change: logs its class and the old and new values.
   void valueChanged(SafePointer<ValueEvent> event);

   /// Handler of a control's action: logs its class and the command id.
   void acted(SafePointer<ActionEvent> event);

   /// Turns the matrix right to left, or back to the application's direction.
   void toggleDirection();

   /// Moves to the next theme: light, dark, high contrast, then the system's again.
   void nextTheme();

   /// Installs the page's style sheet, or takes it away, while the controls are on screen.
   void toggleStyleSheet();

   /// Disables the matrix, or enables it again.
   void toggleEnabled();

   /// Reduces motion for the application, whatever the desktop says, or follows the desktop's setting again.
   void toggleReducedMotion();

   /// Puts the page back as the document made it, and empties the log.
   void reset();

   /// Handler of the window's close request: takes the page's style sheet back, rather than leaving it on whatever
   /// the application shows next. Twice is once.
   void closing();

   /// The initializer: records each control's state, for Reset, and installs the page's style sheet.
   void initialize(const LoadedUi& loaded);

protected:
   /// A bench whose Styled columns follow @p styleSheet, a style sheet's text.
   explicit PlaygroundBench(const String& styleSheet);

   /// Adds a line to the event log, dropping the oldest past its length.
   void append(const String& line);

   /** The controller itself, as the load that made it holds it: a dialog document it loads is handed it. Null
    *  before the initializer has run. */
   SafePointer<Object> self() const;

   /**
    * Records, for @p component, a function that puts its state back, unless it is bound to a source, which
    * resetValues() puts back. Called for every component under the matrix; the default records nothing.
    */
   virtual void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out);

   /// Puts every binding source back as the controller made it; the default has none.
   virtual void resetValues();

private:
   struct Data;

   /// The log keeps the newest lines; the oldest is removed when another arrives.
   static const sint LOG_LINES;

   /// Gives the log the room of all its lines at once, so the matrix above it keeps its size as lines arrive.
   void reserveLogRoom();

   /// record() for @p root and everything under it.
   void recordTree(const SafePointer<Component>& root, DynamicArray<Function<void()> >& out);

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_PLAYGROUNDBENCH_HPP
