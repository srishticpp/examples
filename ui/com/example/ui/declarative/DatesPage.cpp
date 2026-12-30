// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DatesPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's dates page: document, style sheet, registrations and window.
 */

#include "com/example/ui/declarative/DatesPage.hpp"
#include "com/example/ui/declarative/DatesController.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::geometry::Rectangle;

Size DatesPage::openingSize() {
   return(Size(1620.0_sd, 640.0_sd));
}

Size DatesPage::minimumSize() {
   return(Size(1200.0_sd, 560.0_sd));
}

void DatesPage::open(const LoadedUi& loaded) {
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

String DatesPage::frame(const String& subtitle, const String& matrix) {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\"\n"
      "               s:controller=\"app:DatesController\"\n"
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

String DatesPage::document() {
   return(frame("Batch 4: date and time pickers"_s,
                "         <Grid rowSpacing=\"6\" columnSpacing=\"12\">\n"
                "            <Label text=\"Control\" heading=\"true\" Grid.row=\"0\" Grid.column=\"0\"/>\n"
                "            <Label text=\"As made\" heading=\"true\" Grid.row=\"0\" Grid.column=\"1\"/>\n"
                "            <Label text=\"Bound both ways\" heading=\"true\" Grid.row=\"0\" Grid.column=\"2\"/>\n"
                "            <Label text=\"Disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"3\"/>\n"
                "            <Label text=\"Bound one way\" heading=\"true\" Grid.row=\"0\" Grid.column=\"4\"/>\n"
                "            <Label text=\"Styled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"5\"/>\n"
                "            <Label text=\"Styled, disabled\" heading=\"true\" Grid.row=\"0\" Grid.column=\"6\"/>\n"
                "\n"
                "            <Label text=\"Date and time\" Grid.row=\"1\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <DateTimePicker onValueChanged=\"#valueChanged\" Grid.row=\"1\" Grid.column=\"1\"/>\n"
                "            <DateTimePicker value=\"${due, twoWay}\" onValueChanged=\"#valueChanged\"\n"
                "               Grid.row=\"1\" Grid.column=\"2\"/>\n"
                "            <DateTimePicker value=\"2026-08-21T09:30Z\" enabled=\"false\" Grid.row=\"1\" Grid.column=\"3\"/>\n"
                "            <DateTimePicker value=\"${due}\" Grid.row=\"1\" Grid.column=\"4\"/>\n"
                "            <DateTimePicker value=\"2026-08-21T09:30Z\" styleClass=\"demo\" onValueChanged=\"#valueChanged\"\n"
                "               Grid.row=\"1\" Grid.column=\"5\"/>\n"
                "            <DateTimePicker value=\"2026-08-21T09:30Z\" styleClass=\"demo\" enabled=\"false\"\n"
                "               Grid.row=\"1\" Grid.column=\"6\"/>\n"
                "\n"
                "            <Label text=\"Day only\" Grid.row=\"2\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <DateTimePicker timeShown=\"false\" value=\"2026-08-21\" onValueChanged=\"#valueChanged\"\n"
                "               Grid.row=\"2\" Grid.column=\"1\"/>\n"
                "            <DateTimePicker timeShown=\"false\" value=\"${due, twoWay}\" onValueChanged=\"#valueChanged\"\n"
                "               Grid.row=\"2\" Grid.column=\"2\"/>\n"
                "            <DateTimePicker timeShown=\"false\" value=\"2026-08-21\" enabled=\"false\"\n"
                "               Grid.row=\"2\" Grid.column=\"3\"/>\n"
                "            <DateTimePicker timeShown=\"false\" value=\"${due}\" Grid.row=\"2\" Grid.column=\"4\"/>\n"
                "            <DateTimePicker timeShown=\"false\" value=\"2026-08-21\" styleClass=\"demo\"\n"
                "               onValueChanged=\"#valueChanged\" Grid.row=\"2\" Grid.column=\"5\"/>\n"
                "            <DateTimePicker timeShown=\"false\" value=\"2026-08-21\" styleClass=\"demo\" enabled=\"false\"\n"
                "               Grid.row=\"2\" Grid.column=\"6\"/>\n"
                "\n"
                "            <Label text=\"Time only\" Grid.row=\"3\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <DateTimePicker dateShown=\"false\" zoneShown=\"false\" value=\"2026-08-21T14:05Z\"\n"
                "               onValueChanged=\"#valueChanged\" Grid.row=\"3\" Grid.column=\"1\"/>\n"
                "            <DateTimePicker dateShown=\"false\" value=\"${due, twoWay}\" onValueChanged=\"#valueChanged\"\n"
                "               Grid.row=\"3\" Grid.column=\"2\"/>\n"
                "            <DateTimePicker dateShown=\"false\" value=\"2026-08-21T14:05Z\" enabled=\"false\"\n"
                "               Grid.row=\"3\" Grid.column=\"3\"/>\n"
                "            <DateTimePicker dateShown=\"false\" value=\"${due}\" Grid.row=\"3\" Grid.column=\"4\"/>\n"
                "            <DateTimePicker dateShown=\"false\" value=\"2026-08-21T14:05Z\" styleClass=\"demo\"\n"
                "               onValueChanged=\"#valueChanged\" Grid.row=\"3\" Grid.column=\"5\"/>\n"
                "            <DateTimePicker dateShown=\"false\" value=\"2026-08-21T14:05Z\" styleClass=\"demo\"\n"
                "               enabled=\"false\" Grid.row=\"3\" Grid.column=\"6\"/>\n"
                "\n"
                "            <Label text=\"Range\" Grid.row=\"4\" Grid.column=\"0\" Grid.verticalAlignment=\"CENTER\"/>\n"
                "            <DateRangePicker onValueChanged=\"#valueChanged\" Grid.row=\"4\" Grid.column=\"1\"/>\n"
                "            <DateRangePicker value=\"${period, twoWay}\" onValueChanged=\"#valueChanged\"\n"
                "               Grid.row=\"4\" Grid.column=\"2\"/>\n"
                "            <DateRangePicker value=\"2026-08-03/2026-08-09\" enabled=\"false\" Grid.row=\"4\" Grid.column=\"3\"/>\n"
                "            <DateRangePicker value=\"${period}\" Grid.row=\"4\" Grid.column=\"4\"/>\n"
                "            <DateRangePicker value=\"2026-08-03/2026-08-09\" presetsShown=\"false\" styleClass=\"demo\"\n"
                "               onValueChanged=\"#valueChanged\" Grid.row=\"4\" Grid.column=\"5\"/>\n"
                "            <DateRangePicker value=\"2026-08-03/2026-08-09\" styleClass=\"demo\" enabled=\"false\"\n"
                "               Grid.row=\"4\" Grid.column=\"6\"/>\n"
                "         </Grid>\n"_s));
}

String DatesPage::calendarDocument() {
   return(frame("Batch 4: calendars"_s,
                "         <Grid rowSpacing=\"6\" columnSpacing=\"16\">\n"
                "            <Label text=\"As made\" Grid.row=\"0\" Grid.column=\"0\"/>\n"
                "            <Label text=\"Day, bound both ways\" Grid.row=\"0\" Grid.column=\"1\"/>\n"
                "            <Label text=\"Range, bound both ways\" Grid.row=\"0\" Grid.column=\"2\"/>\n"
                "            <Label text=\"Bound one way\" Grid.row=\"0\" Grid.column=\"3\"/>\n"
                "            <Label text=\"Styled, disabled\" Grid.row=\"0\" Grid.column=\"4\"/>\n"
                "            <CalendarView onValueChanged=\"#valueChanged\" Grid.row=\"1\" Grid.column=\"0\"/>\n"
                "            <CalendarView date=\"${due, twoWay}\" styleClass=\"demo\" onValueChanged=\"#valueChanged\"\n"
                "               Grid.row=\"1\" Grid.column=\"1\"/>\n"
                "            <CalendarView rangeSelection=\"true\" selectedRange=\"${period, twoWay}\"\n"
                "               onValueChanged=\"#valueChanged\" Grid.row=\"1\" Grid.column=\"2\"/>\n"
                "            <CalendarView date=\"${due}\" Grid.row=\"1\" Grid.column=\"3\"/>\n"
                "            <CalendarView rangeSelection=\"true\" selectedRange=\"2026-08-03/2026-08-09\" styleClass=\"demo\"\n"
                "               enabled=\"false\" Grid.row=\"1\" Grid.column=\"4\"/>\n"
                "         </Grid>\n"_s));
}

String DatesPage::styleSheet() {
   return(
      "DateTimePicker.demo, DateRangePicker.demo {\n"
      "   background-color: rgba(26, 115, 232, 0.10);\n"
      "   border-color: #1a73e8;\n"
      "   border-width: 2px;\n"
      "   color: #1a73e8;\n"
      "}\n"
      "CalendarView.demo {\n"
      "   accent-color: #1e8e3e;\n"
      "   color: #8e5ad6;\n"
      "}\n"_s);
}
} // namespace com::example::ui::declarative
