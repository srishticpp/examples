// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: NavigationController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's navigation pages' controller.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_NAVIGATIONCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_NAVIGATIONCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Property.hpp"

namespace com::example::ui::declarative {
/**
 * The navigation pages' controller: the page, the dot, the section, the rail's width, the tab and the step the
 * pages' controls are bound to, both ways and one way, and the bar's Change values from code. The rest of the bar,
 * the log and Reset are the bench's.
 */
class NavigationController : public PlaygroundBench {
public:
   NavigationController();

   /// Binding source `page`: a pager's page, 0 to 2.
   Property<sint> pageProperty();

   /// Binding source `dot`: an indicator's lit dot, 0 to 3.
   Property<sint> dotProperty();

   /// Binding source `section`: a rail's destination, 0 to 2.
   Property<sint> sectionProperty();

   /// Binding source `wide`: whether a rail is expanded.
   Property<sbool> wideProperty();

   /// Binding source `tab`: a tab view's tab, 0 or 1.
   Property<sint> tabProperty();

   /// Binding source `step`: a swipe view's page, 0 to 2.
   Property<sint> stepProperty();

   /// Moves every source from code, so each control bound to them follows.
   void changeValues();

protected:
   void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) override;
   void resetValues() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_NAVIGATIONCONTROLLER_HPP
