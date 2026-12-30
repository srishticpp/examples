// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ContainersPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's containers pages: documents, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/ContainersPage.hpp"
#include "com/example/ui/declarative/ContainersController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

Size ContainersPage::openingSize() {
   return(Size(1280.0_sd, 680.0_sd));
}

Size ContainersPage::minimumSize() {
   return(Size(1200.0_sd, 560.0_sd));
}

void ContainersPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
   Window          window  = loaded.window();
   const Rectangle opened  = window.bounds();
   const Size      minimum = minimumSize();

   window.setMinimumSize(Size(Math::min(minimum.width(), opened.width()), Math::min(minimum.height(),
                                                                                    opened.height())));
}

String ContainersPage::frame(const String& subtitle, const String& matrix, const String& below) {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\"\n"
      "               s:controller=\"app:ContainersController\"\n"
      "               title=\"Declarative playground\" subtitle=\""_s + subtitle + "\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"10\" Column.margin=\"12 16\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Change values from code\" onAction=\"#changeValues\"/>\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable matrix\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" spacing=\"10\">\n"
      "         <Grid rowSpacing=\"8\" columnSpacing=\"10\">\n"_s + header() + matrix +
      "         </Grid>\n"_s + below +
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String ContainersPage::header() {
   return(
      "            <Label text=\"Container\" heading=\"true\" Grid.row=\"0\" Grid.column=\"0\"/>\n"
      "            <Label text=\"As made\" heading=\"true\" Grid.row=\"0\" Grid.column=\"1\"/>\n"
      "            <Label text=\"Bound both ways\" heading=\"true\" Grid.row=\"0\" Grid.column=\"2\"/>\n"
      "            <Label text=\"Disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"3\"/>\n"
      "            <Label text=\"Bound one way\" heading=\"true\" Grid.row=\"0\" Grid.column=\"4\"/>\n"
      "            <Label text=\"Styled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"5\"/>\n"
      "            <Label text=\"Styled, disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"6\"/>\n"_s);
}

String ContainersPage::document() {
   return(frame("Batch 5: split views, panels, accordions, group boxes"_s,
                "            <Label text=\"Split view\" Grid.row=\"1\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <SplitView dividerSize=\"6\" onAction=\"#acted\" Grid.row=\"1\" Grid.column=\"1\"><Label "
                "text=\"Left\"/><Label text=\"Right\"/></SplitView>\n"
                "            <SplitView dividerSize=\"6\" state=\"${layout, twoWay}\" onAction=\"#acted\" "
                "Grid.row=\"1\" Grid.column=\"2\"><Label text=\"Left\"/><Label text=\"Right\"/></SplitView>\n"
                "            <SplitView dividerSize=\"6\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"3\"><Label "
                "text=\"Left\"/><Label text=\"Right\"/></SplitView>\n"
                "            <SplitView dividerSize=\"6\" state=\"${layout}\" Grid.row=\"1\" Grid.column=\"4\"><Label "
                "text=\"Left\"/><Label text=\"Right\"/></SplitView>\n"
                "            <SplitView dividerSize=\"6\" styleClass=\"demo\" onAction=\"#acted\" Grid.row=\"1\" "
                "Grid.column=\"5\"><Label text=\"Wide\" SplitView.weight=\"2\"/><Label text=\"Folded\" "
                "SplitView.collapsed=\"true\"/></SplitView>\n"
                "            <SplitView dividerSize=\"6\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"1\" "
                "Grid.column=\"6\"><Label text=\"Left\"/><Label text=\"Right\"/></SplitView>\n"
                "            <Label text=\"Expansion\" Grid.row=\"2\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <ExpansionPanel title=\"Details\" onAction=\"#acted\" Grid.row=\"2\" "
                "Grid.column=\"1\"><Label text=\"Content\"/></ExpansionPanel>\n"
                "            <ExpansionPanel title=\"Details\" expanded=\"${panelOpen, twoWay}\" onAction=\"#acted\" "
                "Grid.row=\"2\" Grid.column=\"2\"><Label text=\"Content\"/></ExpansionPanel>\n"
                "            <ExpansionPanel title=\"Details\" expanded=\"true\" enabled=\"false\" Grid.row=\"2\" "
                "Grid.column=\"3\"><Label text=\"Content\"/></ExpansionPanel>\n"
                "            <ExpansionPanel title=\"${panelTitle}\" expanded=\"${panelOpen}\" Grid.row=\"2\" "
                "Grid.column=\"4\"><Label text=\"Content\"/></ExpansionPanel>\n"
                "            <ExpansionPanel title=\"Details\" trailingText=\"3\" styleClass=\"demo\" "
                "onAction=\"#acted\" Grid.row=\"2\" Grid.column=\"5\"><Label text=\"Content\"/></ExpansionPanel>\n"
                "            <ExpansionPanel title=\"Details\" expanded=\"true\" styleClass=\"demo\" enabled=\"false\" "
                "Grid.row=\"2\" Grid.column=\"6\"><Label text=\"Content\"/></ExpansionPanel>\n"
                "            <Label text=\"Accordion\" Grid.row=\"3\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Accordion onValueChanged=\"#valueChanged\" Grid.row=\"3\" "
                "Grid.column=\"1\"><Accordion.panels><ExpansionPanel title=\"One\"><Label "
                "text=\"First\"/></ExpansionPanel><ExpansionPanel title=\"Two\"><Label "
                "text=\"Second\"/></ExpansionPanel></Accordion.panels></Accordion>\n"
                "            <Accordion expandedIndex=\"${section, twoWay}\" onValueChanged=\"#valueChanged\" "
                "Grid.row=\"3\" Grid.column=\"2\"><Accordion.panels><ExpansionPanel title=\"One\"><Label "
                "text=\"First\"/></ExpansionPanel><ExpansionPanel title=\"Two\"><Label "
                "text=\"Second\"/></ExpansionPanel></Accordion.panels></Accordion>\n"
                "            <Accordion enabled=\"false\" Grid.row=\"3\" "
                "Grid.column=\"3\"><Accordion.panels><ExpansionPanel title=\"One\" expanded=\"true\"><Label "
                "text=\"First\"/></ExpansionPanel><ExpansionPanel title=\"Two\"><Label "
                "text=\"Second\"/></ExpansionPanel></Accordion.panels></Accordion>\n"
                "            <Accordion expandedIndex=\"${section}\" Grid.row=\"3\" "
                "Grid.column=\"4\"><Accordion.panels><ExpansionPanel title=\"One\"><Label "
                "text=\"First\"/></ExpansionPanel><ExpansionPanel title=\"Two\"><Label "
                "text=\"Second\"/></ExpansionPanel></Accordion.panels></Accordion>\n"
                "            <Accordion collapsible=\"false\" onValueChanged=\"#valueChanged\" Grid.row=\"3\" "
                "Grid.column=\"5\"><Accordion.panels><ExpansionPanel title=\"One\" styleClass=\"demo\"><Label "
                "text=\"First\"/></ExpansionPanel><ExpansionPanel title=\"Two\" styleClass=\"demo\"><Label "
                "text=\"Second\"/></ExpansionPanel></Accordion.panels></Accordion>\n"
                "            <Accordion enabled=\"false\" Grid.row=\"3\" "
                "Grid.column=\"6\"><Accordion.panels><ExpansionPanel title=\"One\" styleClass=\"demo\" "
                "expanded=\"true\"><Label text=\"First\"/></ExpansionPanel><ExpansionPanel title=\"Two\" "
                "styleClass=\"demo\"><Label text=\"Second\"/></ExpansionPanel></Accordion.panels></Accordion>\n"
                "            <Label text=\"Group box\" Grid.row=\"4\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <GroupBox title=\"Proxy\" checkable=\"true\" Grid.row=\"4\" Grid.column=\"1\"><Label "
                "text=\"proxy:8080\"/></GroupBox>\n"
                "            <GroupBox title=\"Proxy\" checkable=\"true\" checked=\"${useProxy, twoWay}\" "
                "Grid.row=\"4\" Grid.column=\"2\"><Label text=\"proxy:8080\"/></GroupBox>\n"
                "            <GroupBox title=\"Proxy\" enabled=\"false\" Grid.row=\"4\" Grid.column=\"3\"><Label "
                "text=\"proxy:8080\"/></GroupBox>\n"
                "            <GroupBox title=\"${groupTitle}\" checkable=\"true\" checked=\"${useProxy}\" "
                "Grid.row=\"4\" Grid.column=\"4\"><Label text=\"proxy:8080\"/></GroupBox>\n"
                "            <GroupBox title=\"Proxy\" styleClass=\"demo\" Grid.row=\"4\" Grid.column=\"5\"><Label "
                "text=\"proxy:8080\"/></GroupBox>\n"
                "            <GroupBox title=\"Proxy\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"4\" "
                "Grid.column=\"6\"><Label text=\"proxy:8080\"/></GroupBox>\n"_s, String::EMPTY));
}

String ContainersPage::surfacesDocument() {
   return(frame("Batch 5: cards, drawers, scroll views, scopes, status bars, handles"_s,
                "            <Label text=\"Card\" Grid.row=\"1\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Card title=\"Source\" Grid.row=\"1\" Grid.column=\"1\"><Label text=\"Body\"/></Card>\n"
                "            <Card title=\"Source\" badge=\"1\" Grid.row=\"1\" Grid.column=\"2\"><Label "
                "text=\"Body\"/><Card.headerActions><Button text=\"Edit\" "
                "onAction=\"#acted\"/></Card.headerActions></Card>\n"
                "            <Card title=\"Source\" badge=\"2\" enabled=\"false\" Grid.row=\"1\" "
                "Grid.column=\"3\"><Label text=\"Body\"/></Card>\n"
                "            <Card title=\"${cardTitle}\" clipContent=\"true\" contentPadding=\"4\" "
                "Grid.row=\"1\" Grid.column=\"4\"><Label text=\"Body\"/></Card>\n"
                "            <Card title=\"Source\" badge=\"3\" styleClass=\"demo\" Grid.row=\"1\" "
                "Grid.column=\"5\"><Label text=\"Body\"/></Card>\n"
                "            <Card title=\"Source\" badge=\"4\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"1\" "
                "Grid.column=\"6\"><Label text=\"Body\"/></Card>\n"
                "            <Label text=\"Drawer\" Grid.row=\"2\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Drawer mode=\"INLINE\" panelWidth=\"70\" onAction=\"#acted\" Grid.row=\"2\" "
                "Grid.column=\"1\"><Label text=\"Page\"/><Drawer.panel><Label text=\"Nav\"/></Drawer.panel></Drawer>\n"
                "            <Drawer mode=\"INLINE\" panelWidth=\"70\" open=\"${drawerOpen, twoWay}\" "
                "onAction=\"#acted\" Grid.row=\"2\" Grid.column=\"2\"><Label text=\"Page\"/><Drawer.panel><Label "
                "text=\"Nav\"/></Drawer.panel></Drawer>\n"
                "            <Drawer mode=\"INLINE\" panelWidth=\"70\" open=\"true\" enabled=\"false\" Grid.row=\"2\" "
                "Grid.column=\"3\"><Label text=\"Page\"/><Drawer.panel><Label text=\"Nav\"/></Drawer.panel></Drawer>\n"
                "            <Drawer mode=\"INLINE\" panelWidth=\"70\" open=\"${drawerOpen}\" Grid.row=\"2\" "
                "Grid.column=\"4\"><Label text=\"Page\"/><Drawer.panel><Label text=\"Nav\"/></Drawer.panel></Drawer>\n"
                "            <Drawer mode=\"INLINE\" edge=\"END\" panelWidth=\"70\" open=\"true\" styleClass=\"demo\" "
                "onAction=\"#acted\" Grid.row=\"2\" Grid.column=\"5\"><Label text=\"Page\"/><Drawer.panel><Label "
                "text=\"Nav\"/></Drawer.panel></Drawer>\n"
                "            <Drawer mode=\"INLINE\" panelWidth=\"70\" open=\"true\" styleClass=\"demo\" "
                "enabled=\"false\" Grid.row=\"2\" Grid.column=\"6\"><Label text=\"Page\"/><Drawer.panel><Label "
                "text=\"Nav\"/></Drawer.panel></Drawer>\n"
                "            <Label text=\"Scroll view\" Grid.row=\"3\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <ScrollView Grid.row=\"3\" Grid.column=\"1\"><Label text=\"Scrolled "
                "content\"/></ScrollView>\n"
                "            <ScrollView verticalPolicy=\"ALWAYS\" Grid.row=\"3\" Grid.column=\"2\"><Label text=\"Bar "
                "always\"/></ScrollView>\n"
                "            <ScrollView enabled=\"false\" Grid.row=\"3\" Grid.column=\"3\"><Label "
                "text=\"Disabled\"/></ScrollView>\n"
                "            <ScrollView horizontalPolicy=\"NEVER\" verticalPolicy=\"HIDDEN\" Grid.row=\"3\" "
                "Grid.column=\"4\"><Label text=\"No bars\"/></ScrollView>\n"
                "            <ScrollView verticalPolicy=\"ALWAYS\" styleClass=\"demo\" Grid.row=\"3\" "
                "Grid.column=\"5\"><Label text=\"Styled\"/></ScrollView>\n"
                "            <ScrollView verticalPolicy=\"ALWAYS\" styleClass=\"demo\" enabled=\"false\" "
                "Grid.row=\"3\" Grid.column=\"6\"><Label text=\"Styled\"/></ScrollView>\n"
                "            <Label text=\"Selection scope\" Grid.row=\"4\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <SelectionScope Grid.row=\"4\" Grid.column=\"1\"><Column><Label selectable=\"true\" "
                "text=\"First\"/><Label selectable=\"true\" text=\"Second\"/></Column></SelectionScope>\n"
                "            <SelectionScope Grid.row=\"4\" Grid.column=\"2\"><Column><Label selectable=\"true\" "
                "text=\"Select across\"/><Label selectable=\"true\" text=\"both lines\"/></Column></SelectionScope>\n"
                "            <SelectionScope enabled=\"false\" Grid.row=\"4\" Grid.column=\"3\"><Column><Label "
                "selectable=\"true\" text=\"First\"/><Label selectable=\"true\" "
                "text=\"Second\"/></Column></SelectionScope>\n"
                "            <SelectionScope Grid.row=\"4\" Grid.column=\"4\"><Label text=\"No text "
                "views\"/></SelectionScope>\n"
                "            <SelectionScope styleClass=\"demo\" Grid.row=\"4\" Grid.column=\"5\"><Column><Label "
                "selectable=\"true\" text=\"First\"/><Label selectable=\"true\" "
                "text=\"Second\"/></Column></SelectionScope>\n"
                "            <SelectionScope styleClass=\"demo\" enabled=\"false\" Grid.row=\"4\" "
                "Grid.column=\"6\"><Column><Label selectable=\"true\" text=\"First\"/><Label selectable=\"true\" "
                "text=\"Second\"/></Column></SelectionScope>\n"
                "            <Label text=\"Status bar\" Grid.row=\"5\" Grid.column=\"0\" "
                "Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <StatusBar Grid.row=\"5\" Grid.column=\"1\"><Label text=\"Ready\" "
                "StatusBar.grow=\"1\"/><Label text=\"Ln 4\"/></StatusBar>\n"
                "            <StatusBar Grid.row=\"5\" Grid.column=\"2\"><Label text=\"Saving\" StatusBar.grow=\"1\" "
                "StatusBar.margin=\"0 8 0 0\"/><Label text=\"UTF-8\"/></StatusBar>\n"
                "            <StatusBar enabled=\"false\" Grid.row=\"5\" Grid.column=\"3\"><Label text=\"Ready\" "
                "StatusBar.grow=\"1\"/><Label text=\"Ln 4\"/></StatusBar>\n"
                "            <StatusBar Grid.row=\"5\" Grid.column=\"4\"><Label text=\"Hidden after\" "
                "StatusBar.grow=\"1\"/><Label text=\"Gone\" visible=\"false\"/><Label text=\"End\"/></StatusBar>\n"
                "            <StatusBar styleClass=\"demo\" Grid.row=\"5\" Grid.column=\"5\"><Label text=\"Ready\" "
                "StatusBar.grow=\"1\"/><Label text=\"Ln 4\"/></StatusBar>\n"
                "            <StatusBar styleClass=\"demo\" enabled=\"false\" Grid.row=\"5\" Grid.column=\"6\"><Label "
                "text=\"Ready\" StatusBar.grow=\"1\"/><Label text=\"Ln 4\"/></StatusBar>\n"_s,
                // Below the grid: a handle measures as wide as it is offered, and a grid offers each cell its whole
                // width, so in the grid the handles' row would squeeze every other column. A row shares its width out.
                "         <Row spacing=\"10\">\n"
                "            <Label text=\"Resize handle\" Row.verticalAlignment=\"CENTER\"/>\n"
                "            <ResizeHandle onAction=\"#acted\" onValueChanged=\"#valueChanged\" Row.grow=\"1\"/>\n"
                "            <ResizeHandle step=\"16\" onAction=\"#acted\" Row.grow=\"1\"/>\n"
                "            <ResizeHandle enabled=\"false\" Row.grow=\"1\"/>\n"
                "            <ResizeHandle ruleShown=\"false\" Row.grow=\"1\"/>\n"
                "            <ResizeHandle styleClass=\"demo\" onAction=\"#acted\" Row.grow=\"1\"/>\n"
                "            <ResizeHandle styleClass=\"demo\" enabled=\"false\" Row.grow=\"1\"/>\n"
                "         </Row>\n"_s));
}

String ContainersPage::styleSheet() {
   return(
      "SplitView.demo, ResizeHandle.demo {\n"
      "   border-color: #1a73e8;\n"
      "   accent-color: #d93025;\n"
      "}\n"
      "ExpansionPanel.demo {\n"
      "   color: #8e5ad6;\n"
      "}\n"
      "GroupBox.demo {\n"
      "   border-color: #1e8e3e;\n"
      "   color: #1e8e3e;\n"
      "}\n"
      "Card.demo {\n"
      "   background-color: rgba(26, 115, 232, 0.10);\n"
      "   border-color: #1a73e8;\n"
      "   accent-color: #1e8e3e;\n"
      "}\n"
      "Drawer.demo {\n"
      "   background-color: rgba(30, 142, 62, 0.15);\n"
      "   border-color: #1e8e3e;\n"
      "}\n"
      "StatusBar.demo {\n"
      "   background-color: rgba(142, 90, 214, 0.15);\n"
      "   border-color: #8e5ad6;\n"
      "   border-width: 2px;\n"
      "}\n"
      "ScrollView.demo, SelectionScope.demo {\n"
      "   opacity: 0.8;\n"
      "}\n"_s);
}
} // namespace com::example::ui::declarative
