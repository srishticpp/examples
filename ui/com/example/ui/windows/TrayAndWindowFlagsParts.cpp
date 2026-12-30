// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// TrayAndWindowFlagsParts: the shared window, tray icon and click count of TrayAndWindowFlagsDemo.
#include "com/example/ui/windows/TrayAndWindowFlagsParts.hpp"

namespace com::example::ui::windows {

struct TrayAndWindowFlagsParts::Data {
   SafePointer<SrishtiWindow> dShell;
   SafePointer<Button>        dTray;
   SafePointer<Label>         dOpacity;
   TrayIcon                   dIcon   = TrayIcon(null);
   sint                       dClicks = 0_si;
   sbool                      dGreen  = false;
};

TrayAndWindowFlagsParts::TrayAndWindowFlagsParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

TrayAndWindowFlagsParts::TrayAndWindowFlagsParts(snull) : DefaultObject(null), mData(null) {
}

TrayAndWindowFlagsParts::~TrayAndWindowFlagsParts() = default;

sbool TrayAndWindowFlagsParts::isNull() const {
   return(!mData);
}

SafePointer<SrishtiWindow> TrayAndWindowFlagsParts::getShell() const {
   return(mData->dShell);
}

void TrayAndWindowFlagsParts::setShell(SafePointer<SrishtiWindow> value) {
   mData->dShell = value;
}

SafePointer<Button> TrayAndWindowFlagsParts::getTray() const {
   return(mData->dTray);
}

void TrayAndWindowFlagsParts::setTray(SafePointer<Button> value) {
   mData->dTray = value;
}

SafePointer<Label> TrayAndWindowFlagsParts::getOpacity() const {
   return(mData->dOpacity);
}

void TrayAndWindowFlagsParts::setOpacity(SafePointer<Label> value) {
   mData->dOpacity = value;
}

TrayIcon TrayAndWindowFlagsParts::getIcon() const {
   return(mData->dIcon);
}

void TrayAndWindowFlagsParts::setIcon(const TrayIcon& value) {
   mData->dIcon = value;
}

sint TrayAndWindowFlagsParts::getClicks() const {
   return(mData->dClicks);
}

void TrayAndWindowFlagsParts::setClicks(sint value) {
   mData->dClicks = value;
}

sbool TrayAndWindowFlagsParts::isGreen() const {
   return(mData->dGreen);
}

void TrayAndWindowFlagsParts::setGreen(sbool value) {
   mData->dGreen = value;
}
} // namespace com::example::ui::windows
