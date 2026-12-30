/*
 * A divider on its own, moving one edge of a layout that already exists.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/ui/layout/ResizeHandleSized.hpp"
#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/control/ResizeHandle.hpp"
#include "com/srishticpp/ui/event/ValueEvent.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::layout {

/** @brief Moves one edge of an existing layout with a free-standing ResizeHandle. */
class ResizeHandleDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Resize handles"_s);

      shell->setSubtitle("Drag a rule, or focus it and use the arrow keys"_s);

      // Stacked: a form-sized pane above whatever is left.
      SafePointer<Column>            column = SafePointer<Column>::create(0.0_sd);
      SafePointer<ResizeHandleSized> top    = ResizeHandleSized::of(
         pane("Above: drag the rule below me"_s), Orientation::VERTICAL, 160.0_sd);
      SafePointer<ResizeHandle> stacked = SafePointer<ResizeHandle>::create();

      drive(stacked, top);
      column->addChild(SafePointer<Component>(top));
      column->addChild(SafePointer<Component>(stacked));

      // Side by side, inside the lower pane: a sidebar beside the rest.
      SafePointer<Row> row = SafePointer<Row>::create(0.0_sd);
      SafePointer<ResizeHandleSized> side = ResizeHandleSized::of(
         pane("Sidebar: drag the rule to my right"_s), Orientation::HORIZONTAL, 220.0_sd);
      SafePointer<ResizeHandle> beside = SafePointer<ResizeHandle>::create(Orientation::HORIZONTAL);

      drive(beside, side);
      row->addChild(SafePointer<Component>(side));
      row->addChild(SafePointer<Component>(beside));
      row->addChild(pane("The rest takes what is left"_s));
      row->setLayoutParameters(row->layoutParameters().withGrow(1.0_sd));
      column->addChild(SafePointer<Component>(row));
      column->setLayoutParameters(column->layoutParameters().withMargin(Insets(16.0_sd)));

      shell->setContent(SafePointer<Component>(column));
      shell->setStatusText("Each rule reports how far it moved; the pane it "
                           "belongs to does the rest"_s);
      shell->setCentredBounds(900.0_sd, 640.0_sd);
      (void)shell->open();
   }

private:
   static SafePointer<Component> pane(const String& text) {
      SafePointer<Card>  card  = SafePointer<Card>::create();
      SafePointer<Label> label = SafePointer<Label>::create(text);

      card->body()->addChild(SafePointer<Component>(label));
      card->setLayoutParameters(card->layoutParameters().withGrow(1.0_sd));
      return(SafePointer<Component>(card));
   }

   /** Wires a handle to the pane it moves: the whole of what a caller writes. */
   static void drive(SafePointer<ResizeHandle> grip, SafePointer<ResizeHandleSized> sized) {
      grip->addEventListener(EventType::VALUE_CHANGED,
                             Function<void(SafePointer<Event>)>([sized](SafePointer<Event> e) mutable {
            ValueEvent *moved = Class::tryCast<ValueEvent>(e.getPointer());

            if (moved != null) {
               sized->setExtent(sized->extent() + Double::parseDouble(moved->newValue()) -
                                Double::parseDouble(moved->oldValue()));
            }
         }));
   }
};
} // namespace com::example::ui::layout

SRISHTI_UI_MAIN(com::example::ui::layout::ResizeHandleDemo)
