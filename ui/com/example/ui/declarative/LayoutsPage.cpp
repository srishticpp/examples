// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: LayoutsPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's layouts page: document, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/LayoutsPage.hpp"
#include "com/example/ui/declarative/LayoutsController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

Size LayoutsPage::openingSize() {
   return(Size(1180.0_sd, 760.0_sd));
}

Size LayoutsPage::minimumSize() {
   return(Size(1040.0_sd, 700.0_sd));
}

void LayoutsPage::open(const LoadedUi& loaded) {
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

String LayoutsPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\"\n"
      "               s:controller=\"app:LayoutsController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 2: the layouts\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"10\" Column.margin=\"12 16\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable layouts\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Add chip\" onAction=\"#addChip\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "      </Row>\n"
      "      <Grid s:id=\"layouts\" rowSpacing=\"12\" columnSpacing=\"16\">\n"
      // FormLayout: a heading across, a required hinted row, a row with a trailing button, a spanning button row.
      "         <Column spacing=\"4\" Grid.row=\"0\" Grid.column=\"0\" Grid.rowSpan=\"2\">\n"
      "            <Label text=\"FormLayout\" heading=\"true\"/>\n"
      "            <FormLayout s:id=\"form\" nameWidth=\"90\" fieldWidth=\"220\" rowSpacing=\"8\">\n"
      "               <Label text=\"Account\" heading=\"true\" FormLayout.role=\"SPANNING\"/>\n"
      "               <TextField placeholder=\"name@example.com\" FormLayout.name=\"Email\"\n"
      "                  FormLayout.hint=\"We never share it\" FormLayout.required=\"true\"/>\n"
      "               <TextField placeholder=\"id_ed25519\" FormLayout.name=\"Key file\"/>\n"
      "               <Button text=\"Browse\" onAction=\"#acted\" FormLayout.role=\"TRAILING\"/>\n"
      "               <TextField placeholder=\"optional\" FormLayout.name=\"Nickname\"/>\n"
      "               <Row spacing=\"8\" FormLayout.role=\"SPANNING\" FormLayout.horizontalAlignment=\"END\">\n"
      "                  <Button text=\"Cancel\" onAction=\"#acted\"/>\n"
      "                  <Button text=\"Save\" primary=\"true\" onAction=\"#acted\"/>\n"
      "               </Row>\n"
      "            </FormLayout>\n"
      "         </Column>\n"
      // SplitLayout: two panes by weight; below it a vertical split whose second pane opens folded.
      "         <Column spacing=\"4\" Grid.row=\"0\" Grid.column=\"1\">\n"
      "            <Label text=\"SplitLayout\" heading=\"true\"/>\n"
      "            <SplitLayout s:id=\"split\" dividerSize=\"6\" resizable=\"true\" collapsible=\"true\"\n"
      "                         minimumExtent=\"60\" styleClass=\"seam\"\n"
      "                         onValueChanged=\"#splitChanged\">\n"
      "               <Button text=\"Files (1)\" styleClass=\"pane\" onAction=\"#acted\" SplitLayout.weight=\"1\"/>\n"
      "               <Button text=\"Editor (3)\" styleClass=\"pane\" onAction=\"#acted\" SplitLayout.weight=\"3\"/>\n"
      "            </SplitLayout>\n"
      "            <SplitLayout orientation=\"VERTICAL\" dividerSize=\"6\" resizable=\"true\" collapsible=\"true\"\n"
      "                         styleClass=\"seam\" onValueChanged=\"#splitChanged\">\n"
      "               <Button text=\"Output\" styleClass=\"pane\" onAction=\"#acted\" SplitLayout.weight=\"2\"/>\n"
      "               <Button text=\"Log (opens folded)\" styleClass=\"pane\" onAction=\"#acted\"\n"
      "                  SplitLayout.collapsed=\"true\"/>\n"
      "            </SplitLayout>\n"
      "         </Column>\n"
      // Stack: a picture with a badge at its end and a caption centred over it.
      "         <Column spacing=\"4\" Grid.row=\"0\" Grid.column=\"2\">\n"
      "            <Label text=\"Stack\" heading=\"true\"/>\n"
      "            <Stack>\n"
      "               <Button accessibleName=\"Picture\" styleClass=\"pane\" onAction=\"#acted\"/>\n"
      "               <Label text=\"Centred over it\" Stack.horizontalAlignment=\"CENTER\"\n"
      "                  Stack.verticalAlignment=\"CENTER\"/>\n"
      "               <Chip text=\"New\" Stack.horizontalAlignment=\"END\" Stack.verticalAlignment=\"START\"\n"
      "                  Stack.margin=\"4\" onAction=\"#acted\"/>\n"
      "            </Stack>\n"
      "            <Label text=\"AbsoluteLayout\" heading=\"true\"/>\n"
      "            <AbsoluteLayout>\n"
      "               <Button text=\"20, 0\" onAction=\"#acted\" AbsoluteLayout.bounds=\"20 0 90 30\"/>\n"
      "               <Button text=\"130, 20\" onAction=\"#acted\" AbsoluteLayout.bounds=\"130 20 90 30\"/>\n"
      "            </AbsoluteLayout>\n"
      "         </Column>\n"
      // BorderLayout and DockLayout side by side: the same three panes, by region and in document order.
      "         <Column spacing=\"4\" Grid.row=\"1\" Grid.column=\"1\">\n"
      "            <Label text=\"BorderLayout\" heading=\"true\"/>\n"
      "            <BorderLayout>\n"
      "               <Button text=\"BOTTOM (written first)\" styleClass=\"pane\" onAction=\"#acted\"\n"
      "                  BorderLayout.region=\"BOTTOM\"/>\n"
      "               <Button text=\"LEFT\" styleClass=\"pane\" onAction=\"#acted\" BorderLayout.region=\"LEFT\"\n"
      "                  BorderLayout.margin=\"0 6 0 0\"/>\n"
      "               <Button text=\"CENTER\" styleClass=\"pane\" onAction=\"#acted\"/>\n"
      "            </BorderLayout>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Grid.row=\"1\" Grid.column=\"2\">\n"
      "            <Label text=\"DockLayout\" heading=\"true\"/>\n"
      "            <DockLayout>\n"
      "               <Button text=\"TOP\" styleClass=\"pane\" onAction=\"#acted\" DockLayout.dock=\"TOP\"/>\n"
      "               <Button text=\"LEFT\" styleClass=\"pane\" onAction=\"#acted\" DockLayout.dock=\"LEFT\"\n"
      "                  DockLayout.margin=\"6 6 0 0\"/>\n"
      "               <Button text=\"what is left\" styleClass=\"pane\" onAction=\"#acted\"\n"
      "                  DockLayout.margin=\"6 0 0 0\"/>\n"
      "            </DockLayout>\n"
      "         </Column>\n"
      // WrapLayout across the bottom: chips that wrap to the width, one centred on its line.
      "         <Column spacing=\"4\" Grid.row=\"2\" Grid.column=\"0\" Grid.columnSpan=\"3\">\n"
      "            <Label text=\"WrapLayout, Row and Column\" heading=\"true\"/>\n"
      "            <WrapLayout s:id=\"wrap\" horizontalSpacing=\"6\" verticalSpacing=\"6\">\n"
      "               <Chip text=\"Open\" onAction=\"#acted\"/>\n"
      "               <Chip text=\"Assigned to me\" onAction=\"#acted\"/>\n"
      "               <Chip text=\"High priority\" selected=\"true\" onAction=\"#acted\"/>\n"
      "               <Chip text=\"Has attachments\" onAction=\"#acted\" WrapLayout.verticalAlignment=\"CENTER\"/>\n"
      "               <Chip text=\"Due this week\" onAction=\"#acted\"/>\n"
      "            </WrapLayout>\n"
      "            <Row spacing=\"8\">\n"
      "               <TextField placeholder=\"Row.grow=1 takes the rest\" Row.grow=\"1\"/>\n"
      "               <Button text=\"Go\" onAction=\"#acted\" Row.verticalAlignment=\"CENTER\"/>\n"
      "            </Row>\n"
      "         </Column>\n"
      "      </Grid>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String LayoutsPage::styleSheet() {
   return(
      "SplitLayout.seam {\n"
      "   border-color: #9aa0a6;\n"
      "   accent-color: #1e8e3e;\n"
      "}\n"
      "FormLayout .required-mark { color: #b06000; }\n"
      "Button.pane {\n"
      "   border-color: #c4c7c5;\n"
      "}\n"_s);
}
} // namespace com::example::ui::declarative
