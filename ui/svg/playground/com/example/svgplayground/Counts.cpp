/*
 * What one walk of an SVG document's outline counts, for the SVG Playground's summary.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/svgplayground/Counts.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::svgplayground {
struct Counts::Data {
   sint dElements  = 0_si;
   sint dGradients = 0_si;
   sint dClips     = 0_si;
   sint dMasks     = 0_si;
   sint dSymbols   = 0_si;
   sint dUses      = 0_si;
   sint dTexts     = 0_si;
   sint dSkipped   = 0_si;
};

Counts::Counts() : mData(SafePointer<Data>::create()) {
}

Counts::~Counts() = default;

Counts Counts::of(const SvgElement& root) {
   Counts counts;

   count(root, counts.mData.get());
   return(counts);
}

sint Counts::elements() const {
   return(mData->dElements);
}

sint Counts::gradients() const {
   return(mData->dGradients);
}

sint Counts::clips() const {
   return(mData->dClips);
}

sint Counts::masks() const {
   return(mData->dMasks);
}

sint Counts::symbols() const {
   return(mData->dSymbols);
}

sint Counts::uses() const {
   return(mData->dUses);
}

sint Counts::texts() const {
   return(mData->dTexts);
}

sint Counts::skipped() const {
   return(mData->dSkipped);
}

void Counts::count(const SvgElement& element, Data& data) {
   const Array<SvgElement> children = element.children();

   for (sint i = 0_si; i < children.length(); ++i) {
      const SvgElement child = children[i];
      const String     name  = child.name();

      ++data.dElements;
      if (child.isSkipped()) {
         ++data.dSkipped;
      } else if (name.equals("linearGradient"_s) || name.equals("radialGradient"_s)) {
         ++data.dGradients;
      } else if (name.equals("clipPath"_s)) {
         ++data.dClips;
      } else if (name.equals("mask"_s)) {
         ++data.dMasks;
      } else if (name.equals("symbol"_s)) {
         ++data.dSymbols;
      } else if (name.equals("use"_s)) {
         ++data.dUses;
      } else if (name.equals("text"_s)) {
         ++data.dTexts;
      }
      count(child, data);
   }
}
} // namespace com::example::svgplayground
