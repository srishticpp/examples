// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: a list model that answers a million rows without storing any.
#pragma once

#ifndef COM_EXAMPLE_UI_PERFORMANCE_MILLIONROWS_HPP
#define COM_EXAMPLE_UI_PERFORMANCE_MILLIONROWS_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::performance {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief A read-only list model of one million rows, each made on demand.
 *
 * The list view asks only for the rows it is about to show, so nothing here
 * keeps a row: get(index) builds "Row <index>" when it is called. Copies of a
 * model share one (empty) Data, which is what equals() compares.
 */
class MillionRows final : public ListModel<String> {
public:
   /// @brief Creates the model.
   MillionRows();

   /// @brief Creates the null-state model.
   MillionRows(snull);

   ~MillionRows() override = default;

   /// @brief Always one million.
   sint size() const override;

   /// @brief The text of row @p index, made when asked.
   String get(sint index) const override;

   /// @brief True for a model sharing this one's Data.
   sbool equals(const Object& other) const override;

   /// @brief The hash of the shared Data, or ZERO when null.
   HashCode hashCode() const override;

   /// @brief True for the null-state model.
   sbool isNull() const override;

   /// @brief "MillionRows", or the null string when null.
   String toString() const override;

private:
   struct Data {};
   SafePointer<Data> mData;
};
} // namespace com::example::ui::performance

#endif // COM_EXAMPLE_UI_PERFORMANCE_MILLIONROWS_HPP
