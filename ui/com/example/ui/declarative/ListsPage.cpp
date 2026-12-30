// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ListsPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's lists page: document, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/ListsPage.hpp"
#include "com/example/ui/declarative/ListsController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/ComboBox.hpp"
#include "com/srishticpp/ui/control/ListView.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/markup/MarkupRegistry.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::ComboBox;
using com::srishticpp::ui::control::ListView;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::markup::MarkupRegistry;

void ListsPage::registerTypes() {
   static const sbool registered = []() {
                                      (void)MarkupRegistry::registerComponent<ListView<Contact> >();
                                      (void)MarkupRegistry::registerComponent<ComboBox<Contact> >();
                                      return(true);
                                   }();

   (void)registered;
}

Size ListsPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

Size ListsPage::minimumSize() {
   return(Size(1000.0_sd, 560.0_sd));
}

void ListsPage::open(const LoadedUi& loaded) {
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

String ListsPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:ListsController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 10: lists and choices\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <s:define>\n"
      "      <StringListModel s:id=\"fruit\">\n"
      "         <StringListModel.items>\n"
      "            <StringItem s:factory=\"of\" text=\"Apple\"/>\n"
      "            <StringItem s:factory=\"of\" text=\"Apricot\"/>\n"
      "            <StringItem s:factory=\"of\" text=\"Banana\"/>\n"
      "            <StringItem s:factory=\"of\" text=\"Cherry\"/>\n"
      "            <StringItem s:factory=\"of\" text=\"Grape\"/>\n"
      "            <StringItem s:factory=\"of\" text=\"Mango\"/>\n"
      "         </StringListModel.items>\n"
      "      </StringListModel>\n"
      "      <StringListModel s:id=\"nothing\"/>\n"
      "      <Completer s:id=\"popup\" source=\"$fruit\"/>\n"
      "      <Completer s:id=\"inline\" source=\"$fruit\" mode=\"INLINE\"/>\n"
      "   </s:define>\n"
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
      "            <Button text=\"Add\" onAction=\"#add\"/>\n"
      "            <Button text=\"Remove chosen\" onAction=\"#remove\"/>\n"
      "            <Button text=\"Rename first\" onAction=\"#rename\"/>\n"
      "            <Button text=\"Move first\" onAction=\"#moveCity\"/>\n"
      "            <Button text=\"Add 500\" onAction=\"#fill\"/>\n"
      "            <SegmentedControl s:id=\"view\" selectedIndex=\"${view, twoWay}\" accessibleName=\"View\"\n"
      "                              onValueChanged=\"#valueChanged\">\n"
      "               <SegmentedControl.segments>\n"
      "                  <Segment s:factory=\"of\" text=\"Day\"/>\n"
      "                  <Segment s:factory=\"withIcon\" text=\"Week\" icon=\"@icon/srishti.search\"/>\n"
      "                  <Segment s:factory=\"disabled\" text=\"Year\"/>\n"
      "               </SegmentedControl.segments>\n"
      "            </SegmentedControl>\n"
      "         </Row>\n"
      "         <Row spacing=\"12\" Column.grow=\"1\">\n"
      "            <Column spacing=\"4\" Row.grow=\"3\">\n"
      "               <Label text=\"People, from a template\"/>\n"
      "               <ListView s:id=\"people\" itemType=\"app:Contact\" model=\"${contacts}\"\n"
      "                         selectedIndex=\"${chosen, twoWay}\" onSelectionChanged=\"#choose\" Column.grow=\"1\">\n"
      "                  <ListView.itemTemplate>\n"
      "                     <Row spacing=\"8\">\n"
      "                        <Label text=\"${item.name}\" Row.grow=\"1\"/>\n"
      "                        <Label text=\"${item.city}\"/>\n"
      "                        <Button text=\"Call\" onAction=\"#call\"/>\n"
      "                     </Row>\n"
      "                  </ListView.itemTemplate>\n"
      "               </ListView>\n"
      "            </Column>\n"
      "            <Column spacing=\"4\" Row.grow=\"1\">\n"
      "               <Label text=\"Declared words\"/>\n"
      "               <ListView s:id=\"words\" itemType=\"String\" model=\"$fruit\"\n"
      "                   selectionMode=\"MULTIPLE\" selectedIndex=\"1\"\n"
      "                         Column.grow=\"3\"/>\n"
      "               <Label text=\"No items\"/>\n"
      "               <ListView s:id=\"empty\" itemType=\"String\" model=\"$nothing\" Column.grow=\"1\"/>\n"
      "            </Column>\n"
      "            <Column spacing=\"6\" Row.grow=\"2\">\n"
      "               <ComboBox s:id=\"person\" itemType=\"app:Contact\"\n"
      "                   model=\"${contacts}\" accessibleName=\"Person\"\n"
      "                         selectedIndex=\"${chosen, twoWay}\" onSelectionChanged=\"#choose\">\n"
      "                  <ComboBox.itemTemplate>\n"
      "                     <Row spacing=\"8\">\n"
      "                        <Label text=\"${item.name}\" Row.grow=\"1\"/>\n"
      "                        <Label text=\"${item.city}\"/>\n"
      "                     </Row>\n"
      "                  </ComboBox.itemTemplate>\n"
      "               </ComboBox>\n"
      "               <Row spacing=\"8\">\n"
      "                  <ComboBox s:id=\"word\" itemType=\"String\" model=\"$fruit\" Row.grow=\"1\"/>\n"
      "                  <ComboBox s:id=\"off\" itemType=\"String\" model=\"$fruit\"\n"
      "                      selectedIndex=\"0\" enabled=\"false\"\n"
      "                            Row.grow=\"1\"/>\n"
      "               </Row>\n"
      "               <FontComboBox s:id=\"font\" currentFamily=\"${family, twoWay}\"\n"
      "                   onValueChanged=\"#valueChanged\"/>\n"
      "               <TextField s:id=\"popupField\" completer=\"$popup\" placeholder=\"Completes in a list: ap\"/>\n"
      "               <TextField s:id=\"inlineField\" completer=\"$inline\" placeholder=\"Completes in place: ch\"/>\n"
      "               <CheckTreeView s:id=\"parts\" checkedKeys=\"${parts, twoWay}\" lockedKeys=\"xml\"\n"
      "                              onValueChanged=\"#chooseParts\" Column.grow=\"1\">\n"
      "                  <CheckTreeView.items>\n"
      "                     <CheckTreeItem s:factory=\"branch\" key=\"core\" title=\"Core\"/>\n"
      "                     <CheckTreeItem s:factory=\"leafIn\" parent=\"core\" key=\"json\" title=\"JSON\"/>\n"
      "                     <CheckTreeItem s:factory=\"leafIn\" parent=\"core\" key=\"csv\" title=\"CSV\"/>\n"
      "                     <CheckTreeItem s:factory=\"leaf\" key=\"xml\" title=\"XML (always)\"/>\n"
      "                  </CheckTreeView.items>\n"
      "               </CheckTreeView>\n"
      "            </Column>\n"
      "         </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String ListsPage::styleSheet() {
   return(
      "ListView { border-color: #7cb342; border-width: 2px; }\n"
      "ComboBox { border-color: #1e88e5; border-width: 2px; }\n"
      "FontComboBox { border-color: #1e88e5; border-radius: 10px; }\n"
      "SegmentedControl { border-color: #fb8c00; accent-color: #fb8c00; }\n"
      "CheckTreeView CheckBox { color: #9c64d6; }\n"_s);
}
} // namespace com::example::ui::declarative
