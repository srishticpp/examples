// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MenusPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's menus page: document, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/MenusPage.hpp"
#include "com/example/ui/declarative/MenusController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

Size MenusPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

Size MenusPage::minimumSize() {
   return(Size(1000.0_sd, 560.0_sd));
}

void MenusPage::open(const LoadedUi& loaded) {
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

String MenusPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:MenusController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 8: menus and commands\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <s:define>\n"
      "      <Command s:id=\"new\" s:factory=\"of\" id=\"file.new\" execute=\"#newDocument\"/>\n"
      "      <Command s:id=\"open\" s:factory=\"of\" id=\"file.open\" execute=\"#open\"/>\n"
      "      <Command s:id=\"save\" s:factory=\"ofConditional\" id=\"file.save\" execute=\"#save\"\n"
      "               canExecute=\"#canSave\"/>\n"
      "      <Command s:id=\"copy\" s:factory=\"of\" id=\"edit.copy\" execute=\"#copy\"/>\n"
      "      <Command s:id=\"paste\" s:factory=\"of\" id=\"edit.paste\" execute=\"#paste\"/>\n"
      "      <ToolBar s:id=\"fileBar\">\n"
      "         <ToolBar.items>\n"
      "            <Button text=\"New\" command=\"$new\"/>\n"
      "            <Button text=\"Open\" command=\"$open\"/>\n"
      "            <Button text=\"Save\" command=\"$save\"/>\n"
      "         </ToolBar.items>\n"
      "      </ToolBar>\n"
      "      <ToolBar s:id=\"editBar\" orientation=\"VERTICAL\">\n"
      "         <ToolBar.items>\n"
      "            <Button text=\"Copy\" command=\"$copy\"/>\n"
      "            <Button text=\"Paste\" command=\"$paste\"/>\n"
      "         </ToolBar.items>\n"
      "      </ToolBar>\n"
      "      <CommandPalette s:id=\"palette\" onAction=\"#acted\" onValueChanged=\"#valueChanged\">\n"
      "         <CommandPalette.entries>\n"
      "            <CommandPaletteEntry s:factory=\"of\" title=\"New document\" command=\"$new\"/>\n"
      "            <CommandPaletteEntry s:factory=\"withDetail\" title=\"Open\" command=\"$open\"\n"
      "                                 detail=\"Opens a document\"/>\n"
      "            <CommandPaletteEntry s:factory=\"of\" title=\"Save\" command=\"$save\"/>\n"
      "            <CommandPaletteEntry s:factory=\"of\" title=\"Copy\" command=\"$copy\"/>\n"
      "            <CommandPaletteEntry s:factory=\"withKeywords\" title=\"Paste\" command=\"$paste\"\n"
      "                                 detail=\"\" keywords=\"insert clipboard\"/>\n"
      "         </CommandPalette.entries>\n"
      "      </CommandPalette>\n"
      "   </s:define>\n"
      "   <SrishtiWindow.menuBar>\n"
      "      <MenuBar>\n"
      "         <MenuBar.menus>\n"
      "            <Menu title=\"File\">\n"
      "               <Menu.items>\n"
      "                  <MenuItem text=\"New\" command=\"$new\" shortcut=\"Primary+N\"/>\n"
      "                  <MenuItem text=\"Open\" command=\"$open\" shortcut=\"Primary+O\"/>\n"
      "                  <MenuItem text=\"Save\" command=\"$save\" shortcut=\"Primary+S\"/>\n"
      "                  <Separator/>\n"
      "                  <MenuItem text=\"Recent\">\n"
      "                     <MenuItem.submenu>\n"
      "                        <Menu title=\"Recent\">\n"
      "                           <Menu.items>\n"
      "                              <MenuItem text=\"Report.sdoc\" onAction=\"#acted\"/>\n"
      "                              <MenuItem text=\"Notes.sdoc\" onAction=\"#acted\"/>\n"
      "                           </Menu.items>\n"
      "                        </Menu>\n"
      "                     </MenuItem.submenu>\n"
      "                  </MenuItem>\n"
      "               </Menu.items>\n"
      "            </Menu>\n"
      "            <Menu title=\"Edit\">\n"
      "               <Menu.items>\n"
      "                  <MenuItem text=\"Copy\" command=\"$copy\" shortcut=\"Primary+C\"/>\n"
      "                  <MenuItem text=\"Paste\" command=\"$paste\" shortcut=\"Primary+V\"/>\n"
      "               </Menu.items>\n"
      "            </Menu>\n"
      "            <Menu title=\"View\">\n"
      "               <Menu.items>\n"
      "                  <MenuItem text=\"Word wrap\" kind=\"CHECK\" selected=\"true\" onAction=\"#acted\"/>\n"
      "                  <Separator/>\n"
      "                  <MenuItem text=\"Small\" kind=\"RADIO\" onAction=\"#acted\"/>\n"
      "                  <MenuItem text=\"Medium\" kind=\"RADIO\" selected=\"true\" onAction=\"#acted\"/>\n"
      "                  <MenuItem text=\"Large\" kind=\"RADIO\" onAction=\"#acted\"/>\n"
      "               </Menu.items>\n"
      "            </Menu>\n"
      "         </MenuBar.menus>\n"
      "      </MenuBar>\n"
      "   </SrishtiWindow.menuBar>\n"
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
      "            <Button text=\"Allow or refuse Save\" onAction=\"#toggleCanSave\"/>\n"
      "            <Button s:id=\"paletteButton\" text=\"Command palette\" onAction=\"#showPalette\"/>\n"
      "            <Button text=\"Show find bar\" onAction=\"#showFind\"/>\n"
      "            <SplitButton text=\"Export\" onAction=\"#acted\">\n"
      "               <SplitButton.menu>\n"
      "                  <Menu>\n"
      "                     <Menu.items>\n"
      "                        <MenuItem text=\"As PDF\" onAction=\"#acted\"/>\n"
      "                        <MenuItem text=\"As HTML\" onAction=\"#acted\"/>\n"
      "                     </Menu.items>\n"
      "                  </Menu>\n"
      "               </SplitButton.menu>\n"
      "            </SplitButton>\n"
      "            <Button text=\"Right-click me, or Shift+F10\" accessibleName=\"Context row\">\n"
      "               <Button.contextMenu>\n"
      "                  <ContextMenu>\n"
      "                     <ContextMenu.items>\n"
      "                        <MenuItem text=\"Copy\" command=\"$copy\"/>\n"
      "                        <Separator/>\n"
      "                        <MenuItem text=\"Paste\" command=\"$paste\"/>\n"
      "                     </ContextMenu.items>\n"
      "                  </ContextMenu>\n"
      "               </Button.contextMenu>\n"
      "            </Button>\n"
      "         </Row>\n"
      "         <ToolBarArea s:id=\"bars\" Column.grow=\"1\">\n"
      "            <ToolBarArea.toolBars>\n"
      "               <ToolBarPlacement s:factory=\"of\" id=\"file\" title=\"File\" bar=\"$fileBar\" edge=\"TOP\"/>\n"
      "               <ToolBarPlacement s:factory=\"of\" id=\"edit\" title=\"Edit\" bar=\"$editBar\" edge=\"LEFT\"/>\n"
      "            </ToolBarArea.toolBars>\n"
      "            <Column spacing=\"6\">\n"
      "               <FindBar s:id=\"find\" searchTarget=\"$editor\" closeAction=\"#closeFind\"\n"
      "                        onAction=\"#acted\" onValueChanged=\"#valueChanged\"/>\n"
      "               <TextArea s:id=\"editor\" Column.grow=\"1\"\n"
      "                         text=\"Menus, commands and tool bars, all declared. Search for the word menu.\"/>\n"
      "            </Column>\n"
      "         </ToolBarArea>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String MenusPage::styleSheet() {
   return(
      // Tints and edges that read over a light theme and a dark one: a fixed pale background left the theme's own
      // light ink on it unreadable in the dark.
      "ToolBar { background-color: rgba(26, 115, 232, 0.16); }\n"
      "Menu { border-color: #e37400; }\n"
      "FindBar { background-color: rgba(30, 142, 62, 0.16); border-color: #1e8e3e; }\n"_s);
}
} // namespace com::example::ui::declarative
