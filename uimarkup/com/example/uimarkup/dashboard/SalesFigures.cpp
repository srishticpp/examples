// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: SalesFigures.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The store dashboard's sample figures.
 */

#include "com/example/uimarkup/dashboard/SalesFigures.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/Math.hpp"

namespace com::example::uimarkup::dashboard {
namespace {
/// Each region's size against the others: North, South, East, West.
const Array<sdouble> WEIGHTS = Array<sdouble>::of(1.0_sd, 0.8_sd, 1.25_sd, 0.65_sd);

/// What one bucket of each period is worth in a region of weight 1.
const Array<sdouble> SCALES = Array<sdouble>::of(1200.0_sd, 8400.0_sd, 36000.0_sd);
} // namespace

const sint SalesFigures::REGIONS = 4_si;

sint SalesFigures::bucketCount(sint period) {
   if (period < 0_si || period > 2_si) {
      throw IllegalArgumentException(String::format("Unknown period [period={}]"_s, period));
   }
   return(Array<sint>::of(7_si, 4_si, 3_si)[period]);
}

sdouble SalesFigures::revenue(sint region, sint period, sint bucket) {
   if (region == 0_si) {
      sdouble sum = 0.0_sd;

      for (sint each = 1_si; each <= REGIONS; ++each) {
         sum += revenue(each, period, bucket);
      }
      return(sum);
   }
   (void)bucketCount(period);
   // A swell over the period, shifted per region, so no two regions draw the same shape.
   const sdouble swell = 1.0_sd + 0.3_sd * Math::sin(static_cast<sdouble>(bucket + region) * 1.1_sd);

   return(Math::round(WEIGHTS[region - 1_si] * SCALES[period] * swell));
}

sdouble SalesFigures::target(sint region, sint period) {
   const sdouble weight = region == 0_si ? 3.7_sd : WEIGHTS[region - 1_si];

   (void)bucketCount(period);
   return(Math::round(weight * SCALES[period] * 1.1_sd));
}

Array<sdouble> SalesFigures::categoryShares(sint region) {
   // Books, games, music, toys: a different leader in each region.
   const Array<Array<sdouble> > shares = Array<Array<sdouble> >::of(Array<sdouble>::of(31.0_sd, 27.0_sd, 18.0_sd,
                                                                                       24.0_sd),
                                                                    Array<sdouble>::of(40.0_sd, 22.0_sd, 15.0_sd,
                                                                                       23.0_sd),
                                                                    Array<sdouble>::of(25.0_sd, 35.0_sd, 20.0_sd,
                                                                                       20.0_sd),
                                                                    Array<sdouble>::of(28.0_sd, 24.0_sd, 26.0_sd,
                                                                                       22.0_sd),
                                                                    Array<sdouble>::of(30.0_sd, 26.0_sd, 12.0_sd,
                                                                                       32.0_sd));

   return(shares[region]);
}

sdouble SalesFigures::conversion(sint region, sint period) {
   return(2.4_sd + 0.7_sd * static_cast<sdouble>(region) + 0.4_sd * static_cast<sdouble>(period));
}
} // namespace com::example::uimarkup::dashboard
