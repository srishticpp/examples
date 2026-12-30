// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/IconSizes.hpp"

#include "com/srishticpp/lang/DynamicArray.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::lang;

Array<sdouble> IconSizes::all() {
   return(Array<sdouble>::of(12.0_sd, 16.0_sd, 20.0_sd, 24.0_sd, 32.0_sd, 48.0_sd, 64.0_sd));
}

Array<String> IconSizes::labels() {
   const Array<sdouble> sizes = all();
   DynamicArray<String> labels(sizes.length());

   for (sint i = 0_si; i < sizes.length(); ++i) {
      labels.add(String::format("{:.0f} px"_s, sizes[i]));
   }
   return(labels.releaseAsArray());
}
} // namespace com::example::iconplayground
