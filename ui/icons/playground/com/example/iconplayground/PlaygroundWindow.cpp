// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/PlaygroundWindow.hpp"

#include "com/example/iconplayground/IconLibrary.hpp"
#include "com/example/iconplayground/PlaygroundView.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::icon;

void PlaygroundWindow::open() {
   // Registered before the view reads the registry for its gallery.
   IconLibrary::install();

   SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Icon Playground"_s);

   shell->setSubtitle("icons drawn as the toolkit draws them, at every size and in every theme"_s);
   SafePointer<PlaygroundView> view = SafePointer<PlaygroundView>::create();

   view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                             .withMargin(Insets(18.0_sd)));
   shell->setContent(SafePointer<Component>(view));
   shell->setCentredBounds(1000.0_sd, 820.0_sd);
   shell->open();
   // The file dialog opens over the window, which exists only once it is open.
   view->setOwner(shell->window());
   const WeakPointer<PlaygroundView> weak(view);

   // Closing takes back everything the playground registered -- its icons,
   // the failures and files it registered, the glyphs it overrode -- so no
   // registry change outlives the window. The view lets the window go first,
   // since it holds the view that holds it.
   shell->setCloseRequestHandler(Function<sbool()>([weak]() {
         if (SafePointer<PlaygroundView> held = weak.lock()) {
            held->setOwner(Window(null));
         }
         const sint removed = IconLibrary::uninstall();

         // Said, so what closing leaves behind can be seen: nothing.
         System::out.formatln("Icon Playground: took back {} registrations; {} remain"_s, removed,
                              IconRegistry::names().length());
         return(true);
      }));
}
} // namespace com::example::iconplayground
