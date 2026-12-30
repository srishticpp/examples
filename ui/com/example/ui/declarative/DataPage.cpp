// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DataPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's data views page: document, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/DataPage.hpp"
#include "com/example/ui/declarative/DataController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

Size DataPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

Size DataPage::minimumSize() {
   return(Size(1000.0_sd, 560.0_sd));
}

void DataPage::open(const LoadedUi& loaded) {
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

String DataPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:DataController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 11: tables and trees\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"10\" Column.margin=\"12 16\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable matrix\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Reduced motion\" onAction=\"#toggleReducedMotion\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" spacing=\"10\" Column.grow=\"1\">\n"
      "         <Row spacing=\"8\">\n"
      "            <Button text=\"Advance first status\" onAction=\"#advance\"/>\n"
      "            <Button text=\"Add 500 orders\" onAction=\"#fill\"/>\n"
      "            <Button text=\"Add folder\" onAction=\"#addFolder\"/>\n"
      "            <Button text=\"Record a change\" onAction=\"#edit\"/>\n"
      "         </Row>\n"
      "         <Row spacing=\"12\" Column.grow=\"1\">\n"
      // The views that share a column's height are split by weight rather than stacked in a Column: a list prefers the
      // height of everything in it, so in a Column the orders took the empty table's room as rows were added, and the
      // history took the column view's with every change it recorded.
      "            <SplitView s:id=\"tables\" orientation=\"VERTICAL\" Row.grow=\"3\">\n"
      "               <Column spacing=\"4\" SplitView.weight=\"3\">\n"
      "               <Label text=\"Orders: declared columns, the status from a template\"/>\n"
      "               <TableView s:id=\"orders\" itemType=\"String\" model=\"${orders}\" sortable=\"true\"\n"
      "                          alternatingRowsShown=\"true\" defaultRowHeight=\"34\"\n"
      "                          onSelectionChanged=\"#choose\" Column.grow=\"3\">\n"
      "                  <TableView.columns>\n"
      "                     <TableColumn source=\"0\" title=\"Order\" width=\"80\"/>\n"
      "                     <TableColumn source=\"1\" title=\"Customer\" minimumWidth=\"120\"/>\n"
      "                     <TableColumn source=\"2\" title=\"Total\" width=\"90\" alignment=\"END\"/>\n"
      "                     <TableColumn source=\"3\" title=\"Status\" width=\"170\">\n"
      "                        <TableColumn.cellTemplate>\n"
      "                           <Row spacing=\"6\">\n"
      "                              <Label text=\"${item}\" Row.grow=\"1\"/>\n"
      "                              <Button text=\"Open\" onAction=\"#open\"/>\n"
      "                           </Row>\n"
      "                        </TableColumn.cellTemplate>\n"
      "                     </TableColumn>\n"
      "                  </TableView.columns>\n"
      "               </TableView>\n"
      "               </Column>\n"
      "               <Column spacing=\"4\">\n"
      "               <Label text=\"No model\"/>\n"
      "               <TableView s:id=\"empty\" itemType=\"String\" placeholder=\"Nothing here\" Column.grow=\"1\"/>\n"
      "               </Column>\n"
      "            </SplitView>\n"
      "            <Column spacing=\"4\" Row.grow=\"2\">\n"
      "               <Label text=\"Folders: columns, a size from the controller\"/>\n"
      "               <TreeView s:id=\"tree\" itemType=\"String\" model=\"${folders}\" headerVisible=\"true\"\n"
      "                         Column.grow=\"1\">\n"
      "                  <TreeView.columns>\n"
      "                     <TreeColumn title=\"Name\" width=\"170\"/>\n"
      "                     <TreeColumn title=\"Size\" alignment=\"END\" value=\"#sizeOf\"/>\n"
      "                  </TreeView.columns>\n"
      "               </TreeView>\n"
      "               <Label text=\"Folders, from a template\"/>\n"
      "               <TreeView s:id=\"templated\" itemType=\"String\" model=\"${folders}\" Column.grow=\"1\">\n"
      "                  <TreeView.itemTemplate>\n"
      "                     <Row spacing=\"6\">\n"
      "                        <Label text=\"${item}\" Row.grow=\"1\"/>\n"
      "                        <Button text=\"Share\" onAction=\"#share\"/>\n"
      "                     </Row>\n"
      "                  </TreeView.itemTemplate>\n"
      "               </TreeView>\n"
      "            </Column>\n"
      "            <SplitView s:id=\"browsing\" orientation=\"VERTICAL\" Row.grow=\"2\">\n"
      "               <Column spacing=\"4\">\n"
      "                  <Label text=\"Column view, from a template\"/>\n"
      "                  <ColumnView s:id=\"browser\" itemType=\"String\" model=\"${folders}\" columnWidth=\"150\"\n"
      "                              selectionListener=\"#chosen\" Column.grow=\"1\">\n"
      "                     <ColumnView.itemTemplate>\n"
      "                        <Label text=\"${item}\"/>\n"
      "                     </ColumnView.itemTemplate>\n"
      "                  </ColumnView>\n"
      "               </Column>\n"
      "               <Column spacing=\"4\">\n"
      "                  <Label text=\"History\"/>\n"
      "                  <UndoView s:id=\"history\" stack=\"${history}\" emptyLabel=\"Opened\" Column.grow=\"1\"/>\n"
      "               </Column>\n"
      "            </SplitView>\n"
      "         </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String DataPage::styleSheet() {
   return(
      "TableView { border-color: #7cb342; border-width: 2px; }\n"
      "TreeView { border-color: #1e88e5; border-width: 2px; }\n"
      "ColumnView ListView { border-color: #fb8c00; border-width: 2px; }\n"
      "UndoView ListView { border-color: #9c64d6; border-width: 2px; }\n"_s);
}
} // namespace com::example::ui::declarative
