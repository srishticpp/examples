// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MenusController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's menus page's controller.
 */

#include "com/example/ui/declarative/MenusController.hpp"
#include "com/example/ui/declarative/MenusPage.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::geometry::Point;

struct MenusController::Data {
   SafePointer<CommandPalette> dPalette;
   SafePointer<Button>         dPaletteButton;
   SafePointer<FindBar>        dFind;
   sbool                       dCanSave = true;
};

MenusController::MenusController()
   : PlaygroundBench(MenusPage::styleSheet()), mData(SafePointer<Data>::create()) {
}

SafePointer<CommandPalette> MenusController::palette() const {
   return(mData->dPalette);
}

void MenusController::setPalette(SafePointer<CommandPalette> value) {
   mData->dPalette = value;
}

SafePointer<Button> MenusController::paletteButton() const {
   return(mData->dPaletteButton);
}

void MenusController::setPaletteButton(SafePointer<Button> value) {
   mData->dPaletteButton = value;
}

SafePointer<FindBar> MenusController::find() const {
   return(mData->dFind);
}

void MenusController::setFind(SafePointer<FindBar> value) {
   mData->dFind = value;
}

void MenusController::newDocument() {
   append("Command: file.new"_s);
}

void MenusController::open() {
   append("Command: file.open"_s);
}

void MenusController::save() {
   append("Command: file.save"_s);
}

void MenusController::copy() {
   append("Command: edit.copy"_s);
}

void MenusController::paste() {
   append("Command: edit.paste"_s);
}

sbool MenusController::canSave() {
   return(mData->dCanSave);
}

void MenusController::toggleCanSave() {
   mData->dCanSave = !mData->dCanSave;
   // A command's state is asked when it is shown or run: the controls that hold it read it again on their next paint.
   SafePointer<Component> root = SafePointer<Component>(matrix());

   root->invalidatePaint();
   append(mData->dCanSave ? "Save may run"_s : "Save may not run"_s);
}

void MenusController::showPalette() {
   SafePointer<Button> anchor = mData->dPaletteButton;
   const Point         at     = anchor->localToWindow(Point(0.0_sd, anchor->bounds().height()));

   mData->dPalette->show(Application::windowContaining(SafePointer<Component>(anchor)), at);
   append("Shown: the command palette"_s);
}

void MenusController::closeFind() {
   mData->dFind->setVisible(false);
   append("Find bar closed"_s);
}

void MenusController::showFind() {
   mData->dFind->setVisible(true);
   append("Find bar shown"_s);
}

void MenusController::resetValues() {
   mData->dCanSave = true;
   if (mData->dFind) {
      mData->dFind->setVisible(true);
   }
}
} // namespace com::example::ui::declarative
