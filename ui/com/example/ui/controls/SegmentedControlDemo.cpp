// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a segmented control switching a calendar between day, week and month.
//
// Click a segment, or click once and use the arrow keys; the thumb slides to the choice and the label underneath
// follows every change through VALUE_CHANGED. A second control shows segments with icons, one of them disabled.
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

/** @brief A segmented control switching a calendar between day, week and month. */
class SegmentedControlDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Column>           content = SafePointer<Column>::create(14.0_sd);
      SafePointer<SegmentedControl> range   = SafePointer<SegmentedControl>::create(
         Array<String>::of("Day"_s, "Week"_s, "Month"_s));
      SafePointer<Label> shown = SafePointer<Label>::create("Showing one day"_s);

      range->setAccessibleName("Calendar range"_s);
      range->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                 [range, shown](SafePointer<Event>) mutable {
            shown->setText("Showing one "_s + range->segmentText(range->selectedIndex()).toLowerCase());
         }));
      content->addChild(alone(range));
      content->addChild(shown);

      SafePointer<SegmentedControl> view = SafePointer<SegmentedControl>::create();

      view->addSegment("Search"_s, IconRegistry::builtIn(StandardIcon::SEARCH));
      view->addSegment("Calendar"_s, IconRegistry::builtIn(StandardIcon::CALENDAR));
      view->addSegment("Copy"_s, IconRegistry::builtIn(StandardIcon::COPY));
      view->setSegmentEnabled(2_si, false);
      view->setAccessibleName("View"_s);
      content->addChild(SafePointer<Label>::create("With icons, the last one disabled:"_s));
      content->addChild(alone(view));
      content->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(content);
      Window::builder().title("Segmented control"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 460.0_sd, 260.0_sd))
      .content(page).build().show();
   }

private:
   /** @brief A control at its own width: a Column would stretch it across the window. */
   static SafePointer<Component> alone(SafePointer<Component> control) {
      SafePointer<Row> row = SafePointer<Row>::create(0.0_sd);

      row->addChild(control);
      return(SafePointer<Component>(row));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::SegmentedControlDemo)
