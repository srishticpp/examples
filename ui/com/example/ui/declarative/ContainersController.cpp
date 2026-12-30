// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ContainersController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's containers pages controller: the values the containers bind to.
 */

#include "com/example/ui/declarative/ContainersController.hpp"
#include "com/example/ui/declarative/ContainersPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/ui/control/Accordion.hpp"
#include "com/srishticpp/ui/control/Drawer.hpp"
#include "com/srishticpp/ui/control/ExpansionPanel.hpp"
#include "com/srishticpp/ui/control/GroupBox.hpp"
#include "com/srishticpp/ui/control/SplitView.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::control::Accordion;
using com::srishticpp::ui::control::Drawer;
using com::srishticpp::ui::control::ExpansionPanel;
using com::srishticpp::ui::control::GroupBox;
using com::srishticpp::ui::control::SplitView;

struct ContainersController::Data {
   Property<String> dLayout { String::EMPTY };
   Property<sbool>  dPanelOpen { true };
   Property<sint>   dSection { 1_si };
   Property<sbool>  dUseProxy { false };
   Property<sbool>  dDrawerOpen { true };
   Property<String> dPanelTitle { "Details"_s };
   Property<String> dGroupTitle { "Proxy"_s };
   Property<String> dCardTitle { "Clipped"_s };
};

namespace {
/// A two-pane split's state with these weights: what the bound splits are given.
String layoutOf(sdouble first, sdouble second) {
   SafePointer<SplitView> split = SafePointer<SplitView>::create();

   split->addPane(SafePointer<Component>::create(), first);
   split->addPane(SafePointer<Component>::create(), second);
   return(split->saveState());
}

/// Whether @p panel is one of an accordion's sections, which the accordion puts back.
sbool inAccordion(const SafePointer<ExpansionPanel>& panel) {
   for (SafePointer<Component> at = SafePointer<Component>(panel->parent()); at;
        at = SafePointer<Component>(at->parent())) {
      if (Class::tryCast<Accordion>(at)) {
         return(true);
      }
   }
   return(false);
}
} // namespace

ContainersController::ContainersController()
   : PlaygroundBench(ContainersPage::styleSheet()), mData(SafePointer<Data>::create()) {
   mData->dLayout.set(layoutOf(1.0_sd, 1.0_sd));
}

Property<String> ContainersController::layoutProperty() {
   return(mData->dLayout);
}

Property<sbool> ContainersController::panelOpenProperty() {
   return(mData->dPanelOpen);
}

Property<sint> ContainersController::sectionProperty() {
   return(mData->dSection);
}

Property<sbool> ContainersController::useProxyProperty() {
   return(mData->dUseProxy);
}

Property<sbool> ContainersController::drawerOpenProperty() {
   return(mData->dDrawerOpen);
}

Property<String> ContainersController::panelTitleProperty() {
   return(mData->dPanelTitle);
}

Property<String> ContainersController::groupTitleProperty() {
   return(mData->dGroupTitle);
}

Property<String> ContainersController::cardTitleProperty() {
   return(mData->dCardTitle);
}

void ContainersController::changeValues() {
   Data& data = mData.get();

   data.dLayout.set(layoutOf(3.0_sd, 1.0_sd));
   data.dPanelOpen.set(!data.dPanelOpen.get());
   data.dSection.set(data.dSection.get() == 0_si ? 1_si : 0_si);
   data.dUseProxy.set(!data.dUseProxy.get());
   data.dDrawerOpen.set(!data.dDrawerOpen.get());
   data.dPanelTitle.set(data.dPanelTitle.get().equals("Details"_s) ? "Summary"_s : "Details"_s);
   data.dGroupTitle.set(data.dGroupTitle.get().equals("Proxy"_s) ? "Gateway"_s : "Proxy"_s);
   data.dCardTitle.set(data.dCardTitle.get().equals("Clipped"_s) ? "Trimmed"_s : "Clipped"_s);
   append("Values changed from code: every bound container follows"_s);
}

void ContainersController::record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) {
   // A container bound to a source is put back by putting the source back; the rest are put back one by one.
   SafePointer<SplitView>      split     = Class::tryCast<SplitView>(component);
   SafePointer<Accordion>      accordion = Class::tryCast<Accordion>(component);
   SafePointer<ExpansionPanel> panel     = Class::tryCast<ExpansionPanel>(component);
   SafePointer<GroupBox>       group     = Class::tryCast<GroupBox>(component);
   SafePointer<Drawer>         drawer    = Class::tryCast<Drawer>(component);

   if (split && !split->stateProperty().isBound()) {
      const String state = split->saveState();

      out.add(Function<void()>([split, state]() mutable {
            split->setState(state);
         }));
   } else if (accordion && !accordion->expandedIndexProperty().isBound()) {
      const sint index = accordion->expandedIndex();

      out.add(Function<void()>([accordion, index]() mutable {
            accordion->setExpandedIndex(index);
         }));
   } else if (panel && !panel->expandedProperty().isBound() && !inAccordion(panel)) {
      const sbool open = panel->isExpanded();

      out.add(Function<void()>([panel, open]() mutable {
            panel->setExpanded(open);
         }));
   } else if (group && !group->checkedProperty().isBound()) {
      const sbool on = group->isChecked();

      out.add(Function<void()>([group, on]() mutable {
            group->setChecked(on);
         }));
   } else if (drawer && !drawer->openProperty().isBound()) {
      const sbool open = drawer->isOpen();

      out.add(Function<void()>([drawer, open]() mutable {
            drawer->setOpenImmediately(open);
         }));
   }
}

void ContainersController::resetValues() {
   mData->dLayout.set(layoutOf(1.0_sd, 1.0_sd));
   mData->dPanelOpen.set(true);
   mData->dSection.set(1_si);
   mData->dUseProxy.set(false);
   mData->dDrawerOpen.set(true);
   mData->dPanelTitle.set("Details"_s);
   mData->dGroupTitle.set("Proxy"_s);
   mData->dCardTitle.set("Clipped"_s);
}
} // namespace com::example::ui::declarative
