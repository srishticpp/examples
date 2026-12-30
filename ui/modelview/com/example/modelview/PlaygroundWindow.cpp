// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/PlaygroundWindow.hpp"

#include "com/example/modelview/AtLeast.hpp"
#include "com/example/modelview/ColumnsPane.hpp"
#include "com/example/modelview/EventLog.hpp"
#include "com/example/modelview/FormPane.hpp"
#include "com/example/modelview/ListPane.hpp"
#include "com/example/modelview/PaneIcons.hpp"
#include "com/example/modelview/ProxiesPane.hpp"
#include "com/example/modelview/SideOrBelow.hpp"
#include "com/example/modelview/TablePane.hpp"
#include "com/example/modelview/TreePane.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::modelview {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

void PlaygroundWindow::open(Array<String> arguments) {
   SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Model/View Playground"_s);

   shell->setSubtitle("Lists, tables, trees, forms and proxies over models that say what changed"_s);
   EventLog log;
   // One tab a view, each over its own model; every change their models fire is told to the log beside them.
   // Each tab carries an icon drawn from SVG, and fits its title, as an editor's tabs do.
   const Array<Tab> sections = Array<Tab>::of(
      Tab("list"_s, "List"_s, AtLeast::of(ListPane::make(log), 220.0_sd))
      .withIcon(PaneIcons::list()),
      Tab("table"_s, "Table"_s, AtLeast::of(TablePane::make(log), 220.0_sd))
      .withIcon(PaneIcons::table()),
      Tab("tree"_s, "Tree"_s, AtLeast::of(TreePane::make(log), 220.0_sd))
      .withIcon(PaneIcons::tree()),
      Tab("columns"_s, "Columns"_s, AtLeast::of(ColumnsPane::make(log), 380.0_sd))
      .withIcon(PaneIcons::columns()),
      Tab("form"_s, "Form"_s, AtLeast::of(FormPane::make(log), 420.0_sd))
      .withIcon(PaneIcons::form()),
      Tab("proxies"_s, "Proxies"_s, AtLeast::of(ProxiesPane::make(log), 340.0_sd))
      .withIcon(PaneIcons::proxies()));
   SafePointer<TabView> tabs = SafePointer<TabView>::create(sections);

   tabs->setTabFitted(true);
   // As in Java, the arguments are the user's alone: the first may name the tab to open on.
   const Array<String> named = Array<String>::of("list"_s, "table"_s, "tree"_s, "columns"_s, "form"_s, "proxies"_s);

   for (sint i = 0_si; arguments.length() > 0_si && i < named.length(); ++i) {
      if (arguments[0_si].equals(named[i])) {
         tabs->selectTab(i);
      }
   }
   SafePointer<Card> events = SafePointer<Card>::create();

   events->setTitle("Model events"_s);
   log.view()->setLayoutParameters(log.view()->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   events->body()->addChild(SafePointer<Component>(log.view()));
   tabs->setLayoutParameters(tabs->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd).withSplitWeight(2.0_sd));
   events->setLayoutParameters(events->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   SafePointer<SplitLayout> panes = SafePointer<SplitLayout>::create(Orientation::HORIZONTAL, 6.0_sd);

   panes->setResizable(true);
   panes->addChild(SafePointer<Component>(tabs));
   panes->addChild(SafePointer<Component>(events));
   // A short window -- a phone held sideways -- scrolls each pane rather than clipping its controls (AtLeast),
   // and a narrow one stands the event log under the views rather than beside them.
   SafePointer<SideOrBelow> shown = SideOrBelow::of(panes, 760.0_sd);

   shown->setLayoutParameters(shown->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                              .withMargin(Insets(18.0_sd)));
   shell->setContent(SafePointer<Component>(shown));
   shell->setCentredBounds(1180.0_sd, 760.0_sd);
   shell->open();
}
} // namespace com::example::modelview
