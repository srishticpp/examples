// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for popups at the window's edges.
//
// A bar along the top and another along the bottom each hold, from the left edge to the right, a combo box, a button
// with a tooltip, a button that opens a popover, and a button that opens a menu. Every popup opened from the right end
// would run past the window's edge, and one opened from the bottom bar past its bottom edge: each is slid back inside
// and stops clear of the edge, rather than against it. Resize the window narrower while a popover is open to see it
// keep that clearance as the window lays it out again. "Right to left" mirrors the bars, so the far end is the left.
//
// Every popup opened and every choice made is written to the log in the middle, and Reset puts the page back.

#include "com/srishticpp/ui/Tooltip.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/control/ContextMenu.hpp"
#include "com/srishticpp/ui/control/DefaultListModel.hpp"
#include "com/srishticpp/ui/control/Popover.hpp"
#include "com/srishticpp/ui/layout/BorderLayout.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

class PopupEdgesPlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Popup edges playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();
      SafePointer<BorderLayout>  page  = SafePointer<BorderLayout>::create();
      SafePointer<Row>           top   = edgeBar("Top"_s, log);
      SafePointer<Row>           foot  = edgeBar("Bottom"_s, log);

      shell->setSubtitle("Popups slid back from the window's edges"_s);
      log->setMaximumLines(500_si);
      SafePointer<CheckBox> mirrored     = SafePointer<CheckBox>::create("Right to left"_s);
      WeakPointer<CheckBox> weakMirrored = WeakPointer<CheckBox>::tryFromSharedObject(mirrored.get());

      (void)mirrored->addEventListener(EventType::ACTION, onEvent(Function<void()>([weakMirrored, page, log]() mutable {
            SafePointer<CheckBox> held = weakMirrored.lock();

            if (held) {
               page->setLayoutDirection(held->isSelected() ? LayoutDirection::RIGHT_TO_LEFT :
                                        LayoutDirection::LEFT_TO_RIGHT);
               log->append(held->isSelected() ? "Right to left"_s : "Left to right"_s);
            }
         })));
      SafePointer<Button> reset = button("Reset"_s, Function<void()>([mirrored, page, log]() mutable {
            mirrored->setSelected(false);
            page->setLayoutDirection(LayoutDirection::INHERIT);
            log->clear();
            log->append("Reset"_s);
         }));
      SafePointer<Row>    controls = SafePointer<Row>::create(16.0_sd);
      SafePointer<Column> middle   = SafePointer<Column>::create(8.0_sd);

      controls->addChild(SafePointer<Component>(mirrored));
      controls->addChild(SafePointer<Component>(reset));
      log->setLayoutParameters(log->layoutParameters().withGrow(1.0_sd));
      middle->addChild(SafePointer<Component>(controls));
      middle->addChild(SafePointer<Component>(log));
      page->addChild(SafePointer<Component>(top), LayoutParameters::Dock::TOP);
      page->addChild(SafePointer<Component>(foot), LayoutParameters::Dock::BOTTOM);
      page->addChild(SafePointer<Component>(middle), LayoutParameters::Dock::CENTER);
      shell->setContent(SafePointer<Component>(page));
      shell->setCentredBounds(760.0_sd, 520.0_sd);
      (void)shell->open();
   }

private:
   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }

   static SafePointer<Button> button(const String& text, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(text);

      (void)made->addEventListener(EventType::ACTION, onEvent(action));
      return(made);
   }

   /** A bar the window's width: a combo box, a tooltip, a popover and a menu, the last three at the far end. */
   static SafePointer<Row> edgeBar(const String& name, SafePointer<LogView> log) {
      SafePointer<Row> bar = SafePointer<Row>::create(8.0_sd);
      SafePointer<ComboBox<String> > fruit = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<DefaultListModel<String> >::create(
                                            Array<String>::of("Apple"_s, "Blackberry"_s, "Cherry"_s, "Damson"_s,
                                                              "Elderberry"_s, "Fig"_s, "Gooseberry"_s, "Huckleberry"_s,
                                                              "Kiwi"_s, "Lime"_s))));
      SafePointer<Component> gap  = SafePointer<Component>::create();
      SafePointer<Button>    tip  = SafePointer<Button>::create("Tip"_s);
      SafePointer<Button>    open = SafePointer<Button>::create("Popover"_s);
      SafePointer<Button>    menu = SafePointer<Button>::create("Menu"_s);

      (void)fruit->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                       [name, log](SafePointer<Event> happened) mutable {
            const ValueEvent *value = Class::tryCast<ValueEvent>(happened.getPointer());

            if (value != null) {
               log->append(String::format("{} combo: {}"_s, name, value->newValue()));
            }
         }));
      tip->setRichTooltip(Tooltip::of("A tooltip long enough to run past the window's edge from here."_s)
                          .withTitle("Near the edge"_s));
      SafePointer<Label> words = SafePointer<Label>::create("A popover opened at the window's edge.\n"
                                                            "Resize the window to see it keep clear of it."_s);

      words->setOverflow(Label::Overflow::WRAP);   // a line feed ends a line only in a wrapped label
      SafePointer<Popover> panel    = SafePointer<Popover>::create(SafePointer<Component>(words));
      WeakPointer<Button>  weakOpen = WeakPointer<Button>::tryFromSharedObject(open.get());

      (void)open->addEventListener(EventType::ACTION, onEvent(Function<void()>([panel, weakOpen, name, log]() mutable {
            SafePointer<Button> anchor = weakOpen.lock();

            if (anchor) {
               panel->showAt(SafePointer<Component>(anchor), name == "Top"_s ? PopoverPlacement::BELOW :
                             PopoverPlacement::ABOVE);
               log->append(name + " popover opened"_s);
            }
         })));
      SafePointer<ContextMenu> choices = SafePointer<ContextMenu>::create();

      for (const String& item : Array<String>::of("Cut"_s, "Copy"_s, "Paste"_s, "Select everything in the document"_s)) {
         choices->addItem(SafePointer<MenuItem>::create(item, Command(String::format("playground.{}"_s, item),
                                                                      Function<void()>([item, name, log]() mutable {
               log->append(String::format("{} menu: {}"_s, name, item));
            }))));
      }
      // A submenu: at the window's far side it opens before its menu, rather than sliding back over it.
      SafePointer<Menu>     paste = SafePointer<Menu>::create();
      SafePointer<MenuItem> more  = SafePointer<MenuItem>::create("Paste special"_s, Command("playground.more"_s,
                                                                                             Function<void()>([]() {
         })));

      for (const String& item : Array<String>::of("Paste as plain text"_s, "Paste and match the style"_s,
                                                  "Paste as a link"_s)) {
         paste->addItem(SafePointer<MenuItem>::create(item, Command(String::format("playground.{}"_s, item),
                                                                    Function<void()>([item, name, log]() mutable {
               log->append(String::format("{} submenu: {}"_s, name, item));
            }))));
      }
      more->setSubmenu(paste);
      choices->addItem(more);
      WeakPointer<Button> weakMenu = WeakPointer<Button>::tryFromSharedObject(menu.get());

      (void)menu->addEventListener(EventType::ACTION, onEvent(Function<void()>([choices, weakMenu, name, log]() mutable {
            SafePointer<Button> anchor = weakMenu.lock();

            if (anchor) {
               // From the button's far corner on the page's side -- its foot on the top bar, its head on the bottom
               // one -- so the menu would run past the window's edge and turns round that point instead.
               const sdouble across = anchor->isRightToLeft() ? 0.0_sd : anchor->bounds().width();
               const sdouble down   = name == "Top"_s ? anchor->bounds().height() : 0.0_sd;

               // A menu opened at a point has no control to read in the direction of, so it is given the button's.
               choices->setLayoutDirection(anchor->isRightToLeft() ? LayoutDirection::RIGHT_TO_LEFT :
                                           LayoutDirection::LEFT_TO_RIGHT);
               choices->show(Application::windowContaining(SafePointer<Component>(anchor)),
                             anchor->localToWindow(Point(across, down)));
               log->append(name + " menu opened"_s);
            }
         })));
      gap->setLayoutParameters(gap->layoutParameters().withGrow(1.0_sd));
      bar->addChild(SafePointer<Component>(fruit));
      bar->addChild(gap);
      bar->addChild(SafePointer<Component>(tip));
      bar->addChild(SafePointer<Component>(open));
      bar->addChild(SafePointer<Component>(menu));
      return(bar);
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::PopupEdgesPlayground)
