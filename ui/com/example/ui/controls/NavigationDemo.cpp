// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: side navigation -- a navigation rail beside the page, and a drawer that slides over it.
//
// The rail lists the destinations; its menu button opens the drawer, which holds the same destinations with room
// for their full names. Pull the drawer out by dragging from the window's left edge, push it back by dragging it,
// or tap the dimmed page or press Escape. The switch turns the drawer into an inline sidebar that sits beside the
// page instead of over it.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief Side navigation -- a navigation rail beside the page, and a drawer that slides over it. */
class NavigationDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Label>          page    = SafePointer<Label>::create("Inbox"_s);
      SafePointer<NavigationRail> rail    = railOf(false);
      SafePointer<NavigationRail> full    = railOf(true);
      SafePointer<Switch>         inlined = SafePointer<Switch>::create("Sidebar beside the page"_s);
      SafePointer<Column>         body    = SafePointer<Column>::create(12.0_sd);
      SafePointer<Row>            beside  = SafePointer<Row>::create(0.0_sd);

      full->setMenuButtonShown(false);
      body->addChild(page);
      body->addChild(SafePointer<Label>::create("Drag from the left edge, or use the rail's menu button"_s));
      body->addChild(inlined);
      body->setLayoutParameters(LayoutParameters().withGrow(1.0_sd).withMargin(Insets(16.0_sd)));
      beside->addChild(rail);
      beside->addChild(body);

      SafePointer<Drawer> drawer = SafePointer<Drawer>::create(SafePointer<Component>(beside),
                                                               SafePointer<Component>(full));

      // The rail's menu button opens the drawer; both lists keep one selection and the page follows it.
      rail->addEventListener(EventType::ACTION, onEvent(Function<void()>([drawer, rail]() mutable {
            rail->setExpanded(false); // the drawer shows the names: the rail stays narrow
            drawer->toggle();
         })));
      Function<void(sint)> choose([page, rail, full, drawer](sint index) mutable {
                                  if (index < 0_si) {
                                     return;
                                  }
                                  page->setText(destinations()[index]);
                                  rail->setSelectedIndex(index);
                                  full->setSelectedIndex(index);
                                  if (drawer->mode() == Drawer::Mode::OVERLAY) {
                                     drawer->close();
                                  }
            });
      rail->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([choose, rail]() mutable {
            choose.apply(rail->selectedIndex());
         })));
      full->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([choose, full]() mutable {
            choose.apply(full->selectedIndex());
         })));
      inlined->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([drawer, inlined]() mutable {
            drawer->setMode(inlined->isSelected() ? Drawer::Mode::INLINE : Drawer::Mode::OVERLAY);
            drawer->setOpen(inlined->isSelected());
         })));
      Window::builder().title("Navigation"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 820.0_sd, 520.0_sd))
      .content(drawer).build().show();
   }

private:
   /** @brief The application's destinations, in order. */
   static Array<String> destinations() {
      return(Array<String>::of("Inbox"_s, "Calendar"_s, "Search"_s, "Settings"_s));
   }

   static Icon iconFor(sint index) {
      const Array<StandardIcon> glyphs = Array<StandardIcon>::of(StandardIcon::COPY, StandardIcon::CALENDAR,
                                                                 StandardIcon::SEARCH, StandardIcon::INFORMATION);

      return(IconRegistry::builtIn(glyphs[index]));
   }

   /** @brief A rail of every destination, narrow or expanded. */
   static SafePointer<NavigationRail> railOf(sbool expanded) {
      SafePointer<NavigationRail> rail  = SafePointer<NavigationRail>::create();
      const Array<String>         names = destinations();

      for (sint i = 0_si; i < names.length(); ++i) {
         rail->addItem(names[i], iconFor(i));
      }
      rail->setExpanded(expanded);
      rail->setSelectedIndex(0_si);
      return(rail);
   }

   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::NavigationDemo)
