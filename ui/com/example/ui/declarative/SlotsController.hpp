// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: SlotsController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's slots and images page.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_SLOTSCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_SLOTSCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"

namespace com::example::ui::declarative {
/**
 * The slots and images page's controller: the bench's bar, log and Reset, and a handler that logs a click on the
 * first image. Reset puts each toggle button's selection back.
 */
class SlotsController : public PlaygroundBench {
public:
   SlotsController();

   /// A click on the fitted image: logged.
   void imageClicked();

protected:
   void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) override;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_SLOTSCONTROLLER_HPP
