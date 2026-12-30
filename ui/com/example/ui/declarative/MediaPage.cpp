// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: MediaPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's media and graphics views page: document, resources, registrations, window.
 */
#include "com/example/ui/declarative/MediaPage.hpp"
#include "com/example/ui/declarative/MediaController.hpp"
#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::io::ByteArrayInputStream;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::control::SrishtiWindow;

namespace {
/** A square turning once in two seconds, with a ring round it: a Lottie animation of one shape layer. */
String turningSquare() {
   const String square = "{\"ty\":\"gr\",\"it\":[{\"ty\":\"rc\",\"p\":{\"k\":[0,0]},\"s\":{\"k\":[80,80]},"
                         "\"r\":{\"k\":14}},{\"ty\":\"fl\",\"c\":{\"k\":[0.95,0.55,0.2,1]},\"o\":{\"k\":100}},"
                         "{\"ty\":\"tr\",\"p\":{\"k\":[100,100]},\"r\":{\"a\":1,\"k\":["
                         "{\"t\":0,\"s\":[0],\"o\":{\"x\":[0],\"y\":[0]},\"i\":{\"x\":[1],\"y\":[1]}},"
                         "{\"t\":60,\"s\":[360]}]}}]}"_s;
   const String ring = "{\"ty\":\"gr\",\"it\":[{\"ty\":\"el\",\"p\":{\"k\":[0,0]},\"s\":{\"k\":[170,170]}},"
                       "{\"ty\":\"st\",\"c\":{\"k\":[0.3,0.55,0.85,1]},\"o\":{\"k\":100},\"w\":{\"k\":6}},"
                       "{\"ty\":\"tr\",\"p\":{\"k\":[100,100]}}]}"_s;

   return("{\"v\":\"5.7.0\",\"nm\":\"Turning square\",\"fr\":30,\"ip\":0,\"op\":60,\"w\":200,\"h\":200,"
          "\"layers\":[{\"ty\":4,\"ip\":0,\"op\":60,\"st\":0,\"ks\":{},\"shapes\":["_s + square + ","_s + ring +
          "]}]}"_s);
}
} // namespace

void MediaPage::prepareApplication() {
   static const sbool registered = []() {
                                      Application::setId("com.example.declarativeplayground"_s);
                                      return(true);
                                   }();

   (void)registered;
}

Size MediaPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

void MediaPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
}

Array<subyte> MediaPage::resource(const String& name) {
   if (name.equals("art/turning.json"_s)) {
      return(turningSquare().getBytes());
   }
   if (name.equals("media/clip.mp4"_s)) {
      // Not a video any platform decodes: the view reports it to onError when asked to play, as it would a damaged
      // file, and the page logs it.
      return(("not a real video; the playground shows how a clip that cannot be played is reported"_s).getBytes());
   }
   return(Array<subyte>(null));
}

MarkupLoadOptions MediaPage::options() {
   return(MarkupLoadOptions().withOpener(MarkupLoadOptions::Opener([](String name) {
         const Array<subyte> bytes = resource(name);

         if (bytes.isNull()) {
            return (SafePointer<InputStream>(null));
         }
         return (SafePointer<InputStream>(SafePointer<ByteArrayInputStream>::create(bytes)));
      })));
}

String MediaPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:MediaController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Batch 13: media and graphics views\"\n"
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
      "         <Button text=\"Play video\" onAction=\"#playVideo\"/>\n"
      "         <Button text=\"Pause animations\" onAction=\"#togglePlaying\"/>\n"
      "         <Button text=\"Fly to Paris\" onAction=\"#flyAway\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" spacing=\"8\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\" Column.grow=\"1\">\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <Label text=\"Video from @data/media/clip.mp4\"/>\n"
      "            <VideoView s:id=\"video\" source=\"@data/media/clip.mp4\" muted=\"true\" onEnded=\"#videoEnded\"\n"
      "                       onError=\"#videoFailed\" Column.grow=\"1\"/>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <Label text=\"Camera, none opened\"/>\n"
      "            <CameraView s:id=\"camera\" mirrored=\"true\" Column.grow=\"1\"/>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <Label text=\"Lottie from @data/art/turning.json\"/>\n"
      "            <LottieView s:id=\"lottie\" composition=\"@data/art/turning.json\" looping=\"true\"\n"
      "                        playing=\"${animating, twoWay}\" progress=\"${position, twoWay}\"\n"
      "                        Column.grow=\"1\"/>\n"
      "            <Slider s:id=\"position\" minimum=\"0\" maximum=\"1\" value=\"${position, twoWay}\"\n"
      "                    accessibleName=\"Animation position\"/>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <Label text=\"Particles\"/>\n"
      "            <ParticleView s:id=\"particles\" playing=\"true\" Column.grow=\"1\">\n"
      "               <ParticleView.system>\n"
      "                  <ParticleSystem maximumParticles=\"300\">\n"
      "                     <ParticleSystem.emitters>\n"
      "                        <Emitter point=\"120 110\" rate=\"40\" lifespan=\"1.6\" lifespanVariation=\"0.4\"\n"
      "                                 speed=\"70\" speedVariation=\"20\" direction=\"270\" directionSpread=\"35\"\n"
      "                                 startSize=\"6\" endSize=\"1\" sizeVariation=\"0.3\"\n"
      "                                 startColor=\"#FFB000\" endColor=\"#00E05020\"/>\n"
      "                     </ParticleSystem.emitters>\n"
      "                     <ParticleSystem.affectors>\n"
      "                        <Affector s:factory=\"gravity\" degrees=\"90\" acceleration=\"60\"/>\n"
      "                     </ParticleSystem.affectors>\n"
      "                  </ParticleSystem>\n"
      "               </ParticleView.system>\n"
      "            </ParticleView>\n"
      "         </Column>\n"
      "      </Row>\n"
      "      <Row spacing=\"8\" Column.grow=\"1\">\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <Label text=\"Graphics scene: drag the card\"/>\n"
      "            <GraphicsView s:id=\"graphics\" rubberBandEnabled=\"true\" Column.grow=\"1\">\n"
      "               <GraphicsView.scene>\n"
      "                  <GraphicsScene sceneRect=\"0 0 300 200\">\n"
      "                     <GraphicsScene.items>\n"
      "                        <RectangleItem name=\"card\" rect=\"0 0 120 60\" cornerRadius=\"8\" fill=\"#3D7AB8\"\n"
      "                                       position=\"20 20\" selectable=\"true\" movable=\"true\">\n"
      "                           <RectangleItem.children>\n"
      "                              <TextItem text=\"Card\" color=\"#FFFFFF\" position=\"12 20\"/>\n"
      "                           </RectangleItem.children>\n"
      "                        </RectangleItem>\n"
      "                        <EllipseItem name=\"dot\" rect=\"0 0 40 40\" position=\"190 40\" fill=\"#E0662F\"\n"
      "                                     selectable=\"true\" movable=\"true\"/>\n"
      "                        <LineItem name=\"rule\" start=\"20 110\" end=\"280 110\"/>\n"
      "                     </GraphicsScene.items>\n"
      "                  </GraphicsScene>\n"
      "               </GraphicsView.scene>\n"
      "            </GraphicsView>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <Label text=\"3D scene: drag to orbit, press a node\"/>\n"
      "            <SceneView3D s:id=\"scene3d\" yaw=\"30\" pitch=\"25\" distance=\"5\" target=\"0 0.4 0\"\n"
      "                         nodeHandler=\"#nodePicked\" Column.grow=\"1\">\n"
      "               <SceneView3D.scene>\n"
      "                  <Scene>\n"
      "                     <Scene.lights>\n"
      "                        <Light s:factory=\"ambient\" color=\"#FFFFFF\" intensity=\"0.35\"/>\n"
      "                        <Light s:factory=\"directional\" direction=\"-1 -2 -1\" color=\"#FFFFFF\"\n"
      "                               intensity=\"0.9\"/>\n"
      "                     </Scene.lights>\n"
      "                     <Scene.nodes>\n"
      "                        <SceneNode name=\"crate\" position=\"0 0.5 0\" yaw=\"30\" pitch=\"0\" roll=\"0\">\n"
      "                           <SceneNode.mesh><Mesh s:factory=\"cube\" size=\"1\"/></SceneNode.mesh>\n"
      "                           <SceneNode.material><Material s:factory=\"colored\" color=\"#C08040\"/>"
      "</SceneNode.material>\n"
      "                        </SceneNode>\n"
      "                        <SceneNode name=\"floor\">\n"
      "                           <SceneNode.mesh><Mesh s:factory=\"plane\" width=\"4\" depth=\"4\"/></SceneNode.mesh>\n"
      "                           <SceneNode.material><Material s:factory=\"shaded\" color=\"#7F8A99\" specular=\"0.2\"\n"
      "                                               shininess=\"8\"/></SceneNode.material>\n"
      "                        </SceneNode>\n"
      "                     </Scene.nodes>\n"
      "                  </Scene>\n"
      "               </SceneView3D.scene>\n"
      "            </SceneView3D>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <Label text=\"Map: centre and zoom bound both ways\"/>\n"
      "            <MapView s:id=\"map\" center=\"${center, twoWay}\" zoomLevel=\"${zoom, twoWay}\"\n"
      "                     markerHandler=\"#markerChosen\" Column.grow=\"1\">\n"
      "               <MapView.tileSource>\n"
      "                  <TileSource s:factory=\"of\" name=\"Drawn tiles\" loader=\"#loadTile\"/>\n"
      "               </MapView.tileSource>\n"
      "               <MapView.markers>\n"
      "                  <MapMarker s:factory=\"labelled\" position=\"17.385 78.4867\" label=\"Hyderabad\"/>\n"
      "                  <MapMarker s:factory=\"labelled\" position=\"48.8566 2.3522\" label=\"Paris\"/>\n"
      "               </MapView.markers>\n"
      "               <MapView.polylines>\n"
      "                  <MapPolyline s:factory=\"drawn\" points=\"17.385 78.4867, 48.8566 2.3522\" color=\"#D04020\"\n"
      "                               width=\"3\"/>\n"
      "               </MapView.polylines>\n"
      "               <MapView.polygons>\n"
      "                  <MapPolygon s:factory=\"filled\" ring=\"16.5 77.5, 18.3 77.5, 18.3 79.5, 16.5 79.5\"\n"
      "                              fill=\"#3070D040\" outline=\"#3070D0\" width=\"2\"/>\n"
      "                  <MapPolygon s:factory=\"around\" ring=\"48.0 1.5, 49.5 1.5, 49.5 3.2, 48.0 3.2\"/>\n"
      "               </MapView.polygons>\n"
      "            </MapView>\n"
      "         </Column>\n"
      "      </Row>\n"
      "      <Row spacing=\"8\" Column.grow=\"1\">\n"
      "         <Column spacing=\"4\" Row.grow=\"1.4\">\n"
      "            <Label text=\"Diagram: selection bound both ways\"/>\n"
      "            <DiagramView s:id=\"diagram\" selectedNodeId=\"${node, twoWay}\" arrangement=\"LEFT_RIGHT\"\n"
      "                         layerSpacing=\"96\" navigable=\"true\"\n"
      "                         Column.grow=\"1\">\n"
      "               <DiagramView.nodes>\n"
      "                  <DiagramNode id=\"draft\" text=\"Draft\" shape=\"ROUNDED\"/>\n"
      "                  <DiagramNode id=\"review\" text=\"Review\" detail=\"two approvals\"/>\n"
      "                  <DiagramNode id=\"done\" text=\"Published\" shape=\"ELLIPSE\"/>\n"
      "               </DiagramView.nodes>\n"
      "               <DiagramView.edges>\n"
      "                  <DiagramEdge from=\"draft\" to=\"review\"/>\n"
      "                  <DiagramEdge from=\"review\" to=\"done\" label=\"approved\"/>\n"
      "               </DiagramView.edges>\n"
      "            </DiagramView>\n"
      "         </Column>\n"
      "         <Column spacing=\"4\" Row.grow=\"1\">\n"
      "            <TextField s:id=\"typed\" placeholder=\"The keyboard types here\" accessibleName=\"Typed text\"/>\n"
      "            <VirtualKeyboard s:id=\"keys\" currentLayoutIndex=\"${layout, twoWay}\" shifted=\"${shift, twoWay}\"\n"
      "                             target=\"$typed\" keyHandler=\"#keyPressed\" Column.grow=\"1\">\n"
      "               <VirtualKeyboard.layouts>\n"
      "                  <VirtualKeyboardLayout s:factory=\"englishUs\"/>\n"
      "                  <VirtualKeyboardLayout s:factory=\"symbols\"/>\n"
      "               </VirtualKeyboard.layouts>\n"
      "            </VirtualKeyboard>\n"
      "         </Column>\n"
      "      </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String MediaPage::styleSheet() {
   return(
      "VideoView, CameraView { border-color: #00897b; border-width: 2px; }\n"
      "LottieView, ParticleView { background-color: #80808040; border-color: #9c64d6; border-width: 2px; }\n"
      "GraphicsView, SceneView3D { border-color: #fb8c00; border-width: 2px; }\n"
      "MapView { border-color: #1e88e5; border-width: 2px; }\n"
      "DiagramView { color: #1e88e5; border-color: #7cb342; border-width: 2px; }\n"
      "VirtualKeyboard { color: #e0662f; border-color: #7cb342; border-width: 2px; }\n"
      // A declared colour is the sheet's in every state, so the sheet says what disabled words look like.
      "DiagramView:disabled, VirtualKeyboard:disabled { color: #8a8a8a; }\n"_s);
}
} // namespace com::example::ui::declarative
