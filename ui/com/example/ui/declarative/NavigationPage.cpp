// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: NavigationPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's navigation pages: documents, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/NavigationPage.hpp"
#include "com/example/ui/declarative/NavigationController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

Size NavigationPage::openingSize() {
   return(Size(1280.0_sd, 640.0_sd));
}

Size NavigationPage::minimumSize() {
   return(Size(1100.0_sd, 620.0_sd));
}

void NavigationPage::open(const LoadedUi& loaded) {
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

String NavigationPage::frame(const String& subtitle, const String& matrix) {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\"\n"
      "               s:controller=\"app:NavigationController\"\n"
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
      "      <Column s:id=\"matrix\" spacing=\"10\">\n"_s + matrix +
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String NavigationPage::document() {
   return(frame("Batch 9: navigation"_s,
                "         <Grid rowSpacing=\"8\" columnSpacing=\"12\">\n"
                "            <Label text=\"Control\" heading=\"true\" Grid.row=\"0\" Grid.column=\"0\"/>\n"
                "            <Label text=\"As made\" heading=\"true\" Grid.row=\"0\" Grid.column=\"1\"/>\n"
                "            <Label text=\"Bound both ways\" heading=\"true\" Grid.row=\"0\" Grid.column=\"2\"/>\n"
                "            <Label text=\"Bound one way\" heading=\"true\" Grid.row=\"0\" Grid.column=\"3\"/>\n"
                "            <Label text=\"Disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"4\"/>\n"
                "            <Label text=\"Styled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Styled, disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"6\"/>\n"
                "            <Label text=\"Breadcrumb\" Grid.row=\"1\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Breadcrumb path=\"Home / Docs / Q3\" onAction=\"#acted\" Grid.row=\"1\" Grid.column=\"1\"/>\n"
                "            <Breadcrumb path=\"Home / Music / Jazz\" separator=\"/\" onAction=\"#acted\" Grid.row=\"1\" Grid.column=\"2\"/>\n"
                "            <Breadcrumb path=\"Home / Photos\" Grid.row=\"1\" Grid.column=\"3\"/>\n"
                "            <Breadcrumb path=\"Home / Docs / Q3\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"4\"/>\n"
                "            <Breadcrumb path=\"Home / Docs / Q3\" styleClass=\"demo\" Grid.row=\"1\" Grid.column=\"5\"/>\n"
                "            <Breadcrumb path=\"Home / Docs / Q3\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"6\"/>\n"
                "            <Label text=\"Pager\" Grid.row=\"2\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Pagination pageCount=\"3\" onValueChanged=\"#valueChanged\" Grid.row=\"2\" Grid.column=\"1\"/>\n"
                "            <Pagination pageCount=\"3\" currentPage=\"${page, twoWay}\" Grid.row=\"2\" Grid.column=\"2\"/>\n"
                "            <Pagination pageCount=\"3\" currentPage=\"${page}\" Grid.row=\"2\" Grid.column=\"3\"/>\n"
                "            <Pagination pageCount=\"3\" currentPage=\"1\" enabled=\"false\" Grid.row=\"2\" Grid.column=\"4\"/>\n"
                "            <Pagination pageCount=\"3\" currentPage=\"1\" styleClass=\"demo\" Grid.row=\"2\" Grid.column=\"5\"/>\n"
                "            <Pagination pageCount=\"3\" currentPage=\"1\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"2\" Grid.column=\"6\"/>\n"
                "            <Label text=\"Indicator\" Grid.row=\"3\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <PageIndicator count=\"4\" currentIndex=\"0\" onValueChanged=\"#valueChanged\" Grid.row=\"3\" Grid.column=\"1\"/>\n"
                "            <PageIndicator count=\"4\" currentIndex=\"${dot, twoWay}\" Grid.row=\"3\" Grid.column=\"2\"/>\n"
                "            <PageIndicator count=\"4\" currentIndex=\"${dot}\" Grid.row=\"3\" Grid.column=\"3\"/>\n"
                "            <PageIndicator count=\"4\" currentIndex=\"2\" enabled=\"false\" Grid.row=\"3\" Grid.column=\"4\"/>\n"
                "            <PageIndicator count=\"4\" currentIndex=\"2\" styleClass=\"demo\" Grid.row=\"3\" Grid.column=\"5\"/>\n"
                "            <PageIndicator count=\"4\" currentIndex=\"2\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"3\" Grid.column=\"6\"/>\n"
                "            <Label text=\"Rail\" Grid.row=\"4\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <NavigationRail onValueChanged=\"#valueChanged\" onAction=\"#acted\" Grid.row=\"4\" Grid.column=\"1\"><NavigationRail.items><NavigationItem s:factory=\"withIcon\" label=\"Inbox\" icon=\"@icon/srishti.search\"/><NavigationItem s:factory=\"of\" label=\"Sent\"/></NavigationRail.items></NavigationRail>\n"
                "            <NavigationRail selectedIndex=\"${section, twoWay}\" expanded=\"${wide, twoWay}\" onAction=\"#acted\" Grid.row=\"4\" Grid.column=\"2\"><NavigationRail.items><NavigationItem s:factory=\"withIcon\" label=\"Inbox\" icon=\"@icon/srishti.search\"/><NavigationItem s:factory=\"of\" label=\"Sent\"/></NavigationRail.items></NavigationRail>\n"
                "            <NavigationRail menuButtonShown=\"false\" selectedIndex=\"${section}\" Grid.row=\"4\" Grid.column=\"3\"><NavigationRail.items><NavigationItem s:factory=\"withIcon\" label=\"Inbox\" icon=\"@icon/srishti.search\"/><NavigationItem s:factory=\"of\" label=\"Sent\"/></NavigationRail.items></NavigationRail>\n"
                "            <NavigationRail selectedIndex=\"1\" enabled=\"false\" Grid.row=\"4\" Grid.column=\"4\"><NavigationRail.items><NavigationItem s:factory=\"withIcon\" label=\"Inbox\" icon=\"@icon/srishti.search\"/><NavigationItem s:factory=\"of\" label=\"Sent\"/></NavigationRail.items></NavigationRail>\n"
                "            <NavigationRail selectedIndex=\"1\" styleClass=\"demo\" Grid.row=\"4\" Grid.column=\"5\"><NavigationRail.items><NavigationItem s:factory=\"withIcon\" label=\"Inbox\" icon=\"@icon/srishti.search\"/><NavigationItem s:factory=\"of\" label=\"Sent\"/></NavigationRail.items></NavigationRail>\n"
                "            <NavigationRail selectedIndex=\"1\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"4\" Grid.column=\"6\"><NavigationRail.items><NavigationItem s:factory=\"withIcon\" label=\"Inbox\" icon=\"@icon/srishti.search\"/><NavigationItem s:factory=\"of\" label=\"Sent\"/></NavigationRail.items></NavigationRail>\n"
                "         </Grid>\n"_s));
}

String NavigationPage::tabsDocument() {
   return(frame("Batch 9: tabs and pages"_s,
                "         <Grid rowSpacing=\"8\" columnSpacing=\"12\">\n"
                "            <Label text=\"Control\" heading=\"true\" Grid.row=\"0\" Grid.column=\"0\"/>\n"
                "            <Label text=\"As made\" heading=\"true\" Grid.row=\"0\" Grid.column=\"1\"/>\n"
                "            <Label text=\"Bound both ways\" heading=\"true\" Grid.row=\"0\" Grid.column=\"2\"/>\n"
                "            <Label text=\"Bound one way\" heading=\"true\" Grid.row=\"0\" Grid.column=\"3\"/>\n"
                "            <Label text=\"Disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"4\"/>\n"
                "            <Label text=\"Styled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Styled, disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"6\"/>\n"
                "            <Label text=\"Tab view\" Grid.row=\"1\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <TabView tabFitted=\"true\" onAction=\"#acted\" Grid.row=\"1\" Grid.column=\"1\"><TabView.tabs><TabPage title=\"Mail\"><Label text=\"Mail page\"/></TabPage><TabPage title=\"Chat\" closable=\"true\"><Label text=\"Chat page\"/></TabPage></TabView.tabs></TabView>\n"
                "            <TabView tabFitted=\"true\" selectedIndex=\"${tab, twoWay}\" onAction=\"#acted\" Grid.row=\"1\" Grid.column=\"2\"><TabView.tabs><TabPage title=\"Mail\"><Label text=\"Mail page\"/></TabPage><TabPage title=\"Chat\"><Label text=\"Chat page\"/></TabPage></TabView.tabs></TabView>\n"
                "            <TabView tabFitted=\"true\" selectedIndex=\"${tab}\" Grid.row=\"1\" Grid.column=\"3\"><TabView.tabs><TabPage title=\"Mail\"><Label text=\"Mail page\"/></TabPage><TabPage title=\"Chat\"><Label text=\"Chat page\"/></TabPage></TabView.tabs></TabView>\n"
                "            <TabView tabFitted=\"true\" selectedIndex=\"1\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"4\"><TabView.tabs><TabPage title=\"Mail\"><Label text=\"Mail page\"/></TabPage><TabPage title=\"Chat\"><Label text=\"Chat page\"/></TabPage></TabView.tabs></TabView>\n"
                "            <TabView tabFitted=\"true\" selectedIndex=\"1\" styleClass=\"demo\" Grid.row=\"1\" Grid.column=\"5\"><TabView.tabs><TabPage title=\"Mail\"><Label text=\"Mail page\"/></TabPage><TabPage title=\"Chat\"><Label text=\"Chat page\"/></TabPage></TabView.tabs></TabView>\n"
                "            <TabView tabFitted=\"true\" selectedIndex=\"1\" styleClass=\"demo\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"6\"><TabView.tabs><TabPage title=\"Mail\"><Label text=\"Mail page\"/></TabPage><TabPage title=\"Chat\"><Label text=\"Chat page\"/></TabPage></TabView.tabs></TabView>\n"
                "            <Label text=\"Pages\" Grid.row=\"2\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <Column spacing=\"4\" Grid.row=\"2\" Grid.column=\"1\"><SwipeView s:id=\"pages1\" onValueChanged=\"#valueChanged\"><SwipeView.pages><Label text=\"Welcome\"/><Label text=\"Sync\"/><Label text=\"Done\"/></SwipeView.pages></SwipeView><PageIndicator attachedView=\"$pages1\"/></Column>\n"
                "            <Column spacing=\"4\" Grid.row=\"2\" Grid.column=\"2\"><SwipeView s:id=\"pages2\" currentIndex=\"${step, twoWay}\"><SwipeView.pages><Label text=\"Welcome\"/><Label text=\"Sync\"/><Label text=\"Done\"/></SwipeView.pages></SwipeView><PageIndicator attachedView=\"$pages2\"/></Column>\n"
                "            <Column spacing=\"4\" Grid.row=\"2\" Grid.column=\"3\"><SwipeView s:id=\"pages3\" currentIndex=\"${step}\"><SwipeView.pages><Label text=\"Welcome\"/><Label text=\"Sync\"/><Label text=\"Done\"/></SwipeView.pages></SwipeView><PageIndicator attachedView=\"$pages3\"/></Column>\n"
                "            <Column spacing=\"4\" Grid.row=\"2\" Grid.column=\"4\"><SwipeView s:id=\"pages4\" currentIndex=\"1\" enabled=\"false\"><SwipeView.pages><Label text=\"Welcome\"/><Label text=\"Sync\"/><Label text=\"Done\"/></SwipeView.pages></SwipeView><PageIndicator attachedView=\"$pages4\"/></Column>\n"
                "            <Column spacing=\"4\" Grid.row=\"2\" Grid.column=\"5\"><SwipeView s:id=\"pages5\" currentIndex=\"1\" styleClass=\"demo\"><SwipeView.pages><Label text=\"Welcome\"/><Label text=\"Sync\"/><Label text=\"Done\"/></SwipeView.pages></SwipeView><PageIndicator attachedView=\"$pages5\"/></Column>\n"
                "            <Column spacing=\"4\" Grid.row=\"2\" Grid.column=\"6\"><SwipeView s:id=\"pages6\" currentIndex=\"1\" styleClass=\"demo\" enabled=\"false\"><SwipeView.pages><Label text=\"Welcome\"/><Label text=\"Sync\"/><Label text=\"Done\"/></SwipeView.pages></SwipeView><PageIndicator attachedView=\"$pages6\"/></Column>\n"
                "         </Grid>\n"_s));
}

String NavigationPage::styleSheet() {
   return(
      "Breadcrumb.demo { color: #1e8e3e; accent-color: #8e5ad6; }\n"
      "Pagination.demo { color: #1a73e8; accent-color: #1e8e3e; }\n"
      "PageIndicator.demo { accent-color: #1e8e3e; }\n"
      "NavigationRail.demo { background-color: rgba(26, 115, 232, 0.14); color: #1a73e8; accent-color: #1e8e3e; }\n"
      "TabView.demo { background-color: rgba(26, 115, 232, 0.14); border-color: #1a73e8; color: #1a73e8; }\n"
      "SwipeView.demo { opacity: 0.8; }\n"_s);
}
} // namespace com::example::ui::declarative
