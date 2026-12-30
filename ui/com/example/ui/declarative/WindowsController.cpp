// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: WindowsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's windows page's controller.
 */

#include "com/example/ui/declarative/WindowsController.hpp"
#include "com/example/ui/declarative/WindowsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/PopoverPlacement.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::PopoverPlacement;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;

struct WindowsController::Data {
   SafePointer<MessageDialog>                    dConfirm;
   SafePointer<Popover>                          dHelp;
   SafePointer<Button>                           dPopoverButton;
   /// Each dialog document loaded and shown, with its controller, kept while the page lives: its handlers end with
   /// it, and a load holds its controller weakly.
   DynamicArray<LoadedUi>                        dShown;
   DynamicArray<SafePointer<DialogsController> > dControllers;
};

WindowsController::WindowsController()
   : PlaygroundBench(WindowsPage::styleSheet()), mData(SafePointer<Data>::create()) {
}

SafePointer<MessageDialog> WindowsController::confirm() const {
   return(mData->dConfirm);
}

void WindowsController::setConfirm(SafePointer<MessageDialog> value) {
   mData->dConfirm = value;
}

SafePointer<Popover> WindowsController::help() const {
   return(mData->dHelp);
}

void WindowsController::setHelp(SafePointer<Popover> value) {
   mData->dHelp = value;
}

SafePointer<Button> WindowsController::popoverButton() const {
   return(mData->dPopoverButton);
}

void WindowsController::setPopoverButton(SafePointer<Button> value) {
   mData->dPopoverButton = value;
}

void WindowsController::showDocument(const String& tag) {
   const Window owner = Application::windowContaining(SafePointer<Component>(matrix()));
   SafePointer<DialogsController> controller = SafePointer<DialogsController>::create();
   const WeakPointer<Object>      page(self());

   // The log line reaches the page only while it lives: the page holds the controller, never the reverse.
   controller->setLog(Function<void(String)>([page](String line) {
         SafePointer<WindowsController> live = Class::tryCast<WindowsController>(page.lock());

         if (!live.isNull()) {
            live->note(line);
         }
      }));
   const MarkupLoadOptions options = MarkupLoadOptions().withController(SafePointer<Object>(controller));
   const LoadedUi          loaded  = MarkupLoader().loadDocument(WindowsPage::dialogDocument(tag), "views/dialog.xml"_s,
                                                                 options);

   mData->dControllers.add(controller);
   mData->dShown.add(loaded);
   loaded.show(owner);
   append(String::format("Shown: {}"_s, tag));
}

LoadedUi WindowsController::lastShown() const {
   return(mData->dShown.size() == 0_si ? LoadedUi(null) : mData->dShown[mData->dShown.size() - 1_si]);
}

void WindowsController::showMessage() {
   showDocument("MessageDialog"_s);
}

void WindowsController::showInput() {
   showDocument("InputDialog"_s);
}

void WindowsController::showDialog() {
   showDocument("Dialog"_s);
}

void WindowsController::showWizard() {
   showDocument("Wizard"_s);
}

void WindowsController::showColor() {
   showDocument("ColorDialog"_s);
}

void WindowsController::showWindow() {
   showDocument("Window"_s);
}

void WindowsController::showFont() {
   showDocument("FontDialog"_s);
}

void WindowsController::showProgress() {
   showDocument("ProgressDialog"_s);
}

void WindowsController::showToast() {
   showDocument("Toast"_s);
}

void WindowsController::showDefined() {
   try {
      (void)mData->dConfirm->show(Application::windowContaining(SafePointer<Component>(matrix())));
      append("Shown: the defined dialog"_s);
   } catch (const Throwable& refused) {
      append(String::format("Refused: {}"_s, refused.getMessage()));
   }
}

void WindowsController::showPopover() {
   mData->dHelp->showAt(SafePointer<Component>(mData->dPopoverButton), PopoverPlacement::BELOW);
   append("Shown: the pop-up"_s);
}

void WindowsController::answered(DialogResult result) {
   append(String::format("Completed: {}"_s, result.isDismissed() ? "dismissed"_s : result.actionId()));
}

void WindowsController::note(const String& line) {
   append(line);
}

void WindowsController::popoverHidden() {
   append("Pop-up hidden"_s);
}

void WindowsController::activated(SafePointer<MdiSubWindow> window) {
   append(String::format("Active window: {}"_s, window.isNull() ? "none"_s : window->title()));
}

void WindowsController::resetValues() {
   if (!mData->dHelp.isNull() && mData->dHelp->isShowing()) {
      mData->dHelp->hide();
   }
}
} // namespace com::example::ui::declarative
