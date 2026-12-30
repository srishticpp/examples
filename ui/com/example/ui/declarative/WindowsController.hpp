// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: WindowsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's windows page's controller.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_WINDOWSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_WINDOWSCONTROLLER_HPP

#include "com/example/ui/declarative/DialogsController.hpp"
#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/DialogResult.hpp"
#include "com/srishticpp/ui/control/MdiSubWindow.hpp"
#include "com/srishticpp/ui/control/MessageDialog.hpp"
#include "com/srishticpp/ui/control/Popover.hpp"

namespace com::example::ui::declarative {
/// @cond INTERNAL
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::DialogResult;
using com::srishticpp::ui::control::MdiSubWindow;
using com::srishticpp::ui::control::MessageDialog;
using com::srishticpp::ui::control::Popover;
/// @endcond

/**
 * The windows page's controller: shows each dialog the bar names, loaded afresh from its own document with a
 * DialogsController of its own that logs here; holds the defined message dialog and pop-up the page injects; and logs every result a
 * dialog's completion handler is told. The rest of the bar, the log and Reset are the bench's.
 */
class WindowsController : public PlaygroundBench {
public:
   WindowsController();

   /// Injection point `confirm`: the message dialog the page defines, shown once by showDefined().
   SafePointer<MessageDialog> confirm() const;
   void setConfirm(SafePointer<MessageDialog> value);

   /// Injection point `help`: the pop-up the page defines.
   SafePointer<Popover> help() const;
   void setHelp(SafePointer<Popover> value);

   /// Injection point `popoverButton`: where the pop-up is shown.
   SafePointer<Button> popoverButton() const;
   void setPopoverButton(SafePointer<Button> value);

   /// Each shows its dialog over the page's window, loaded from WindowsPage::dialogDocument().
   void showMessage();
   void showInput();
   void showDialog();
   void showWizard();
   void showColor();
   void showFont();
   void showProgress();
   void showToast();

   /// Shows a plain window: a document whose root is a Window tag.
   void showWindow();

   /// The dialog document the bar showed last, or the null-state LoadedUi before the first.
   LoadedUi lastShown() const;

   /// Shows the defined dialog; a second press is refused and logged, since a dialog is shown once.
   void showDefined();

   /// Shows the pop-up below its button.
   void showPopover();

   /// The defined dialog's completion handler, the pop-up's and the workspace's listeners: each logs what it was told.
   void answered(DialogResult result);
   void popoverHidden();
   void activated(SafePointer<MdiSubWindow> window);

   /// Adds a line to the event log: what a dialog document's controller reports.
   void note(const String& line);

protected:
   void resetValues() override;

private:
   struct Data;

   /// Loads the dialog document of `tag` with this controller and shows its root over the page's window.
   void showDocument(const String& tag);

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_WINDOWSCONTROLLER_HPP
