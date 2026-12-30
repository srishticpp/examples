// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: BindingsWindow.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The bindings playground's view.
 */
#include "com/example/uimarkup/bindings/BindingsWindow.hpp"

#include "com/example/uimarkup/bindings/BindingsController.hpp"
#include "com/example/uimarkup/bindings/Customer.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/markup/MarkupBindings.hpp"

namespace com::example::uimarkup::bindings {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::markup::MarkupBindings;

void BindingsWindow::registerTypes() {
   static const sbool registered = []() {
                                      MarkupBindings::registerModel<Customer>();
                                      MarkupBindings::registerConverter<sdouble, String>(
                                         "percent"_s, Function<String(sdouble)>([](sdouble volume) {
            return(String::format("Volume {:.0f}%"_s, volume * 100.0_sd));
         }));
                                      MarkupBindings::registerConverter<String, String>(
                                         "greeting"_s, Function<String(String)>([](String name) {
            return(name.isEmpty() ? "Nobody to greet"_s : String::format("Hello, {}"_s, name));
         }));
                                      return(true);
                                   }();

   (void)registered;
}

Size BindingsWindow::openingSize() {
   return(Size(800.0_sd, 660.0_sd));
}

Size BindingsWindow::minimumSize() {
   return(Size(760.0_sd, 640.0_sd));
}

void BindingsWindow::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();
   const Size minimum = minimumSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
   Window          window = loaded.window();
   const Rectangle opened = window.bounds();

   window.setMinimumSize(Size(Math::min(minimum.width(), opened.width()), Math::min(minimum.height(),
                                                                                    opened.height())));
}

// The controls column keeps its width while the log fills: the log column grows and gives up width first, its long
// lines elided, and the controls column, shrinking by a weight a hundredth of the log's, gives only once the log column
// has no width left, so nothing runs past the window's edge. A name typed wider than the controls column widens it and
// narrows the log column and its buttons, which have no scroll view to fall back on until markup has one.
String BindingsWindow::document() {
   return("<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
          "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
          "               xmlns:app=\"cpp:com::example::uimarkup::bindings\"\n"
          "               s:controller=\"app:BindingsController\"\n"
          "               title=\"Markup bindings\" subtitle=\"$${...} attributes\">\n"
          "   <Row spacing=\"24\">\n"
          "    <Column spacing=\"10\" Row.margin=\"16 0 16 20\" Row.shrink=\"0.01\">\n"
          "      <Label text=\"Name: two-way field, one-way labels\" heading=\"true\"/>\n"
          "      <TextField s:id=\"nameField\" placeholder=\"Name\" text=\"${name, twoWay}\"/>\n"
          "      <Label s:id=\"nameLabel\" text=\"${name}\"/>\n"
          "      <Label s:id=\"greeting\" text=\"${name, converter=greeting}\"/>\n"
          "      <Label text=\"Volume: two-way slider, a converted label\" heading=\"true\"/>\n"
          "      <Slider s:id=\"volume\" minimum=\"0\" maximum=\"1\" step=\"0.05\" value=\"${volume, twoWay}\"/>\n"
          "      <Label s:id=\"volumeLabel\" text=\"${volume, converter=percent}\"/>\n"
          "      <Label text=\"Flags: enabled and visible follow check boxes\" heading=\"true\"/>\n"
          "      <Row spacing=\"12\">\n"
          "         <CheckBox s:id=\"canSave\" text=\"Can save\" selected=\"${canSave, twoWay}\"/>\n"
          "         <Button s:id=\"save\" text=\"Save\" primary=\"true\" enabled=\"${canSave}\""
          " onAction=\"#save\"/>\n"
          "         <CheckBox s:id=\"showDetails\" text=\"Show details\" selected=\"${showDetails, twoWay}\"/>\n"
          "      </Row>\n"
          "      <Label s:id=\"details\" secondary=\"true\" visible=\"${showDetails}\""
          " text=\"Details: shown while Show details is ticked\"/>\n"
          "      <Label text=\"Path: ${customer.name} follows the customer held now\" heading=\"true\"/>\n"
          "      <Row spacing=\"8\">\n"
          "         <TextField s:id=\"customerField\" placeholder=\"No customer\""
          " text=\"${customer.name, twoWay}\"/>\n"
          "         <Label s:id=\"customerLabel\" text=\"${customer.name}\"/>\n"
          "      </Row>\n"
          "      <Row spacing=\"8\">\n"
          "         <Button text=\"Customer A\" onAction=\"#chooseFirstCustomer\"/>\n"
          "         <Button text=\"Customer B\" onAction=\"#chooseSecondCustomer\"/>\n"
          "         <Button text=\"No customer\" onAction=\"#chooseNoCustomer\"/>\n"
          "      </Row>\n"
          "      <Label text=\"Read-only source, bound one way\" heading=\"true\"/>\n"
          "      <TextField s:id=\"status\" text=\"${status}\"/>\n"
          "    </Column>\n"
          "    <Column spacing=\"8\" Row.margin=\"16 20 16 0\" Row.grow=\"1\">\n"
          "      <Label text=\"From code\" heading=\"true\"/>\n"
          "      <Row spacing=\"8\">\n"
          "         <Button text=\"Name from code\" onAction=\"#nameFromCode\"/>\n"
          "         <Button text=\"Volume from code\" onAction=\"#volumeFromCode\"/>\n"
          "      </Row>\n"
          "      <Row spacing=\"8\">\n"
          "         <Button text=\"Write the bound label\" onAction=\"#writeBoundLabel\"/>\n"
          "         <Button text=\"Reset\" onAction=\"#reset\"/>\n"
          "      </Row>\n"
          "      <Row spacing=\"8\">\n"
          "         <Button text=\"Take out the name label\" onAction=\"#takeOutNameLabel\"/>\n"
          "         <Button text=\"Put it back\" onAction=\"#putBackNameLabel\"/>\n"
          "      </Row>\n"
          "      <Label text=\"Event log\" heading=\"true\"/>\n"
          "      <Column s:id=\"log\" spacing=\"4\"/>\n"
          "    </Column>\n"
          "   </Row>\n"
          "   <SrishtiWindow.status><Label text=\"${name, converter=greeting}\"/></SrishtiWindow.status>\n"
          "</SrishtiWindow>\n"_s);
}
} // namespace com::example::uimarkup::bindings
