// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: SalesFigures.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The store dashboard's sample figures: revenue by region and period, targets and category shares.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_DASHBOARD_SALESFIGURES_HPP
#define COM_EXAMPLE_UIMARKUP_DASHBOARD_SALESFIGURES_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::uimarkup::dashboard {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * The dashboard's sample figures, the same on every run so a test can name them. A region is 0 for all of them, then
 * 1 to 4 (North, South, East, West); a period is 0 (a week of days), 1 (a month of weeks) or 2 (a quarter of months).
 * A static-only class: the figures a real dashboard would read from its store.
 */
class SalesFigures final {
public:
   SalesFigures() = delete;

   /// The regions, not counting "all".
   static const sint REGIONS;

   /// How many bars a period has: 7 days, 4 weeks or 3 months.
   static sint bucketCount(sint period);

   /// The revenue of @p region in bucket @p bucket of @p period, before any sale recorded today.
   static sdouble revenue(sint region, sint period, sint bucket);

   /// The revenue a bucket of @p period is meant to reach, for @p region.
   static sdouble target(sint region, sint period);

   /// The share of each category (books, games, music, toys) in @p region's sales; they add up to 100.
   static Array<sdouble> categoryShares(sint region);

   /// The share of visits that end in a sale, in percent.
   static sdouble conversion(sint region, sint period);
};
} // namespace com::example::uimarkup::dashboard

#endif // COM_EXAMPLE_UIMARKUP_DASHBOARD_SALESFIGURES_HPP
