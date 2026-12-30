// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a splash screen that stays up exactly as long as the start-up work, and hands over to the main window.
//
// The start-up runs as a chain of steps on the UI thread, each reporting its message and fraction, so the event loop
// repaints the splash between them. When the work is done the main window is shown and SplashScreen::finish() closes
// the splash once that window's first frame is on the screen. The splash itself imposes no delay: the pause between
// steps here stands in for work that completes asynchronously -- a file read, a request -- in a real application.
//
// On iOS and Android the system launch screen fills this role, SplashScreen::isSupported() is false, and the same
// program simply opens its main window.
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::windows {

class SplashScreenDemo {
public:
   static void main(sunused const Array<String>& args) {
      SplashScreen splash(banner());

      splash.setTitle("Atlas"_s);
      splash.show();
      runStep(splash, 0_si);
   }

private:
   /** @brief A banner drawn a pixel at a time -- a band of colour fading across -- so the example needs no file. */
   static Image banner() {
      const sint           width  = 480_si;
      const sint           height = 200_si;
      DynamicArray<subyte> pixels(width * height * 4_si);

      for (sint y = 0_si; y < height; ++y) {
         for (sint x = 0_si; x < width; ++x) {
            pixels.add(static_cast<subyte>(30_si + x * 60_si / width));
            pixels.add(static_cast<subyte>(80_si + y * 80_si / height));
            pixels.add(static_cast<subyte>(160_si + x * 80_si / width));
            pixels.add(255_sub);
         }
      }
      return(Image(Bitmap(width, height, Bitmap::PixelFormat::RGBA8, pixels.releaseAsArray())));
   }

   /** @brief The application's real window, built once the start-up is done. */
   static Window mainWindow(sint finished) {
      SafePointer<Column> content = SafePointer<Column>::create(8.0_sd);

      content->addChild(SafePointer<Label>::create("Atlas is ready"_s));
      content->addChild(SafePointer<Label>::create(String::format("{} start-up steps finished"_s, finished)));
      return(Window::builder().title("Atlas"_s).bounds(Rectangle(120.0_sd, 120.0_sd, 560.0_sd, 360.0_sd))
             .content(content).build());
   }

   /** @brief What the start-up does, in order. */
   static Array<String> steps() {
      return(Array<String>::of("Reading the settings"_s, "Loading the catalogue"_s, "Indexing the documents"_s,
                               "Opening the last project"_s));
   }

   /** @brief Runs step @p index, then queues the next; after the last, hands over to the main window. */
   static void runStep(SplashScreen splash, sint index) {
      if (index == steps().length()) {
         Window main = mainWindow(steps().length());

         main.show();
         splash.finish(main);   // closes once the main window's first frame is up, and activates it
         return;
      }
      splash.setMessage(steps()[index]);
      splash.setProgress(static_cast<sdouble>(index) / static_cast<sdouble>(steps().length()));
      EventQueue::current().invokeLater(Function<void()>([splash, index]() {
            runStep(splash, index + 1_si);
         }), Duration::ofMillis(600_sl));
   }
};
} // namespace com::example::ui::windows

SRISHTI_UI_MAIN(com::example::ui::windows::SplashScreenDemo)
