// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartAxesPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's chart axes page: document, registrations, window.
 */

#include "com/example/ui/declarative/ChartAxesPage.hpp"
#include "com/example/ui/declarative/ChartAxesController.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::control::SrishtiWindow;

void ChartAxesPage::prepareApplication() {
   static const sbool registered = []() {
                                      Application::setId("com.example.declarativeplayground"_s);
                                      return(true);
                                   }();

   (void)registered;
}

Size ChartAxesPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

void ChartAxesPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
}

// The dates are the first week of January 2026, in milliseconds since the epoch, one point a day; the axis runs half a
// day either side, so the first and last points are drawn whole.
String ChartAxesPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:ChartAxesController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Chart axes and series\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"8\" Column.margin=\"12 16\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable matrix\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Reduced motion\" onAction=\"#toggleReducedMotion\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "         <Button s:id=\"addPoint\" text=\"Add point\" onAction=\"#addPoint\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" spacing=\"8\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\" Column.grow=\"1\" Column.shrink=\"0\">\n"
      "         <Chart s:id=\"categoryChart\" title=\"Category axis\" Row.grow=\"1\">\n"
      "            <Chart.xAxis><CategoryAxis title=\"Quarter\" categories=\"Q1; Q2; Q3; Q4\"/></Chart.xAxis>\n"
      "            <Chart.series><BarSeries name=\"Sales\" values=\"4 7 5 9\" barWidth=\"0.6\"/></Chart.series>\n"
      "         </Chart>\n"
      "         <Chart s:id=\"dateChart\" title=\"Date axis\" Row.grow=\"1\">\n"
      "            <Chart.xAxis>\n"
      "               <DateTimeAxis startMillis=\"1767182400000\" endMillis=\"1767787200000\" tickTarget=\"7\"\n"
      "                             labelFormatter=\"#dayLabel\"/>\n"
      "            </Chart.xAxis>\n"
      "            <Chart.series>\n"
      "               <ScatterSeries name=\"Visits\" markerSize=\"6\"\n"
      "                              xs=\"1767225600000 1767312000000 1767398400000 1767484800000 1767571200000\n"
      "                                  1767657600000 1767744000000\" ys=\"12 15 9 18 21 17 24\"/>\n"
      "            </Chart.series>\n"
      "         </Chart>\n"
      "         <Chart s:id=\"logChart\" title=\"Logarithmic axis\" Row.grow=\"1\">\n"
      "            <Chart.xAxis><NumericAxis minimum=\"0\" maximum=\"6\"/></Chart.xAxis>\n"
      "            <Chart.yAxis>\n"
      "               <LogarithmicAxis base=\"10\" minimum=\"1\" maximum=\"100000\" labelFormatter=\"#thousands\"/>\n"
      "            </Chart.yAxis>\n"
      "            <Chart.series>\n"
      "               <ScatterSeries name=\"Downloads\" markerSize=\"6\" xs=\"1 2 3 4 5\""
      " ys=\"3 40 600 9000 60000\"/>\n"
      "            </Chart.series>\n"
      "         </Chart>\n"
      "      </Row>\n"
      "      <Row spacing=\"8\" Column.grow=\"1\">\n"
      "         <Chart s:id=\"histogramChart\" title=\"Histogram\" Row.grow=\"1\">\n"
      "            <Chart.series>\n"
      "               <HistogramSeries name=\"Response time\" binCount=\"8\"\n"
      "                                values=\"12 15 14 18 22 19 25 31 28 17 16 21 24 13 19 20 26 30 35 18\"/>\n"
      "            </Chart.series>\n"
      "         </Chart>\n"
      "         <Chart3D s:id=\"scatter3D\" title=\"Scatter in 3D\" Row.grow=\"1\">\n"
      "            <Chart3D.series>\n"
      "               <Scatter3DSeries name=\"Samples\" markerSize=\"5\" xs=\"1 2 3 4 5 2 4\" ys=\"3 5 2 6 4 1 3\"\n"
      "                                zs=\"2 4 5 1 3 3 2\"/>\n"
      "            </Chart3D.series>\n"
      "         </Chart3D>\n"
      "         <Chart3D s:id=\"surface\" title=\"Surface\" Row.grow=\"1\">\n"
      "            <Chart3D.series>\n"
      "               <Surface3DSeries name=\"Height\" wireframeShown=\"true\" xs=\"0 1 2 3\" zs=\"0 1 2\"\n"
      "                                heights=\"1 2 3 2; 2 3 4 3; 1 2 2 1\"/>\n"
      "            </Chart3D.series>\n"
      "         </Chart3D>\n"
      "      </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String ChartAxesPage::styleSheet() {
   return(
      "Chart, Chart3D { background-color: #80808018; border-color: #1e88e5; border-width: 2px; color: #1e88e5; }\n"
      "Chart:disabled, Chart3D:disabled { color: #8a8a8a; }\n"_s);
}
} // namespace com::example::ui::declarative
