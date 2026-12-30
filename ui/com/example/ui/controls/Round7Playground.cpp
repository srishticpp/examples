// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for the round 7 map view and Lottie playback.
//
// Map: a MapView over tiles this program draws itself -- no network -- each level its own colour and each tile
// chequered, arriving after a short delay so the coarser tile that stands in while one loads can be seen. Fly to a
// city, show the world, add markers, a route and an area, press a marker, leave some tiles out, reload, change the
// size of the tile cache, and disable the map. Lottie: four built-in animations played in a LottieView, with play,
// pause and stop, looping, speed, a scrubber that follows playback, reduced motion, and the features an animation uses
// that are not drawn. Every action is written to the log at the bottom (the map's position is shown above the map
// instead), and each tab's Reset puts it back as it started.
#include "com/srishticpp/image/Color.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageFormat.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/PixelFormat.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/ui/animation/Animator.hpp"
#include "com/srishticpp/ui/animation/lottie/LottieComposition.hpp"
#include "com/srishticpp/ui/control/LottieView.hpp"
#include "com/srishticpp/ui/map/MapView.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::map;
using com::srishticpp::ui::animation::Animator;
using com::srishticpp::ui::animation::lottie::LottieComposition;

namespace com::example::ui::controls {
namespace {
Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
   return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
}

/**
 * Centred in its row at its own height. A row stretches its children to the tallest by default, and a check box
 * asks for more height than a button, so a row with a check box in it had taller buttons than a row without.
 */
void centreInRow(SafePointer<Component> child) {
   child->setLayoutParameters(child->layoutParameters().withAlignment(LayoutParameters::Alignment::STRETCH,
                                                                      LayoutParameters::Alignment::CENTER));
}

SafePointer<Button> button(const String& text, Function<void()> action) {
   SafePointer<Button> made = SafePointer<Button>::create(text);

   (void)made->addEventListener(EventType::ACTION, onEvent(action));
   centreInRow(made);
   return(made);
}

SafePointer<Row> row() {
   return(SafePointer<Row>::create(8.0_sd));
}

// ========== Tiles drawn by the program ==========

/** A colour for each level, round the colour wheel, so the level a tile comes from shows. */
com::srishticpp::image::Color levelColour(sint level, sbool dark) {
   const sdouble hue       = static_cast<sdouble>((level * 47_si) % 360_si) / 60.0_sd;
   const sint    part      = static_cast<sint>(hue);
   const sdouble along     = hue - static_cast<sdouble>(part);
   const sdouble low       = dark ? 0.35_sd : 0.55_sd;
   const sdouble high      = dark ? 0.70_sd : 0.95_sd;
   const sdouble up        = low + (high - low) * along;
   const sdouble down      = high - (high - low) * along;
   const sdouble rgb[6][3] = { { high, up,   low  }, { down, high, low  }, { low,  high, up   },
      { low,  down, high }, { up,   low,  high }, { high, low,  down } };

   return(com::srishticpp::image::Color::of(rgb[part][0], rgb[part][1], rgb[part][2]));
}

/**
 * A source of tiles drawn here: chequered in each level's colour, after a delay a server might take. With @p gaps,
 * one tile in five past level 3 is not there, to show what a source without a tile looks like.
 */
TileSource drawnTiles(sbool gaps) {
   return(TileSource(gaps ? "Drawn tiles with gaps"_s : "Drawn tiles"_s,
                     Function<Array<subyte>(TileKey)>([gaps](TileKey key) {
            Thread::sleep(40_sl + static_cast<slong>((key.x() * 7_si + key.y() * 13_si) % 80_si));
            if (gaps && key.level() > 3_si && (key.x() + 2_si * key.y()) % 5_si == 0_si) {
               return (Array<subyte>(null));
            }
            const sbool dark = (key.x() + key.y()) % 2_si == 0_si;

            return (com::srishticpp::image::ImageIO::encode(
                       com::srishticpp::image::Image::filled(256_si, 256_si, com::srishticpp::image::PixelFormat::RGBA8,
                                                             levelColour(key.level(), dark)),
                       com::srishticpp::image::ImageFormat::Png));
         })).withLevels(0_si, 16_si).withAttribution("Tiles drawn by the playground"_s));
}

// ========== Lottie animations ==========

/** A keyframe at @p t easing out slowly and in slowly, of @p value (a JSON array's contents). */
String easedKey(sint t, const String& value) {
   return("{\"t\":"_s + String::valueOf(t) + ",\"s\":["_s + value +
          "],\"o\":{\"x\":[0.4],\"y\":[0]},\"i\":{\"x\":[0.6],\"y\":[1]}}"_s);
}

String endKey(sint t, const String& value) {
   return("{\"t\":"_s + String::valueOf(t) + ",\"s\":["_s + value + "]}"_s);
}

String animation(const String& name, const String& layers, const String& assets = String::EMPTY) {
   return("{\"v\":\"5.7.0\",\"nm\":\""_s + name + "\",\"fr\":30,\"ip\":0,\"op\":60,\"w\":200,\"h\":200,"
          "\"assets\":["_s + assets + "],\"layers\":["_s + layers + "]}"_s);
}

String shapeLayer(const String& shapes, const String& extra = String::EMPTY) {
   return("{\"ty\":4,\"ip\":0,\"op\":60,\"st\":0,"_s + extra + "\"ks\":{},\"shapes\":["_s + shapes + "]}"_s);
}

/** Three dots that swell in turn. */
String pulsingDots() {
   String dots;

   for (sint i = 0_si; i < 3_si; ++i) {
      const sint   start = i * 10_si;
      const String scale = "{\"a\":1,\"k\":["_s + easedKey(start, "60,60"_s) + ","_s +
                           easedKey(start + 15_si, "120,120"_s) + ","_s + easedKey(start + 30_si, "60,60"_s) + ","_s +
                           endKey(60_si, "60,60"_s) + "]}"_s;

      dots = dots + (i == 0_si ? String::EMPTY : ","_s) +
             "{\"ty\":\"gr\",\"it\":[{\"ty\":\"el\",\"p\":{\"k\":[0,0]},\"s\":{\"k\":[30,30]}},"
             "{\"ty\":\"fl\",\"c\":{\"k\":[0.18,0.46,0.92,1]},\"o\":{\"k\":100}},"
             "{\"ty\":\"tr\",\"p\":{\"k\":["_s + String::valueOf(55_si + i * 45_si) + ",100]},\"s\":"_s + scale +
             "}]}"_s;
   }
   return(animation("Pulsing dots"_s, shapeLayer(dots)));
}

/** A ball that falls, squashes and rises, over a shadow that grows as it nears. */
String bouncingBall() {
   const String ball = "{\"ty\":\"gr\",\"it\":[{\"ty\":\"el\",\"p\":{\"k\":[0,0]},\"s\":{\"k\":[40,40]}},"
                       "{\"ty\":\"gf\",\"t\":2,\"s\":{\"k\":[-6,-8]},\"e\":{\"k\":[20,0]},\"o\":{\"k\":100},"
                       "\"g\":{\"p\":2,\"k\":{\"k\":[0,1,0.62,0.3,1,0.75,0.2,0.05]}}},"
                       "{\"ty\":\"tr\",\"p\":{\"a\":1,\"k\":["_s +
                       "{\"t\":0,\"s\":[100,40],\"o\":{\"x\":[0.55],\"y\":[0]},\"i\":{\"x\":[0.9],\"y\":[1]}},"_s +
                       "{\"t\":28,\"s\":[100,150],\"o\":{\"x\":[0.1],\"y\":[0]},\"i\":{\"x\":[0.45],\"y\":[1]}},"_s +
                       endKey(60_si, "100,40"_s) + "]},\"s\":{\"a\":1,\"k\":["_s + endKey(26_si, "100,100"_s) +
                       ","_s + endKey(30_si, "120,80"_s) + ","_s + endKey(34_si, "100,100"_s) + "]}}]}"_s;
   const String shadow = "{\"ty\":\"gr\",\"it\":[{\"ty\":\"el\",\"p\":{\"k\":[0,0]},\"s\":{\"k\":[60,12]}},"
                         "{\"ty\":\"fl\",\"c\":{\"k\":[0,0,0,1]},\"o\":{\"k\":25}},"
                         "{\"ty\":\"tr\",\"p\":{\"k\":[100,176]},\"s\":{\"a\":1,\"k\":["_s +
                         easedKey(0_si, "40,40"_s) + ","_s + easedKey(28_si, "100,100"_s) + ","_s +
                         endKey(60_si, "40,40"_s) + "]}}]}"_s;

   return(animation("Bouncing ball"_s, shapeLayer(ball + ","_s + shadow)));
}

/** A rounded square turning once, shaded by a gradient, inside a star outline. */
String turningSquare() {
   const String square = "{\"ty\":\"gr\",\"it\":[{\"ty\":\"rc\",\"p\":{\"k\":[0,0]},\"s\":{\"k\":[80,80]},"
                         "\"r\":{\"k\":14}},{\"ty\":\"gf\",\"t\":1,\"s\":{\"k\":[-40,-40]},\"e\":{\"k\":[40,40]},"
                         "\"o\":{\"k\":100},\"g\":{\"p\":3,\"k\":{\"k\":[0,0.95,0.3,0.4,0.5,0.95,0.75,0.2,"
                         "1,0.3,0.7,0.95]}}},{\"ty\":\"tr\",\"p\":{\"k\":[100,100]},\"r\":{\"a\":1,\"k\":["
                         "{\"t\":0,\"s\":[0],\"o\":{\"x\":[0],\"y\":[0]},\"i\":{\"x\":[1],\"y\":[1]}},"
                         "{\"t\":60,\"s\":[360]}]}}]}"_s;
   const String star = "{\"ty\":\"gr\",\"it\":[{\"ty\":\"sr\",\"sy\":1,\"pt\":{\"k\":8},\"p\":{\"k\":[0,0]},"
                       "\"or\":{\"k\":88},\"ir\":{\"k\":74},\"r\":{\"k\":0}},{\"ty\":\"st\",\"c\":{\"k\":"
                       "[0.4,0.4,0.45,1]},\"o\":{\"k\":100},\"w\":{\"k\":2}},{\"ty\":\"tr\",\"p\":{\"k\":[100,100]}}]}"_s;

   return(animation("Turning square"_s, shapeLayer(square + ","_s + star)));
}

/** A circle with a mask and a trim path: drawn, but with what is not drawn named. */
String withUnsupported() {
   const String circle = "{\"ty\":\"gr\",\"it\":[{\"ty\":\"el\",\"p\":{\"k\":[100,100]},\"s\":{\"k\":[120,120]}},"
                         "{\"ty\":\"tm\",\"s\":{\"k\":0},\"e\":{\"k\":60},\"o\":{\"k\":0}},"
                         "{\"ty\":\"st\",\"c\":{\"k\":[0.85,0.25,0.3,1]},\"o\":{\"k\":100},\"w\":{\"k\":10}}]}"_s;

   return(animation("Not everything drawn"_s, shapeLayer(circle, "\"masksProperties\":[{\"mode\":\"a\"}],"_s)));
}

// ========== The map tab ==========

SafePointer<Component> mapPane(SafePointer<LogView> log) {
   SafePointer<Column>   pane     = SafePointer<Column>::create(8.0_sd);
   SafePointer<MapView>  map      = SafePointer<MapView>::create();
   SafePointer<Label>    position = SafePointer<Label>::create(String::EMPTY);
   SafePointer<CheckBox> gaps     = SafePointer<CheckBox>::create("Leave some tiles out"_s);
   const GeoPoint        hyderabad(17.385_sd, 78.4867_sd);
   const GeoPoint        london(51.5072_sd, -0.1276_sd);
   const GeoPoint        tokyo(35.6762_sd, 139.6503_sd);
   const GeoPoint        sydney(-33.8688_sd, 151.2093_sd);
   const GeoPoint        newYork(40.7128_sd, -74.0060_sd);

   centreInRow(gaps);
   map->setTileSource(drawnTiles(false));
   map->setLayoutParameters(map->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   map->setMarkerHandler(Function<void(MapMarker)>([log](MapMarker pressed) mutable {
            // An unlabelled marker is named by its id, so the log never reads "pressed:  at".
            log->append(String::format("Marker pressed: {} at {:.4f}, {:.4f}"_s,
                                       pressed.label().isEmpty() ? "\""_s + pressed.id() + "\" (no label)"_s :
                                       pressed.label(), pressed.position().latitude(),
                                       pressed.position().longitude()));
         }));
   WeakPointer<Label>   shown(position);
   WeakPointer<MapView> weakMap(map);

   // Both held weakly: the navigator belongs to the map, so a listener holding the map would keep the map that holds
   // it, and the label is the map's neighbour in the same pane.
   (void)map->navigator().addChangeListener(Function<void(ViewportNavigator)>([shown, weakMap](ViewportNavigator)
                                                                              mutable {
            SafePointer<Label>   label   = shown.lock();
            SafePointer<MapView> watched = weakMap.lock();

            if (label && watched) {
               label->setText(String::format("Centre {:.4f}, {:.4f} - level {:.2f} - Page Down/Up steps through the markers, Enter "
                                             "presses one"_s, watched->center().latitude(),
                                             watched->center().longitude(), watched->zoomLevel()));
            }
         }));
   position->setText("Drag to pan, wheel to zoom; with the map focused, +/- and arrows, Page Down/Up for markers, Enter to press"_s);
   Function<void(String, GeoPoint, sdouble)> fly([map, log](String name, GeoPoint place, sdouble level) mutable {
                                                 map->setCenter(place);
                                                 map->setZoomLevel(level);
                                                 log->append(String::format("Flew to {}: level {:.1f}"_s, name, map->zoomLevel()));
            });
   SafePointer<Row> places = row();

   places->addChild(button("Hyderabad"_s, Function<void()>([fly, hyderabad]() mutable {
            fly.apply("Hyderabad"_s, hyderabad, 11.0_sd);
         })));
   places->addChild(button("London"_s, Function<void()>([fly, london]() mutable {
            fly.apply("London"_s, london, 10.0_sd);
         })));
   places->addChild(button("Tokyo"_s, Function<void()>([fly, tokyo]() mutable {
            fly.apply("Tokyo"_s, tokyo, 9.0_sd);
         })));
   places->addChild(button("World"_s, Function<void()>([map, log]() mutable {
            map->showRegion(GeoPoint(-60.0_sd, -180.0_sd), GeoPoint(75.0_sd, 180.0_sd));
            log->append(String::format("The world: level {:.2f}"_s, map->zoomLevel()));
         })));
   places->addChild(button("Where am I?"_s, Function<void()>([map, log]() mutable {
            log->append(String::format("Centre {:.4f}, {:.4f}, level {:.2f}, {} tile(s) loading, cache {}"_s,
                                       map->center().latitude(), map->center().longitude(), map->zoomLevel(),
                                       map->pendingTileCount(), map->tileCacheSize()));
         })));
   SafePointer<Row> overlays = row();

   overlays->addChild(button("Add cities"_s, Function<void()>([map, log, hyderabad, london, tokyo, sydney,
                                                               newYork]() mutable {
            const Array<MapMarker> cities = Array<MapMarker>::of(
               MapMarker(hyderabad).withLabel("Hyderabad"_s).withId("hyd"_s),
               MapMarker(london).withLabel("London"_s).withId("lon"_s),
               MapMarker(tokyo).withLabel("Tokyo"_s).withId("tyo"_s).withColor(Color::of(0.85_sd, 0.2_sd, 0.25_sd)),
               MapMarker(sydney).withLabel("Sydney"_s).withId("syd"_s),
               MapMarker(newYork).withId("nyc"_s)); // unlabelled

            // Pressed twice, the cities are not stacked twice over: each earlier copy is taken off first.
            for (const MapMarker& city : cities) {
               (void)map->removeMarker(city);
               map->addMarker(city);
            }
            log->append(String::format("{} marker(s)"_s, map->markers().length()));
         })));
   overlays->addChild(button("Add route"_s, Function<void()>([map, log, london, hyderabad, tokyo]() mutable {
            const MapPolyline route = MapPolyline(Array<GeoPoint>::of(london, hyderabad, tokyo)).withWidth(4.0_sd);

            (void)map->removePolyline(route);   // pressed again, one route still
            map->addPolyline(route);
            log->append("Route London - Hyderabad - Tokyo"_s);
         })));
   overlays->addChild(button("Add area"_s, Function<void()>([map, log]() mutable {
            const MapPolygon deccan(Array<GeoPoint>::of(GeoPoint(19.5_sd, 74.0_sd), GeoPoint(19.0_sd, 81.0_sd),
                                                        GeoPoint(13.5_sd, 80.0_sd), GeoPoint(14.0_sd, 75.0_sd)));
            const MapPolygon shaded = deccan.withFill(Color::of(0.1_sd, 0.6_sd, 0.3_sd, 0.3_sd))
                                      .withOutline(Color::of(0.1_sd, 0.5_sd, 0.25_sd), 2.0_sd);

            // Pressed again, one area still: a translucent fill stacked on itself grew darker with every press.
            (void)map->removePolygon(shaded);
            map->addPolygon(shaded);
            log->append(String::format("Area added; Hyderabad inside it: {}"_s,
                                       deccan.contains(GeoPoint(17.385_sd, 78.4867_sd))));
         })));
   overlays->addChild(button("Clear"_s, Function<void()>([map, log]() mutable {
            map->clearOverlays();
            log->append("Overlays cleared"_s);
         })));
   overlays->addChild(button("Reload tiles"_s, Function<void()>([map, log]() mutable {
            map->reloadTiles();
            log->append("Tiles let go and asked for again"_s);
         })));
   WeakPointer<CheckBox> weakGaps(gaps);

   (void)gaps->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([map, weakGaps, log]() mutable {
            // The box weakly: its own listener holding it would keep it for ever.
            SafePointer<CheckBox> box = weakGaps.lock();

            if (!box) {
               return;
            }
            map->setTileSource(drawnTiles(box->isSelected()));
            log->append(box->isSelected() ? "Some tiles are left out past level 3"_s : "Every tile is there"_s);
         })));
   overlays->addChild(gaps);
   // 16, the least the view takes, is fewer tiles than a maximised window shows at once: the view then keeps what it
   // shows past the bound and loads nothing twice.
   const Array<sint> cacheSizes         = Array<sint>::of(16_si, 64_si, 256_si, 1024_si);
   SafePointer<ComboBox<String> > cache = SafePointer<ComboBox<String> >::create(
      SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(
                                         Array<String>::of("Cache 16 tiles"_s, "Cache 64 tiles"_s,
                                                           "Cache 256 tiles"_s, "Cache 1024 tiles"_s))));
   SafePointer<CheckBox> enabled = SafePointer<CheckBox>::create("Map enabled"_s);
   WeakPointer<CheckBox> weakEnabled(enabled);

   cache->selectIndex(2_si);
   enabled->setSelected(true);
   centreInRow(cache);
   centreInRow(enabled);
   // The selection, not ACTION: the arrow keys on a closed box choose without an ACTION, and Reset's selectIndex()
   // drives the map through here too.
   (void)cache->selectedIndexProperty().observe(Function<void(sint)>([map, cacheSizes, log](sint index) mutable {
            if (index < 0_si) {
               return;
            }
            map->setTileCacheSize(cacheSizes[index]);
            log->append(String::format("Tile cache holds {} tile(s)"_s, map->tileCacheSize()));
         }));
   (void)enabled->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([map, weakEnabled,
                                                                                       log]() mutable {
            SafePointer<CheckBox> box = weakEnabled.lock();

            if (!box) {
               return;
            }
            map->setEnabled(box->isSelected());
            log->append(box->isSelected() ? "Map enabled"_s : "Map disabled: no pan, zoom or marker presses"_s);
         })));
   overlays->addChild(cache);
   overlays->addChild(enabled);
   overlays->addChild(button("Reset"_s, Function<void()>([map, gaps, cache, enabled, log]() mutable {
            map->clearOverlays();
            gaps->setSelected(false);   // its listener puts the full source back when it was leaving tiles out
            cache->selectIndex(2_si);
            enabled->setSelected(true);
            map->setCenter(GeoPoint());
            map->setZoomLevel(2.0_sd);
            log->append("Map reset"_s);
         })));
   pane->addChild(places);
   pane->addChild(overlays);
   pane->addChild(position);
   pane->addChild(map);
   return(pane);
}

// ========== The Lottie tab ==========

SafePointer<Component> lottiePane(SafePointer<LogView> log) {
   SafePointer<Column>     pane     = SafePointer<Column>::create(8.0_sd);
   SafePointer<LottieView> view     = SafePointer<LottieView>::create();
   SafePointer<Label>      features = SafePointer<Label>::create(String::EMPTY);
   SafePointer<Slider>     speed    = SafePointer<Slider>::create(0.25_sd, 3.0_sd, 1.0_sd);
   SafePointer<Slider>     scrub    = SafePointer<Slider>::create(0.0_sd, 1.0_sd, 0.0_sd);
   SafePointer<CheckBox>   loop     = SafePointer<CheckBox>::create("Loop"_s);
   SafePointer<CheckBox>   reduced  = SafePointer<CheckBox>::create("Reduce motion"_s);
   const Array<String>     names    = Array<String>::of("Pulsing dots"_s, "Bouncing ball"_s, "Turning square"_s,
                                                        "Not everything drawn"_s);
   const Array<String> sources = Array<String>::of(pulsingDots(), bouncingBall(), turningSquare(),
                                                   withUnsupported());
   SafePointer<ComboBox<String> > choice = SafePointer<ComboBox<String> >::create(
      SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(names)));

   loop->setSelected(true);
   reduced->setSelected(Animator::instance().isMotionReduced());   // as the desktop has it, not unchecked
   choice->selectIndex(0_si);
   centreInRow(loop);
   centreInRow(reduced);
   centreInRow(choice);
   view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

   // The Position slider follows the view's position property, told at most once a frame and only when the frame
   // moves, so nothing runs while the animation is paused or its tab hidden.
   WeakPointer<Slider> shownAt(scrub);
   // Set while the slider is being moved to the frame shown, which is not the reader asking for a frame: the slider
   // snaps to its step, and handing the snapped value back would restart the run a little further on every frame.
   Property<sbool> following(false);
   // Whether the reader holds the thumb: while they do, the slider is theirs. Moved under a held pointer, the thumb
   // drifted away from it.
   Property<sbool> pressed(false);

   (void)scrub->addEventListener(EventType::POINTER_DOWN, Function<void(SafePointer<Event>)>(
                                    [pressed](SafePointer<Event>) mutable {
            pressed.set(true);
         }));
   (void)scrub->addEventListener(EventType::POINTER_UP, Function<void(SafePointer<Event>)>(
                                    [pressed](SafePointer<Event>) mutable {
            pressed.set(false);
         }));
   (void)view->progressProperty().observe(Function<void(sdouble)>([shownAt, following, pressed](sdouble now) mutable {
            SafePointer<Slider> slider = shownAt.lock();

            if (slider && !pressed.get()) {
               following.set(true);
               slider->setValue(now);
               following.set(false);
            }
         }));
   (void)view->playingProperty().observe(Function<void(sbool)>([log](sbool playing) mutable {
            // Told by the view, the end of a play once included, which no button reports.
            log->append(playing ? "playingProperty: playing"_s : "playingProperty: stopped"_s);
         }));
   Function<void(sint)> show([view, features, log, sources, names](sint index) mutable {
                             const sbool wasPlaying = view->isPlaying();
                             const LottieComposition composition = LottieComposition::parse(sources[index]);
                             const Array<String>     missing     = composition.unsupportedFeatures();
                             String listed = String::EMPTY;

                             for (sint i = 0_si; i < missing.length(); ++i) {
                                listed = listed + (i == 0_si ? String::EMPTY : ", "_s) + missing[i];
                             }
                             // A new composition starts stopped at its first frame; one chosen while another
                             // played goes on playing, as a reader switching between them expects.
                             view->setComposition(composition);
                             if (wasPlaying) {
                                view->play();
                             }
                             features->setText(missing.length() == 0_si ? "Everything in it is drawn"_s :
                                               "Not drawn: "_s + listed);
                             log->append(String::format("Showing \"{}\": {} frames at {} fps, {}{}"_s, names[index],
                                                        composition.outPoint() - composition.inPoint(),
                                                        composition.frameRate(), composition.toString(),
                                                        view->isPlaying() ? ", playing"_s : String::EMPTY));
            });

   show.apply(0_si);
   // The selection, not ACTION: the arrow keys on a closed box choose without an ACTION.
   (void)choice->selectedIndexProperty().observe(Function<void(sint)>([show](sint index) mutable {
            if (index >= 0_si) {
               show.apply(index);
            }
         }));
   SafePointer<Row> controls = row();

   controls->addChild(choice);
   controls->addChild(button("Play"_s, Function<void()>([view, log]() mutable {
            view->play();
            log->append(view->isPlaying() ? "Playing"_s : "Not playing: motion is reduced"_s);
         })));
   controls->addChild(button("Pause"_s, Function<void()>([view, log]() mutable {
            view->pause();
            log->append(String::format("Paused at {:.2f}"_s, view->progress()));
         })));
   controls->addChild(button("Stop"_s, Function<void()>([view, log]() mutable {
            view->stop();
            log->append("Stopped at the first frame"_s);
         })));
   WeakPointer<CheckBox> weakLoop(loop);

   (void)loop->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([view, weakLoop, log]() mutable {
            SafePointer<CheckBox> box = weakLoop.lock();

            if (!box) {
               return;
            }
            view->setLooping(box->isSelected());
            log->append(box->isSelected() ? "Looping"_s : "Playing once"_s);
         })));
   WeakPointer<CheckBox> weakReduced(reduced);

   (void)reduced->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakReduced, log]() mutable {
            SafePointer<CheckBox> box = weakReduced.lock();

            if (!box) {
               return;
            }
            Animator::instance().setMotionReduced(box->isSelected());
            log->append(box->isSelected() ? "Motion reduced: animations hold still"_s : "Motion as usual"_s);
         })));
   controls->addChild(loop);
   controls->addChild(reduced);
   SafePointer<Row> sliders = row();

   WeakPointer<Slider> weakSpeed(speed);

   (void)speed->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([view, weakSpeed]() mutable {
            SafePointer<Slider> held = weakSpeed.lock();

            if (held) {
               view->setSpeed(held->value());
            }
         })));
   WeakPointer<Slider> weakScrub(scrub);

   (void)scrub->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([view, weakScrub,
                                                                                     following]() mutable {
            SafePointer<Slider> held = weakScrub.lock();

            if (!held || following.get()) {
               return;
            }
            if (Math::abs(held->value() - view->progress()) > 1.0e-9_sd) {
               view->setProgress(held->value());
            }
         })));
   // Room to scrub: at their natural width the sliders were a hundred pixels for sixty frames.
   speed->setLayoutParameters(speed->layoutParameters().withGrow(1.0_sd));
   scrub->setLayoutParameters(scrub->layoutParameters().withGrow(2.0_sd));
   SafePointer<Label> speedLabel    = SafePointer<Label>::create("Speed"_s);
   SafePointer<Label> positionLabel = SafePointer<Label>::create("Position"_s);

   centreInRow(speedLabel);
   centreInRow(positionLabel);
   sliders->addChild(speedLabel);
   sliders->addChild(speed);
   sliders->addChild(positionLabel);
   sliders->addChild(scrub);
   controls->addChild(button("Reset"_s, Function<void()>([view, loop, reduced, speed, choice, show,
                                                          log]() mutable {
            view->stop();
            loop->setSelected(true);
            // Back to the desktop's setting, with the box showing it: the box's listener sets motion explicitly, so
            // the desktop is followed again after it.
            Animator::instance().followDesktopMotion();
            reduced->setSelected(Animator::instance().isMotionReduced());
            Animator::instance().followDesktopMotion();
            speed->setValue(1.0_sd);
            // show() puts the Position slider on the first frame.
            if (choice->selectedIndex() == 0_si) {
               show.apply(0_si);   // already chosen, so the selection's observer hears nothing
            } else {
               choice->selectIndex(0_si);
            }
            log->append("Lottie reset"_s);
         })));
   pane->addChild(controls);
   pane->addChild(sliders);
   pane->addChild(features);
   pane->addChild(view);
   return(pane);
}
} // namespace

class Round7Playground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Round 7 playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();

      shell->setSubtitle("Map view and Lottie playback"_s);
      log->setMaximumLines(500_si);
      // At its own height, the tabs taking the rest, room or shortfall: sharing either, it jumped by the difference
      // between the two tabs' preferred heights at every switch.
      log->setLayoutParameters(log->layoutParameters().withGrow(0.0_sd).withShrink(0.0_sd));
      const Array<Tab> tabs = Array<Tab>::of(Tab("map"_s, "Map"_s, mapPane(log)),
                                             Tab("lottie"_s, "Lottie"_s, lottiePane(log)));
      // Each page keeps room between itself and the tab strip and the pane's edges.
      for (sint i = 0_si; i < tabs.length(); ++i) {
         SafePointer<Component> page = tabs[i].content();

         page->setLayoutParameters(page->layoutParameters().withMargin(Insets(12.0_sd)));
      }
      SafePointer<TabView> pages = SafePointer<TabView>::create(tabs);

      SafePointer<Column>   body     = SafePointer<Column>::create(8.0_sd);
      SafePointer<CheckBox> mirrored = SafePointer<CheckBox>::create("Right to left"_s);
      WeakPointer<CheckBox> weakMirror(mirrored);

      // The whole window mirrored, as an Arabic or Hebrew interface lays it out: the tabs, the rows of controls and
      // the sliders start on the right. The log, a multiline text control, keeps its lines and scroll bar left to right.
      (void)mirrored->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakMirror, log]() mutable {
            SafePointer<CheckBox> box = weakMirror.lock();

            if (!box) {
               return;
            }
            Application::setLayoutDirection(box->isSelected() ? LayoutDirection::RIGHT_TO_LEFT :
                                            LayoutDirection::INHERIT);
            log->append(box->isSelected() ? "Laid out right to left"_s : "Laid out as the language reads"_s);
         })));
      body->addChild(SafePointer<Component>(mirrored));
      pages->setLayoutParameters(pages->layoutParameters().withGrow(4.0_sd).withShrink(1.0_sd));
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(pages));
      body->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1100.0_sd, 860.0_sd);
      (void)shell->open();
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::Round7Playground)
