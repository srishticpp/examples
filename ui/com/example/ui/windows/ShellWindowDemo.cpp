// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the application shell window, at the size and place it opens
// itself.
//
// SrishtiWindow is the window a Srishti application wears: a title strip with
// the appearance control in it, a rail down the leading edge, the content, and
// a status bar across the foot. Given no bounds it opens at the shell's own
// default size, in the middle of the desktop's usable area -- where a desktop
// application belongs. setCentredBounds is how an application asks for a size
// of its own, and is commented out here so the default is what you see.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::windows {

class ShellWindowDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Srishti Shell"_s);

      // Two lines in the strip: what this window is, and what it is for.
      shell->setSubtitle("The window every Srishti application wears"_s);

      SafePointer<Column> content = SafePointer<Column>::create(10.0_sd);

      content->setLayoutParameters(content->layoutParameters()
                                   .withMargin(Insets(16.0_sd)));
      content->addChild(SafePointer<Label>::create(
                           "The strip above carries the title and the appearance "
                           "control."_s));
      content->addChild(SafePointer<Label>::create(
                           "The rail on the leading edge carries what this window "
                           "does."_s));
      content->addChild(SafePointer<Label>::create(
                           "The bar below reports what just happened."_s));
      shell->setContent(content);

      // Rail items are the application's own actions, as icons or short
      // words. They are what the rail is for; a window with none has no
      // rail at all.
      shell->addRailItem(SafePointer<Button>::create("One"_s));
      shell->addRailItem(SafePointer<Button>::create("Two"_s));

      // Asked for before the window exists, and honoured when it opens:
      //   shell->setCentredBounds(960.0_sd, 640.0_sd);
      const Window    window = shell->open();
      const Rectangle opened = window.bounds();

      // What the default actually was, reported by the window itself.
      shell->setStatusText(String::format(
                              "Opened at {} x {}, centred at {}, {} -- the shell's own default"_s,
                              static_cast<sint>(opened.width()), static_cast<sint>(opened.height()),
                              static_cast<sint>(opened.x()), static_cast<sint>(opened.y())));
   }
};
} // namespace com::example::ui::windows

SRISHTI_UI_MAIN(com::example::ui::windows::ShellWindowDemo)
