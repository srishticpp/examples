// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Miller columns over a tree.
#include "com/example/completeness/ColumnsPane.hpp"
#include "com/example/completeness/PaneSupport.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::completeness {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::animation;
using namespace com::srishticpp::ui::chart;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::state;

SafePointer<Component> ColumnsPane::make(PlaygroundLog log) {
   SafePointer<ColumnView<String> > browser =
      SafePointer<ColumnView<String> >::create(SafePointer<TreeModel<String> >(PaneSupport::project()));

   browser->setPreviewProvider(Function<SafePointer<Component>(String)>([](String item) {
         SafePointer<Label> said = SafePointer<Label>::create(String::format("{}\n\nA file of {} letters."_s, item,
                                                                             item.length()));

         said->setOverflow(Label::Overflow::WRAP);
         return(SafePointer<Component>(said));
      }));
   browser->setSelectionListener(Function<void(Optional<String>)>([browser, log](Optional<String> item) mutable {
         log.note(item.isPresent() ? "Columns: "_s + String::join(" / "_s, browser->selectedPath()) :
                  "Columns: nothing chosen"_s);
      }));
   SafePointer<Column> page = SafePointer<Column>::create(8.0_sd);
   SafePointer<Label>  tip  = SafePointer<Label>::create(
      "Choose a folder to open its column; Right and Left Arrow move between columns."_s);

   tip->setSecondary(true);
   // A little room under the tab strip, which the first row would otherwise touch.
   tip->setLayoutParameters(tip->layoutParameters().withMargin(Insets(10.0_sd, 0.0_sd, 0.0_sd, 0.0_sd)));
   page->addChild(SafePointer<Component>(tip));
   page->addChild(PaneSupport::grown(SafePointer<Component>(browser)));
   return(SafePointer<Component>(page));
}
} // namespace com::example::completeness
