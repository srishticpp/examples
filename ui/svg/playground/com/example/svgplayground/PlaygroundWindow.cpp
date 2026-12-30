// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/PlaygroundWindow.hpp"

#include "com/example/svgplayground/PlaygroundView.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::svgplayground {
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;

void PlaygroundWindow::open(Array<String> arguments) {
   SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("SVG Playground"_s);

   shell->setSubtitle("SVG documents drawn as vectors and as bitmaps"_s);
   SafePointer<PlaygroundView> view = SafePointer<PlaygroundView>::create();

   view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                             .withMargin(Insets(18.0_sd)));
   shell->setContent(SafePointer<Component>(view));
   shell->setCentredBounds(1100.0_sd, 820.0_sd);
   shell->open();
   // The dialogs open over the window, which exists only once it is open; it
   // is let go as it closes, since it holds the view that holds it.
   view->setOwner(shell->window());
   const WeakPointer<PlaygroundView> weak(view);

   shell->setCloseRequestHandler(Function<sbool()>([weak]() {
         if (SafePointer<PlaygroundView> held = weak.lock()) {
            held->setOwner(Window(null));
         }
         return(true);
      }));
   // As in Java, the arguments are the user's alone: the first names a file.
   if (arguments.length() > 0_si) {
      view->open(File(arguments[0_si]));
   }
}
} // namespace com::example::svgplayground
