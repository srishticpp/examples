// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: PlaygroundWindow.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The markup playground's view.
 */
#include "com/example/uimarkup/loader/PlaygroundWindow.hpp"

#include "com/example/uimarkup/loader/PlaygroundController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::uimarkup::loader {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::geometry::Rectangle;

Size PlaygroundWindow::minimumSize() {
   return(Size(560.0_sd, 540.0_sd));
}

void PlaygroundWindow::open(const LoadedUi& loaded) {
   loaded.show();
   Window          window  = loaded.window();
   const Rectangle opened  = window.bounds();
   const Size      minimum = minimumSize();

   window.setMinimumSize(Size(Math::min(minimum.width(), opened.width()), Math::min(minimum.height(),
                                                                                    opened.height())));
}

String PlaygroundWindow::document() {
   return("<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
          "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
          "               xmlns:app=\"cpp:com::example::uimarkup::loader\"\n"
          "               s:controller=\"app:PlaygroundController\"\n"
          "               title=\"Markup playground\" subtitle=\"Loaded from markup\">\n"
          "   <SrishtiWindow.strip>\n"
          "      <Button text=\"Sync\" commandId=\"strip.sync\" onAction=\"#areaPressed\"/>\n"
          "      <Button text=\"Settings\" commandId=\"strip.settings\" onAction=\"#areaPressed\"/>\n"
          "   </SrishtiWindow.strip>\n"
          "   <SrishtiWindow.rail>\n"
          "      <Button text=\"Home\" commandId=\"rail.home\" onAction=\"#areaPressed\"/>\n"
          "   </SrishtiWindow.rail>\n"
          "   <Column>\n"
          "    <Column spacing=\"12\" Column.margin=\"16 20\">\n"
          "      <Label text=\"Buttons wired from markup\" heading=\"true\"/>\n"
          "      <Row spacing=\"8\">\n"
          "         <Button text=\"Save\" primary=\"true\" onAction=\"#save\"/>\n"
          "         <Button commandId=\"dialog.cancel\" onAction=\"#cancelled\">Cancel</Button>\n"
          "         <Button s:id=\"optional\" text=\"Optional\" onAction=\"#optionalPressed\"/>\n"
          "         <Button text=\"Toggle Optional\" onAction=\"#toggle\"/>\n"
          "         <Button text=\"Reset\" onAction=\"#reset\"/>\n"
          "      </Row>\n"
          "      <Row spacing=\"8\">\n"
          "         <Button text=\"Fire Optional from code\" onAction=\"#fireOptional\"/>\n"
          "         <Button text=\"Press Optional for accessibility\" onAction=\"#pressOptionalAccessibly\"/>\n"
          "      </Row>\n"
          "      <Label text=\"Inside a disabled row: never calls its handler\" secondary=\"true\"/>\n"
          "      <Row spacing=\"8\" enabled=\"false\">\n"
          "         <Button text=\"Contained\" onAction=\"#save\"/>\n"
          "      </Row>\n"
          "      <Label text=\"Event log\" heading=\"true\"/>\n"
          "      <Column s:id=\"log\" spacing=\"4\"/>\n"
          "    </Column>\n"
          "   </Column>\n"
          "   <SrishtiWindow.status><Label text=\"Ready\"/></SrishtiWindow.status>\n"
          "   <SrishtiWindow.trailingStatus><Label text=\"UTF-8\"/></SrishtiWindow.trailingStatus>\n"
          "</SrishtiWindow>\n"_s);
}
} // namespace com::example::uimarkup::loader
