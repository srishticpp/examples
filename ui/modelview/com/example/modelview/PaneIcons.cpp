// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/PaneIcons.hpp"

#include "com/srishticpp/ui/svg/SvgDocument.hpp"

namespace com::example::modelview {
using com::srishticpp::lang::String;
using com::srishticpp::ui::icon::Icon;
using com::srishticpp::ui::svg::SvgDocument;

Icon PaneIcons::list() {
   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\">"
                      "<g fill=\"#4fa3f7\">"
                      "<circle cx=\"2.5\" cy=\"3.5\" r=\"1.3\"/><circle cx=\"2.5\" cy=\"8\" r=\"1.3\"/>"
                      "<circle cx=\"2.5\" cy=\"12.5\" r=\"1.3\"/></g>"
                      "<g stroke=\"#4fa3f7\" stroke-width=\"1.4\" stroke-linecap=\"round\">"
                      "<path d=\"M6 3.5h8.5M6 8h8.5M6 12.5h6\"/></g></svg>"_s)));
}

Icon PaneIcons::table() {
   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\">"
                      "<rect x=\"1.5\" y=\"2.5\" width=\"13\" height=\"11\" rx=\"1.5\" fill=\"#3fb27f\" "
                      "fill-opacity=\"0.18\" stroke=\"#3fb27f\" stroke-width=\"1.2\"/>"
                      "<rect x=\"1.5\" y=\"2.5\" width=\"13\" height=\"3\" rx=\"1.5\" fill=\"#3fb27f\"/>"
                      "<path d=\"M1.5 9.5h13M6 5.5v8M10.5 5.5v8\" stroke=\"#3fb27f\" stroke-width=\"1.1\"/>"
                      "</svg>"_s)));
}

Icon PaneIcons::tree() {
   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\">"
                      "<path d=\"M4 4.5v7.5h4M4 7.5h4\" fill=\"none\" stroke=\"#e8a33d\" stroke-width=\"1.3\" "
                      "stroke-linejoin=\"round\"/>"
                      "<rect x=\"1.5\" y=\"1.5\" width=\"5\" height=\"3.5\" rx=\"1\" fill=\"#e8a33d\"/>"
                      "<rect x=\"8.5\" y=\"6\" width=\"6\" height=\"3\" rx=\"1\" fill=\"#e8a33d\" "
                      "fill-opacity=\"0.75\"/>"
                      "<rect x=\"8.5\" y=\"10.5\" width=\"6\" height=\"3\" rx=\"1\" fill=\"#e8a33d\" "
                      "fill-opacity=\"0.75\"/>"
                      "</svg>"_s)));
}

Icon PaneIcons::columns() {
   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\">"
                      "<rect x=\"1.5\" y=\"2\" width=\"13\" height=\"3\" rx=\"1\" fill=\"#9b7bf0\"/>"
                      "<path d=\"M3 6.5v5.5h2.5M3 8.5h2.5\" fill=\"none\" stroke=\"#9b7bf0\" stroke-width=\"1.2\"/>"
                      "<g stroke=\"#9b7bf0\" stroke-width=\"1.4\" stroke-linecap=\"round\">"
                      "<path d=\"M7.5 8.5h2M11.5 8.5h3M7.5 12h2M11.5 12h3\"/></g></svg>"_s)));
}

Icon PaneIcons::form() {
   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\">"
                      "<g stroke=\"#e0668a\" stroke-width=\"1.4\" stroke-linecap=\"round\">"
                      "<path d=\"M1.5 4.5h3M1.5 11h3\"/></g>"
                      "<rect x=\"6\" y=\"2.5\" width=\"8.5\" height=\"4\" rx=\"1\" fill=\"#e0668a\" "
                      "fill-opacity=\"0.2\" stroke=\"#e0668a\" stroke-width=\"1.1\"/>"
                      "<rect x=\"6\" y=\"9\" width=\"8.5\" height=\"4\" rx=\"1\" fill=\"#e0668a\" "
                      "fill-opacity=\"0.2\" stroke=\"#e0668a\" stroke-width=\"1.1\"/></svg>"_s)));
}

Icon PaneIcons::proxies() {
   return(Icon::of(SvgDocument::parse(
                      "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 16 16\">"
                      "<rect x=\"1.5\" y=\"2\" width=\"6\" height=\"7\" rx=\"1\" fill=\"#2bb5b0\" "
                      "fill-opacity=\"0.25\" stroke=\"#2bb5b0\" stroke-width=\"1.1\"/>"
                      "<rect x=\"8.5\" y=\"7\" width=\"6\" height=\"7\" rx=\"1\" fill=\"#2bb5b0\"/>"
                      "<path d=\"M9 3.5h3.5v2M12.5 3.5l-2 0\" fill=\"none\" stroke=\"#2bb5b0\" "
                      "stroke-width=\"1.2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"/></svg>"_s)));
}
} // namespace com::example::modelview
