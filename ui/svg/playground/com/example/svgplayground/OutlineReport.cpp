// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/OutlineReport.hpp"

#include "com/example/svgplayground/Counts.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

namespace com::example::svgplayground {
using namespace com::srishticpp::lang;

namespace {
/// "1 mask", "2 masks": the count, and the word in the number it takes.
String counted(sint value, const String& one, const String& many) {
   return(String::format("{} {}"_s, value, value == 1_si ? one : many));
}

void write(const SvgElement& element, sint depth, StringBuilder& text) {
   if (depth > 0_si) {
      text.append("\n"_s);
   }
   for (sint i = 0_si; i < depth; ++i) {
      text.append("  "_s);
   }
   text.append(element.name());
   if (!element.id().isEmpty()) {
      text.append(" #"_s).append(element.id());
   }
   if (element.isSkipped()) {
      text.append("  (skipped)"_s);
   }
   const Array<SvgElement> children = element.children();

   for (sint i = 0_si; i < children.length(); ++i) {
      write(children[i], depth + 1_si, text);
   }
}
} // namespace

String OutlineReport::summary(SvgElement root) {
   if (root.isNull()) {
      return("No elements"_s);
   }
   const Counts counts = Counts::of(root);

   // What was skipped first, since it is what a document most needs to say;
   // then each kind it holds, the ones it holds none of left out.
   StringBuilder text;

   text.append(counted(counts.elements(), "element"_s, "elements"_s));
   text.append(counts.skipped() == 0_si ? ", nothing skipped"_s : String::format(", {} skipped"_s, counts.skipped()));
   DynamicArray<String> kinds(6_si);

   if (counts.gradients() > 0_si) {
      kinds.add(counted(counts.gradients(), "gradient"_s, "gradients"_s));
   }
   if (counts.clips() > 0_si) {
      kinds.add(counted(counts.clips(), "clip path"_s, "clip paths"_s));
   }
   if (counts.masks() > 0_si) {
      kinds.add(counted(counts.masks(), "mask"_s, "masks"_s));
   }
   if (counts.symbols() > 0_si) {
      kinds.add(String::format("{} used {}\u00d7"_s, counted(counts.symbols(), "symbol"_s, "symbols"_s),
                               counts.uses()));
   }
   if (counts.texts() > 0_si) {
      kinds.add(counted(counts.texts(), "text"_s, "texts"_s));
   }
   for (sint i = 0_si; i < kinds.size(); ++i) {
      text.append(i == 0_si ? ": "_s : ", "_s).append(kinds[i]);
   }
   return(text.toString());
}

String OutlineReport::tree(SvgElement root) {
   if (root.isNull()) {
      return(String::EMPTY);
   }
   StringBuilder text;

   write(root, 0_si, text);
   return(text.toString());
}
} // namespace com::example::svgplayground
