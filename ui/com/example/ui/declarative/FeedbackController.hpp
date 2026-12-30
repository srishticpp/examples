// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: FeedbackController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's feedback pages' controller.
 */
#pragma once
#ifndef COM_EXAMPLE_UI_DECLARATIVE_FEEDBACKCONTROLLER_HPP
#define COM_EXAMPLE_UI_DECLARATIVE_FEEDBACKCONTROLLER_HPP

#include "com/example/ui/declarative/PlaygroundBench.hpp"
#include "com/srishticpp/lang/Property.hpp"

namespace com::example::ui::declarative {
/**
 * The feedback pages' controller: the progress, the count and the busy flag the pages' controls are bound to one way,
 * and the bar's Change values from code; what a notice's action reports is logged by the bench's acted. The
 * rest of the bar, the log and Reset are the bench's.
 */
class FeedbackController : public PlaygroundBench {
public:
   FeedbackController();

   /// Binding source `progress`: a progress bar's value, 0 to 100.
   Property<sdouble> progressProperty();

   /// Binding source `count`: a display's value.
   Property<sdouble> countProperty();

   /// Binding source `busy`: an indeterminate bar, a spinner, a skeleton, and whether a notice is shown.
   Property<sbool> busyProperty();

   /// Moves every source from code, so each control bound to them follows.
   void changeValues();

   /// Shows again, in the window that holds it, every toast in the matrix that has been dismissed, its entrance and
   /// clock starting over; one bound to a source is left to the source.
   void showToasts();

protected:
   void record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) override;
   void resetValues() override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::declarative

#endif // COM_EXAMPLE_UI_DECLARATIVE_FEEDBACKCONTROLLER_HPP
