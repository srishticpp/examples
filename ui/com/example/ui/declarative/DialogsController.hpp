// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DialogsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of each dialog document the windows page loads and shows.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_DIALOGSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_DIALOGSCONTROLLER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/ColorDialogResult.hpp"
#include "com/srishticpp/ui/control/DialogResult.hpp"
#include "com/srishticpp/ui/control/FontDialogResult.hpp"
#include "com/srishticpp/ui/control/InputDialogResult.hpp"
#include "com/srishticpp/ui/event/ActionEvent.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::ColorDialogResult;
using com::srishticpp::ui::control::DialogResult;
using com::srishticpp::ui::control::FontDialogResult;
using com::srishticpp::ui::control::InputDialogResult;
using com::srishticpp::ui::event::ActionEvent;
/// @endcond

/**
 * What a dialog document of the windows page names as its controller: its completion handlers turn each result into
 * a line for the page's event log, handed to the function the page gives it. One is made for each document loaded,
 * and the page keeps it as long as the document, since a load holds its controller weakly.
 */
class DialogsController : public DefaultObject {
public:
   DialogsController();
   DialogsController(const DialogsController&)            = delete;
   DialogsController& operator=(const DialogsController&) = delete;

   /// Where the lines go: the page's event log.
   void setLog(Function<void(String)> log);

   void answered(DialogResult result);
   void inputAnswered(InputDialogResult result);
   void colorAnswered(ColorDialogResult result);
   void fontAnswered(FontDialogResult result);
   void pageTurned(sint page);
   void acted(SafePointer<ActionEvent> event);

private:
   struct Data;

   void note(const String& line);

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_DIALOGSCONTROLLER_HPP
