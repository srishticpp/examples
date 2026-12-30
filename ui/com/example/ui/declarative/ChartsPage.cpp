// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartsPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's charts page: document, registrations, window.
 */
#include "com/example/ui/declarative/ChartsPage.hpp"
#include "com/example/ui/declarative/ChartsController.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::Application;
using com::srishticpp::ui::control::SrishtiWindow;

void ChartsPage::prepareApplication() {
   static const sbool registered = []() {
                                      Application::setId("com.example.declarativeplayground"_s);
                                      return(true);
                                   }();

   (void)registered;
}

Size ChartsPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

void ChartsPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
}

String ChartsPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:ChartsController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 14: charts\"\n"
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
      "         <Button text=\"Add reading\" onAction=\"#addReading\"/>\n"
      "         <Button text=\"Shuffle data\" onAction=\"#shuffle\"/>\n"
      "         <Button text=\"Gauge style\" onAction=\"#nextGaugeStyle\"/>\n"
      "         <Label text=\"CPU\"/>\n"
      "         <Slider s:id=\"cpu\" minimum=\"0\" maximum=\"100\" value=\"${cpu, twoWay}\" accessibleName=\"CPU\"\n"
      "                 Row.grow=\"1\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" spacing=\"8\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\" Column.grow=\"1\">\n"
      // Every series and every chart's data is bound to the controller: a series in a slot is bound on its own
      // element, and the bars follow a list model, so a reading added is one bar more and nothing is read again.
      "         <Chart s:id=\"chart\" title=\"Load by hour\" zoomEnabled=\"true\" panEnabled=\"true\"\n"
      "                zoomAxes=\"HORIZONTAL\" Row.grow=\"2\">\n"
      "            <Chart.yAxis>\n"
      "               <NumericAxis minimum=\"0\" maximum=\"100\" tickTarget=\"5\" labelFormatter=\"#percent\"/>\n"
      "            </Chart.yAxis>\n"
      "            <Chart.series>\n"
      "               <LineSeries name=\"CPU\" values=\"${history}\" markersShown=\"true\"/>\n"
      "               <AreaSeries name=\"Memory\" points=\"${memory}\" fillOpacity=\"0.3\"/>\n"
      "               <BarSeries name=\"Disk\" model=\"${disk}\" barWidth=\"0.5\"/>\n"
      "               <ScatterSeries name=\"Spikes\" points=\"${samples}\" weights=\"${sizes}\"\n"
      "                              maximumBubbleSize=\"24\"/>\n"
      "            </Chart.series>\n"
      "            <Chart.annotations>\n"
      "               <ChartAnnotation s:factory=\"horizontalLine\" value=\"80\" label=\"Budget\"/>\n"
      "            </Chart.annotations>\n"
      "         </Chart>\n"
      "         <Chart s:id=\"spread\" title=\"Latency\" Row.grow=\"1\">\n"
      "            <Chart.series>\n"
      "               <HistogramSeries name=\"Requests\" values=\"${latencies}\" binCount=\"4\"/>\n"
      "            </Chart.series>\n"
      "         </Chart>\n"
      "         <Chart3D s:id=\"solid\" title=\"Units by region\" zoom=\"${nearness, twoWay}\" Row.grow=\"1\">\n"
      "            <Chart3D.series>\n"
      "               <Bar3DSeries name=\"Units\" values=\"${units}\" rowLabels=\"2024; 2025; 2026\"\n"
      "                            columnLabels=\"North; South; East\"/>\n"
      "               <Scatter3DSeries name=\"Targets\" points=\"${cloud}\"/>\n"
      "               <Surface3DSeries name=\"Trend\" xs=\"${across}\" zs=\"${depth}\" heights=\"${heights}\"/>\n"
      "            </Chart3D.series>\n"
      "         </Chart3D>\n"
      "         <Gauge s:id=\"gauge\" title=\"CPU\" value=\"${cpu}\" style=\"NEEDLE\" unit=\"%%\" Row.grow=\"1\"/>\n"
      "      </Row>\n"
      "      <Row spacing=\"8\" Column.grow=\"1\">\n"
      "         <PieChart s:id=\"pie\" title=\"Browsers\" names=\"${browsers}\" values=\"${shares}\"\n"
      "                   holeRatio=\"0.5\" centreText=\"100%\" legendPosition=\"END\" Row.grow=\"1\"/>\n"
      "         <PolarChart s:id=\"polar\" title=\"Wind\" seriesNames=\"Gusts; Mean\" seriesPoints=\"${wind}\"\n"
      "                     radialMaximum=\"30\" angularStep=\"45\" angleLabelFormatter=\"#percent\"\n"
      "                     Row.grow=\"1\"/>\n"
      "         <RadarChart s:id=\"radar\" title=\"Fit\" categories=\"Speed; Range; Cost; Comfort; Space\"\n"
      "                     seriesNames=\"Model A; Model B\" seriesValues=\"${scores}\" maximum=\"5\"\n"
      "                     ringCount=\"5\" Row.grow=\"1\"/>\n"
      "         <Sparkline s:id=\"spark\" values=\"${history}\" filled=\"true\" extremesShown=\"true\" Row.grow=\"1\"/>\n"
      "         <Treemap s:id=\"tiles\" title=\"Disk use\" names=\"${folders}\" values=\"${sizesOnDisk}\"\n"
      "                  Row.grow=\"1\"/>\n"
      "      </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String ChartsPage::styleSheet() {
   return(
      "Chart, Chart3D { background-color: #80808018; border-color: #1e88e5; border-width: 2px; color: #1e88e5; }\n"
      "Gauge, Sparkline { border-color: #00897b; border-width: 2px; color: #00897b; }\n"
      "PieChart, PolarChart, RadarChart, Treemap { border-color: #fb8c00; border-width: 2px; color: #e0662f; }\n"
      // A declared colour is the sheet's in every state, so the sheet says what disabled words look like.
      "Chart:disabled, Chart3D:disabled, Gauge:disabled, PieChart:disabled, PolarChart:disabled,\n"
      "RadarChart:disabled, Treemap:disabled { color: #8a8a8a; }\n"_s);
}
} // namespace com::example::ui::declarative
