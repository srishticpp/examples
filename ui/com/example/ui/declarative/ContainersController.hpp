// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ContainersController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's containers pages controller: the values the containers bind to.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_CONTAINERSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_CONTAINERSCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Property.hpp"

namespace com::example::ui::declarative {
/**
 * The containers pages' controller: a split's divider positions `layout`, a panel's `panelOpen`, an accordion's open
 * `section`, a group's `useProxy` and a drawer's `drawerOpen`, each bound both ways in one column and one way in
 * another; the titles `panelTitle`, `groupTitle` and `cardTitle`, bound one way; and the bar's Change values from
 * code. The rest of the bar, the log and Reset are the bench's.
 */
class ContainersController : public PlaygroundBench {
public:
   ContainersController();

   /// Binding source `layout`: a split view's state.
   Property<String> layoutProperty();

   /// Binding source `panelOpen`: an expansion panel's open state.
   Property<sbool> panelOpenProperty();

   /// Binding source `section`: an accordion's open section.
   Property<sint> sectionProperty();

   /// Binding source `useProxy`: a group box's switch.
   Property<sbool> useProxyProperty();

   /// Binding source `drawerOpen`: a drawer's open state.
   Property<sbool> drawerOpenProperty();

   /// Binding source `panelTitle`: an expansion panel's title.
   Property<String> panelTitleProperty();

   /// Binding source `groupTitle`: a group box's title.
   Property<String> groupTitleProperty();

   /// Binding source `cardTitle`: a card's title.
   Property<String> cardTitleProperty();

   /// Moves every source from code, so every container bound to them follows.
   void changeValues();

protected:
   void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) override;
   void resetValues() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_CONTAINERSCONTROLLER_HPP
