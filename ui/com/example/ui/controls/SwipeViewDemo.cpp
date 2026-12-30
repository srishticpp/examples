// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: an onboarding flow -- pages that swipe, dots that follow them, and buttons that turn them from code.
//
// Swipe the pages with a finger or the mouse, use a horizontal trackpad swipe, or press the arrow keys; the dots
// underneath follow, and a click on a dot turns to its page. Back and Next turn pages from code; on the last page
// Next becomes Done.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief An onboarding flow -- pages that swipe, dots that follow them, and buttons that turn them from code. */
class SwipeViewDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SwipeView>     pages = SafePointer<SwipeView>::create();
      SafePointer<PageIndicator> dots  = SafePointer<PageIndicator>::create();
      SafePointer<Button>        back  = SafePointer<Button>::create("Back"_s);
      SafePointer<Button>        next  = SafePointer<Button>::create("Next"_s);
      SafePointer<Row>           bar   = SafePointer<Row>::create(8.0_sd);
      SafePointer<Column>        frame = SafePointer<Column>::create(8.0_sd);

      pages->addPage(pageOf("Welcome"_s, "A short tour of what is new."_s));
      pages->addPage(pageOf("Sync"_s, "Your documents follow you to every device."_s));
      pages->addPage(pageOf("Share"_s, "Invite others to edit with you."_s));
      pages->addPage(pageOf("Ready"_s, "That is everything. Enjoy."_s));
      pages->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      dots->attachTo(pages);

      // The buttons follow the page the view is on, however it got there.
      Function<void()> refresh([pages, back, next]() mutable {
                               back->setEnabled(pages->currentIndex() > 0_si);
                               next->setText(pages->currentIndex() + 1_si == pages->pageCount() ? "Done"_s : "Next"_s);
            });

      refresh.apply();
      pages->addEventListener(EventType::VALUE_CHANGED, onEvent(refresh));
      back->addEventListener(EventType::ACTION, onEvent(Function<void()>([pages]() mutable {
            (void)pages->previous();
         })));
      next->addEventListener(EventType::ACTION, onEvent(Function<void()>([pages]() mutable {
            if (!pages->next()) {
               Application::exit(); // Done
            }
         })));
      SafePointer<Component> spacer = SafePointer<Component>::create();

      spacer->setLayoutParameters(LayoutParameters().withGrow(1.0_sd));
      bar->addChild(back);
      bar->addChild(spacer);
      bar->addChild(dots);
      bar->addChild(SafePointer<Component>::create());
      bar->addChild(next);
      bar->setLayoutParameters(LayoutParameters().withMargin(Insets(12.0_sd)));
      frame->addChild(pages);
      frame->addChild(bar);
      Window::builder().title("Welcome"_s).bounds(Rectangle(120.0_sd, 120.0_sd, 520.0_sd, 360.0_sd))
      .content(frame).build().show();
   }

private:
   /** @brief One onboarding page: a heading and a line under it. */
   static SafePointer<Component> pageOf(const String& heading, const String& line) {
      SafePointer<Column> page  = SafePointer<Column>::create(10.0_sd);
      SafePointer<Label>  title = SafePointer<Label>::create(heading);

      title->setHeading(true);
      page->addChild(title);
      page->addChild(SafePointer<Label>::create(line));
      page->setLayoutParameters(LayoutParameters().withMargin(Insets(32.0_sd)));
      return(SafePointer<Component>(page));
   }

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::SwipeViewDemo)
