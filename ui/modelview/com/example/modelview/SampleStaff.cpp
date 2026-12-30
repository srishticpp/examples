// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/SampleStaff.hpp"

#include "com/srishticpp/ui/svg/SvgDocument.hpp"

namespace com::example::modelview {
using com::srishticpp::ui::icon::Icon;
using com::srishticpp::ui::svg::SvgDocument;

Array<Array<String> > SampleStaff::rows() {
   return(Array<Array<String> >::of(
             Array<String>::of("Ada Lovelace"_s, "Platform"_s, "Engineer"_s, "80"_s, "yes"_s),
             Array<String>::of("Grace Hopper"_s, "Platform"_s, "Lead"_s, "95"_s, "yes"_s),
             Array<String>::of("Alan Turing"_s, "Platform"_s, "Researcher"_s, "60"_s, "no"_s),
             Array<String>::of("Katherine Johnson"_s, "Platform"_s, "Analyst"_s, "70"_s, "yes"_s),
             Array<String>::of("Dieter Rams"_s, "Design"_s, "Lead"_s, "90"_s, "yes"_s),
             Array<String>::of("Susan Kare"_s, "Design"_s, "Icon designer"_s, "75"_s, "no"_s),
             Array<String>::of("Massimo Vignelli"_s, "Design"_s, "Typographer"_s, "40"_s, "yes"_s),
             Array<String>::of("Paula Scher"_s, "Design"_s, "Art director"_s, "55"_s, "no"_s),
             Array<String>::of("Margaret Hamilton"_s, "Support"_s, "Lead"_s, "85"_s, "yes"_s),
             Array<String>::of("Radia Perlman"_s, "Support"_s, "Network engineer"_s, "65"_s, "no"_s),
             Array<String>::of("Barbara Liskov"_s, "Support"_s, "Engineer"_s, "50"_s, "yes"_s),
             Array<String>::of("Frances Allen"_s, "Support"_s, "Engineer"_s, "35"_s, "no"_s)));
}

Array<String> SampleStaff::teams() {
   return(Array<String>::of("Design"_s, "Platform"_s, "Support"_s));
}

String SampleStaff::teamOf(const String& name) {
   for (const Array<String>& row : rows()) {
      if (row[0_si].equals(name)) {
         return(row[1_si]);
      }
   }
   return(String::EMPTY);
}

String SampleStaff::roleOf(const String& name) {
   for (const Array<String>& row : rows()) {
      if (row[0_si].equals(name)) {
         return(row[2_si]);
      }
   }
   return(String::EMPTY);
}

Icon SampleStaff::teamIcon() {
   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\" fill=\"none\" "
                      "stroke=\"currentColor\" stroke-width=\"1.3\" stroke-linejoin=\"round\">"
                      "<path d=\"M1.5 4.5v8h13v-6.5h-6.5l-1.5-1.5z\"/></svg>"_s)));
}

Icon SampleStaff::personIcon(const String& team) {
   // The figure the same for everyone; the mark beside it says which team: a dot, a square or a triangle, so
   // the teams read apart without colour.
   const String mark = team.equals("Design"_s) ? "<circle cx=\"13\" cy=\"3\" r=\"2\" fill=\"currentColor\"/>"_s :
                       team.equals("Platform"_s) ?
                       "<rect x=\"11\" y=\"1\" width=\"4\" height=\"4\" fill=\"currentColor\"/>"_s :
                       "<path d=\"M13 1l2 4h-4z\" fill=\"currentColor\"/>"_s;

   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\" fill=\"none\" "
                      "stroke=\"currentColor\" stroke-width=\"1.3\">"
                      "<circle cx=\"7\" cy=\"5\" r=\"2.6\"/><path d=\"M2 14.5c0-3 2.2-4.8 5-4.8s5 1.8 5 4.8\"/>"_s +
                      mark + "</svg>"_s)));
}
} // namespace com::example::modelview
