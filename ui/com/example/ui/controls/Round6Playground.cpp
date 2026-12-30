// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for the round 6 additions.
//
// Paths: two shapes combined under each path operation, a stroke outlined and measured. Scene: items that turn red
// while they collide with the block you drag, a group pressed and moved as one, and the rubber band's selection
// modes. Charts: a streaming line you can zoom and pan, exported as SVG, and a three-dimensional surface, bars and
// points to turn and zoom. Keyboard: the on-screen keyboard typing into a field and an area, in eight languages.
// Camera: the first camera's live picture, a photo and a short recording. Dialogs: the "Don't ask again" box.
// Bindings: a slider, a field, a caption and a bar on one Property, and boxes that show and enable. Properties:
// a combo box, segments and tabs on one selected index, a dial with a slider and stars, a date, a button enabled
// by two sources, and the window's title following a field. Every event is written to the log at the bottom, and
// each tab's Reset puts it back as it started.
#include "com/example/ui/controls/KeyboardLayouts.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/TimeZone.hpp"
#include "com/srishticpp/ui/Ui.hpp"
#include "com/srishticpp/video/camera/Camera.hpp"
#include "com/srishticpp/video/camera/CameraException.hpp"
#include "com/srishticpp/video/camera/CameraRecorder.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoWriterBuilder.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::chart;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::scene;
using namespace com::srishticpp::video;
using namespace com::srishticpp::video::camera;

namespace com::example::ui::controls {
Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
   return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
         action.apply();
      }));
}

SafePointer<Button> button(const String& text, Function<void()> action) {
   SafePointer<Button> made = SafePointer<Button>::create(text);

   (void)made->addEventListener(EventType::ACTION, onEvent(action));
   return(made);
}

SafePointer<Label> note(const String& text) {
   SafePointer<Label> made = SafePointer<Label>::create(text);

   made->setOverflow(Label::Overflow::WRAP);
   return(made);
}

SafePointer<Row> row() {
   return(SafePointer<Row>::create(8.0_sd));
}

/** @brief A canvas that paints whatever its painter draws, for the path operations. */
class Sketch final : public Component {
public:
   explicit Sketch(Function<void(Canvas&, Rectangle)> painter) : Component(), mPainter(painter) {
   }

   void setPainter(Function<void(Canvas&, Rectangle)> painter) {
      mPainter = painter;
      invalidatePaint();
   }

protected:
   Size onMeasure(Constraints constraints) override {
      return(constraints.constrain(Size(700.0_sd, 300.0_sd)));
   }

   void onPaint(Canvas& canvas) override {
      Function<void(Canvas&, Rectangle)> painter = mPainter;

      painter.apply(canvas, bounds());
   }

private:
   Function<void(Canvas&, Rectangle)> mPainter;
};

class Round6Playground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Round 6 playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();

      shell->setSubtitle("Paths, scene collision, chart zoom and 3D, keyboard, camera, dialogs"_s);
      log->setMaximumLines(500_si);
      // The document's name, owned by the application: a field edits it and the window's title follows it.
      Property<String> document("Untitled"_s);
      // Whether the name has changed since it was saved: the window's unsaved mark follows it.
      Property<sbool> unsaved(false);

      log->setLayoutParameters(log->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      const Array<Tab> tabs = Array<Tab>::of(Tab("paths"_s, "Paths"_s, pathsPane(log)),
                                             Tab("scene"_s, "Scene"_s, scenePane(log)),
                                             Tab("charts"_s, "Charts"_s, chartsPane(log)),
                                             Tab("chart3d"_s, "3D charts"_s, chart3dPane(log)),
                                             Tab("keyboard"_s, "Keyboard"_s, keyboardPane(log)),
                                             Tab("camera"_s, "Camera"_s, cameraPane(log)),
                                             Tab("dialogs"_s, "Dialogs"_s, dialogsPane(shell, log)),
                                             Tab("bindings"_s, "Bindings"_s, bindingsPane(log)),
                                             Tab("properties"_s, "Properties"_s, propertiesPane(document, unsaved, log)));
      // Each page keeps room between itself and the tab strip and the pane's edges.
      for (sint i = 0_si; i < tabs.length(); ++i) {
         SafePointer<Component> page = tabs[i].content();

         page->setLayoutParameters(page->layoutParameters().withMargin(Insets(12.0_sd)));
      }
      SafePointer<TabView> pages = SafePointer<TabView>::create(tabs);
      SafePointer<Column>  body  = SafePointer<Column>::create(8.0_sd);

      pages->setLayoutParameters(pages->layoutParameters().withGrow(4.0_sd).withShrink(1.0_sd));
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(pages));
      body->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1100.0_sd, 860.0_sd);
      // A window has its title and unsaved-mark properties once it is open.
      Window window = shell->open();

      (void)window.titleProperty().bind(document, Function<String(String)>([](String name) {
            return(name + " - Round 6 playground"_s);
         }));
      (void)window.documentModifiedProperty().bind(unsaved);
   }

private:
   static SafePointer<Component> pathsPane(SafePointer<LogView> log) {
      SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);
      const Path          a    = PathBuilder().addCircle(Point(90.0_sd, 90.0_sd), 60.0_sd).build();
      const Path          b    = PathBuilder().addRoundedRectangle(Rectangle(80.0_sd, 50.0_sd, 110.0_sd, 80.0_sd),
                                                                   CornerRadius(12.0_sd)).build();
      SafePointer<Sketch> sketch = SafePointer<Sketch>::create(Function<void(Canvas&, Rectangle)>(
                                                                  [a, b](Canvas& canvas, Rectangle) {
            const Array<PathOperation> operations = Array<PathOperation>::of(
               PathOperation::UNION, PathOperation::INTERSECTION, PathOperation::DIFFERENCE, PathOperation::EXCLUSIVE_OR);

            for (sint i = 0_si; i < operations.length(); ++i) {
               const Path made = PathGeometry::combine(a, b, operations[i]);

               canvas.save();
               canvas.translate(10.0_sd + 170.0_sd * i, 10.0_sd);
               canvas.strokePath(a, Pen(Color::of(0.6_sd, 0.6_sd, 0.6_sd), 1.0_sd));
               canvas.strokePath(b, Pen(Color::of(0.6_sd, 0.6_sd, 0.6_sd), 1.0_sd));
               canvas.fillPath(made, Paint(Color::of(0.2_sd, 0.5_sd, 0.9_sd, 0.6_sd)));
               canvas.restore();
            }
            // A zigzag outlined with round joins and a dash, and a dot marching along it.
            const Path zigzag = PathBuilder().addPolyline(Array<Point>::of(
                                                             Point(20.0_sd, 260.0_sd), Point(140.0_sd, 200.0_sd),
                                                             Point(260.0_sd, 260.0_sd), Point(380.0_sd, 200.0_sd))).build();
            const Stroke stroke(14.0_sd, Stroke::LineCap::ROUND, Stroke::LineJoin::ROUND);

            canvas.fillPath(PathGeometry::outline(zigzag, stroke), Paint(Color::of(0.9_sd, 0.5_sd, 0.2_sd, 0.7_sd)));
            canvas.fillPath(PathGeometry::outline(zigzag, Stroke(6.0_sd).withDashes(Array<sdouble>::of(12.0_sd, 8.0_sd))),
                            Paint(Color::of(0.1_sd, 0.1_sd, 0.1_sd)));
            canvas.fillPath(PathBuilder().addCircle(PathGeometry::pointAtPercent(zigzag, 0.4_sd), 6.0_sd).build(),
                            Paint(Color::of(0.8_sd, 0.1_sd, 0.2_sd)));
         }));

      pane->addChild(SafePointer<Component>(note(
                                               "Union, intersection, difference and exclusive or of a circle and a "
                                               "rounded box; a stroke outlined with round joins, a dashed outline, "
                                               "and the point 40% of the way along."_s)));
      pane->addChild(SafePointer<Component>(sketch));
      SafePointer<Row> bar = row();

      pane->addChild(SafePointer<Component>(bar));
      bar->addChild(SafePointer<Component>(button("Measure"_s, Function<void()>([a, b, log]() mutable {
            log->append(String::format("Circle length {:.2f}, overlap area bounds {}, meet: {}"_s,
                                       PathGeometry::length(a), PathGeometry::bounds(PathGeometry::intersect(a, b))
                                       .toString(), PathGeometry::intersects(a, b) ? "yes"_s : "no"_s));
         }))));
      return(SafePointer<Component>(pane));
   }

   static void buildScene(GraphicsScene scene) {
      scene.clear();
      for (sint i = 0_si; i < 6_si; ++i) {
         SafePointer<EllipseItem> dot = SafePointer<EllipseItem>::create(Rectangle(0.0_sd, 0.0_sd, 50.0_sd, 50.0_sd));

         dot->setPosition(Point(60.0_sd + 90.0_sd * i, 40.0_sd + (i % 2_si) * 60.0_sd));
         dot->setFill(Paint(Color::of(0.3_sd, 0.6_sd, 0.4_sd)));
         dot->setSelectable(true);
         dot->setName(String::format("dot {}"_s, i + 1_si));
         scene.addItem(SafePointer<GraphicsItem>(dot));
      }
      SafePointer<RectangleItem> block = SafePointer<RectangleItem>::create(Rectangle(0.0_sd, 0.0_sd, 80.0_sd, 60.0_sd));

      block->setName("block"_s);
      block->setPosition(Point(260.0_sd, 220.0_sd));
      block->setFill(Paint(Color::of(0.2_sd, 0.4_sd, 0.9_sd, 0.6_sd)));
      block->setSelectable(true);
      block->setMovable(true);
      scene.addItem(SafePointer<GraphicsItem>(block));

      SafePointer<RectangleItem> body = SafePointer<RectangleItem>::create(Rectangle(0.0_sd, 0.0_sd, 90.0_sd, 40.0_sd));
      SafePointer<EllipseItem>   knob = SafePointer<EllipseItem>::create(Rectangle(70.0_sd, 10.0_sd, 20.0_sd, 20.0_sd));

      body->setPosition(Point(500.0_sd, 230.0_sd));
      knob->setPosition(Point(500.0_sd, 230.0_sd));
      body->setFill(Paint(Color::of(0.8_sd, 0.7_sd, 0.3_sd)));
      knob->setFill(Paint(Color::of(0.5_sd, 0.3_sd, 0.1_sd)));
      body->setSelectable(true);
      body->setMovable(true);
      SafePointer<GraphicsItemGroup> group = scene.createItemGroup(
         Array<SafePointer<GraphicsItem> >::of(SafePointer<GraphicsItem>(body), SafePointer<GraphicsItem>(knob)));

      group->setName("door group"_s);
   }

   static SafePointer<Component> scenePane(SafePointer<LogView> log) {
      GraphicsScene             scene(Rectangle(0.0_sd, 0.0_sd, 900.0_sd, 360.0_sd));
      SafePointer<GraphicsView> view = SafePointer<GraphicsView>::create(scene);
      SafePointer<Column>       pane = SafePointer<Column>::create(8.0_sd);
      SafePointer<Row>          bar  = row();

      buildScene(scene);
      view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      // After every move, everything the block collides with turns red.
      (void)view->addEventListener(EventType::ACTION, onEvent(Function<void()>([scene, log]() mutable {
            Array<SafePointer<GraphicsItem> > all = scene.items();

            for (sint i = 0_si; i < all.length(); ++i) {
               if (!all[i]->name().equals("block"_s)) {
                  continue;
               }
               const Array<SafePointer<GraphicsItem> > hit = all[i]->collidingItems();

               log->append(String::format("Moved: the block collides with {} item(s)"_s, hit.length()));
               for (sint k = 0_si; k < all.length(); ++k) {
                  ShapeItem *shape = Class::tryCast<ShapeItem>(all[k].getPointer());
                  sbool red        = false;

                  for (sint h = 0_si; h < hit.length(); ++h) {
                     red = red || hit[h].getPointer() == all[k].getPointer();
                  }
                  if (shape != null && all[k]->name().startsWith("dot"_s)) {
                     shape->setFill(Paint(red ? Color::of(0.85_sd, 0.2_sd, 0.2_sd) : Color::of(0.3_sd, 0.6_sd, 0.4_sd)));
                  }
               }
            }
         })));
      (void)view->addEventListener(EventType::SELECTION_CHANGED, onEvent(Function<void()>([scene, log]() mutable {
            log->append(String::format("Selection: {} item(s)"_s, scene.selectedItems().length()));
         })));
      bar->addChild(SafePointer<Component>(button("Band: whole bounds"_s, Function<void()>([view, log]() mutable {
            view->setRubberBandSelectionMode(ItemSelectionMode::CONTAINS_BOUNDING_RECT);
            log->append("Rubber band selects what it wholly holds"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Band: touching shapes"_s, Function<void()>([view, log]() mutable {
            view->setRubberBandSelectionMode(ItemSelectionMode::INTERSECTS_SHAPE);
            log->append("Rubber band selects every shape it touches"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Reset"_s, Function<void()>([scene, log]() mutable {
            buildScene(scene);
            log->append("Scene reset"_s);
         }))));
      pane->addChild(SafePointer<Component>(note(
                                               "Drag the blue block over the dots: those it touches turn red. The "
                                               "yellow door and its knob are one group: press either and both move."_s)));
      pane->addChild(SafePointer<Component>(bar));
      pane->addChild(SafePointer<Component>(view));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   static SafePointer<Component> chartsPane(SafePointer<LogView> log) {
      SafePointer<Chart>       chart = SafePointer<Chart>::create("Live readings"_s);
      SafePointer<LineSeries>  feed  = SafePointer<LineSeries>::create("sensor"_s);
      SafePointer<NumericAxis> time  = SafePointer<NumericAxis>::create();
      SafePointer<Column>      pane  = SafePointer<Column>::create(8.0_sd);
      SafePointer<Row>         bar   = row();
      SafePointer<sint>        tick  = SafePointer<sint>::create(0_si);

      time->setTitle("seconds"_s);
      chart->setXAxis(SafePointer<Axis>(time));
      chart->addSeries(SafePointer<Series>(feed));
      chart->setZoomEnabled(true);
      chart->setPanEnabled(true);
      chart->setLayoutParameters(chart->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      for (sint i = 0_si; i < 200_si; ++i) {
         feed->append(i * 0.1_sd, Math::sin(i * 0.1_sd) * 10.0_sd + 20.0_sd);
      }
      tick.get() = 200_si;
      bar->addChild(SafePointer<Component>(button("Stream 50 more"_s, Function<void()>([feed, tick, log]() mutable {
            DynamicArray<sdouble> xs;
            DynamicArray<sdouble> ys;

            for (sint i = 0_si; i < 50_si; ++i) {
               const sint at = tick.get()++;

               xs.add(at * 0.1_sd);
               ys.add(Math::sin(at * 0.1_sd) * 10.0_sd + 20.0_sd + Math::sin(at * 0.7_sd) * 2.0_sd);
            }
            feed->appendAll(xs.releaseAsArray(), ys.releaseAsArray());
            feed->keepLast(400_si);
            log->append(String::format("Streamed: {} points kept"_s, feed->pointCount()));
         }))));
      bar->addChild(SafePointer<Component>(button("Follow last 10 s"_s, Function<void()>([time, log]() mutable {
            time->setSlidingWindow(10.0_sd);
            log->append("The time axis follows the last ten seconds"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Show all"_s, Function<void()>([time, chart, log]() mutable {
            time->setSlidingWindow(0.0_sd);
            chart->resetZoom();
            log->append("The time axis fits every point"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Export SVG"_s, Function<void()>([chart, log]() mutable {
            log->append(String::format("Exported {} characters of SVG"_s,
                                       ChartExport::toSvg(SafePointer<Component>(chart)).length()));
         }))));
      pane->addChild(SafePointer<Component>(note(
                                               "Wheel to zoom about the pointer, drag to pan, Shift-drag a band to zoom "
                                               "to it, double-click or Home to reset; Ctrl/Command with + - 0."_s)));
      pane->addChild(SafePointer<Component>(bar));
      pane->addChild(SafePointer<Component>(chart));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   static SafePointer<Component> chart3dPane(SafePointer<LogView> log) {
      SafePointer<Chart3D>          chart   = SafePointer<Chart3D>::create("A ripple"_s);
      SafePointer<Surface3DSeries>  surface = SafePointer<Surface3DSeries>::create("ripple"_s);
      SafePointer<Column>           pane    = SafePointer<Column>::create(8.0_sd);
      SafePointer<Row>              bar     = row();
      DynamicArray<sdouble>         xs;
      DynamicArray<sdouble>         zs;
      DynamicArray<Array<sdouble> > heights;

      for (sint i = 0_si; i < 30_si; ++i) {
         xs.add(-3.0_sd + i * 0.2_sd);
         zs.add(-3.0_sd + i * 0.2_sd);
      }
      for (sint j = 0_si; j < 30_si; ++j) {
         DynamicArray<sdouble> line;

         for (sint i = 0_si; i < 30_si; ++i) {
            const sdouble r = Math::hypot(xs[i], zs[j]);

            line.add(Math::cos(r * 2.0_sd) * Math::exp(-r * 0.4_sd));
         }
         heights.add(line.releaseAsArray());
      }
      surface->setData(xs.releaseAsArray(), zs.releaseAsArray(), heights.releaseAsArray());
      chart->addSeries(SafePointer<Series3D>(surface));
      chart->xAxis()->setTitle("x"_s);
      chart->yAxis()->setTitle("height"_s);
      chart->zAxis()->setTitle("z"_s);
      chart->setLayoutParameters(chart->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      bar->addChild(SafePointer<Component>(button("Surface"_s, Function<void()>([chart, surface, log]() mutable {
            chart->clearSeries();
            chart->addSeries(SafePointer<Series3D>(surface));
            chart->setTitle("A ripple"_s);
            log->append("Showing the surface"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Bars and points"_s, Function<void()>([chart, log]() mutable {
            SafePointer<Bar3DSeries>     sales  = SafePointer<Bar3DSeries>::create("sales"_s);
            SafePointer<Scatter3DSeries> target = SafePointer<Scatter3DSeries>::create("targets"_s);

            sales->setValues(Array<Array<sdouble> >::of(Array<sdouble>::of(3.0_sd, 5.0_sd, 2.0_sd, 6.0_sd),
                                                        Array<sdouble>::of(4.0_sd, 3.0_sd, 5.0_sd, 7.0_sd),
                                                        Array<sdouble>::of(2.0_sd, 6.0_sd, 4.0_sd, 3.0_sd)));
            sales->setColumnLabels(Array<String>::of("Q1"_s, "Q2"_s, "Q3"_s, "Q4"_s));
            sales->setRowLabels(Array<String>::of("2024"_s, "2025"_s, "2026"_s));
            sales->setColoredByHeight(true);
            target->append(1.0_sd, 7.0_sd, 1.0_sd);
            target->append(3.0_sd, 8.0_sd, 2.0_sd);
            chart->clearSeries();
            chart->addSeries(SafePointer<Series3D>(sales));
            chart->addSeries(SafePointer<Series3D>(target));
            chart->setTitle("Quarterly sales and targets"_s);
            log->append("Showing bars and points"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Two series"_s, Function<void()>([chart, log]() mutable {
            SafePointer<Bar3DSeries> plan   = SafePointer<Bar3DSeries>::create("plan"_s);
            SafePointer<Bar3DSeries> actual = SafePointer<Bar3DSeries>::create("actual"_s);

            plan->setValues(Array<Array<sdouble> >::of(Array<sdouble>::of(4.0_sd, 5.0_sd, 6.0_sd),
                                                       Array<sdouble>::of(5.0_sd, 6.0_sd, 7.0_sd)));
            actual->setValues(Array<Array<sdouble> >::of(Array<sdouble>::of(3.0_sd, 6.0_sd, 5.0_sd),
                                                         Array<sdouble>::of(6.0_sd, 4.0_sd, 8.0_sd)));
            plan->setColumnLabels(Array<String>::of("Jan"_s, "Feb"_s, "Mar"_s));
            plan->setRowLabels(Array<String>::of("North"_s, "South"_s));
            chart->clearSeries();
            chart->addSeries(SafePointer<Series3D>(plan));
            chart->addSeries(SafePointer<Series3D>(actual));
            chart->setTitle("Plan against actual"_s);
            log->append("Showing two bar series side by side in each cell"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Reset camera"_s, Function<void()>([chart, log]() mutable {
            chart->resetCamera();
            log->append("Camera reset"_s);
         }))));
      bar->addChild(SafePointer<Component>(button("Export PNG size"_s, Function<void()>([chart, log]() mutable {
            const graphics::Image picture = ChartExport::toImage(SafePointer<Component>(chart), 2.0_sd);

            log->append(String::format("Exported a {} by {} picture"_s, picture.bitmap().width(),
                                       picture.bitmap().height()));
         }))));
      pane->addChild(SafePointer<Component>(note(
                                               "Drag to turn, wheel or pinch to zoom, arrows to step, double-click or "
                                               "Home to reset. Rest the pointer on a point for its coordinates."_s)));
      pane->addChild(SafePointer<Component>(bar));
      pane->addChild(SafePointer<Component>(chart));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   static SafePointer<Component> keyboardPane(SafePointer<LogView> log) {
      SafePointer<Column>    pane  = SafePointer<Column>::create(8.0_sd);
      SafePointer<TextField> field = SafePointer<TextField>::create();
      SafePointer<TextArea>  area  = SafePointer<TextArea>::create();
      // The languages are the application's: each is a definition in KeyboardLayouts, Chinese with its converter.
      SafePointer<VirtualKeyboard> keyboard = SafePointer<VirtualKeyboard>::create(KeyboardLayouts::languages());
      SafePointer<Row>             bar      = row();

      field->setPlaceholder("Type here with the keyboard below"_s);
      area->setPlaceholder("Or here: Enter breaks a line"_s);
      area->setLayoutParameters(area->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      keyboard->setKeyHandler(Function<sbool(VirtualKey, String)>([log](VirtualKey key, String text) mutable {
            log->append(text.isEmpty() ? String::format("Key: kind {}"_s, static_cast<sint>(key.kind())) :
                        "Typed: "_s + text);
            return(false);
         }));
      const Array<VirtualKeyboardLayout> layouts = keyboard->layouts();

      for (sint i = 0_si; i < layouts.length(); ++i) {
         const sint          index  = i;
         SafePointer<Button> choose = button(layouts[i].name(), Function<void()>([keyboard, index]() mutable {
               keyboard->setCurrentLayoutIndex(index);
            }));

         // Like the keyboard's own keys, a layout button leaves the focus in the box being typed into.
         choose->setFocusTraversable(false);
         bar->addChild(SafePointer<Component>(choose));
      }
      bar->addChild(SafePointer<Component>(button("Reset"_s, Function<void()>([field, area, keyboard, log]() mutable {
            field->setText(String::EMPTY);
            area->setText(String::EMPTY);
            keyboard->setCurrentLayoutIndex(0_si);
            keyboard->setShifted(false);
            log->append("Keyboard reset"_s);
         }))));
      pane->addChild(SafePointer<Component>(note(
                                               "The keyboard types into whichever box holds the focus, without taking "
                                               "it. Hold a letter for its accents; Shift shows the Hindi and Telugu "
                                               u8"vowels; type pinyin on 拼音 and pick a character; Arabic and "
                                               "Hebrew run right to left. Each language is a text definition in "
                                               "KeyboardLayouts."_s)));
      pane->addChild(SafePointer<Component>(field));
      pane->addChild(SafePointer<Component>(area));
      pane->addChild(SafePointer<Component>(bar));
      pane->addChild(SafePointer<Component>(keyboard));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   static SafePointer<Component> cameraPane(SafePointer<LogView> log) {
      SafePointer<Column>         pane     = SafePointer<Column>::create(8.0_sd);
      SafePointer<CameraView>     view     = SafePointer<CameraView>::create();
      SafePointer<Row>            bar      = row();
      SafePointer<Camera>         camera   = SafePointer<Camera>::create(Camera(null));
      SafePointer<CameraRecorder> recorder = SafePointer<CameraRecorder>::create(CameraRecorder(null));

      view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      bar->addChild(SafePointer<Component>(button("Start"_s, Function<void()>([view, camera, log]() mutable {
            const Array<CameraDevice> present = Camera::devices();

            if (present.length() == 0_si) {
               log->append(Camera::isSupported() ? "No camera found"_s : "No camera backend on this platform"_s);
               return;
            }
            try {
               camera.get() = Camera(present[0_si]);
               view->setCamera(camera.get());
               camera->start();
               log->append(String::format("Started {} at {}"_s, present[0_si].name(), camera->format().toString()));
            } catch (const CameraException& failure) {
               log->append("Camera refused: "_s + failure.getMessage());
            }
         }))));
      bar->addChild(SafePointer<Component>(button("Photo"_s, Function<void()>([view, camera, log]() mutable {
            if (camera->isNull() || !camera->isRunning()) {
               log->append("Start the camera first"_s);
               return;
            }
            // A photo is the camera's next frame; it comes on the capture thread, so it is looked for from the UI
            // thread a moment later.
            CompletableFuture<VideoFrame> photo = camera->capturePhoto();

            EventQueue::current().invokeLater(Function<void()>([photo, log]() mutable {
               if (!photo.isDone()) {
                  log->append("Photo: no frame came within a second"_s);
                  return;
               }
               try {
                  const VideoFrame still = photo.get();

                  log->append(String::format("Photo: {} by {}"_s, still.width(), still.height()));
               } catch (const Throwable& failure) {
                  log->append("Photo failed: "_s + failure.getMessage());
               }
            }), com::srishticpp::time::Duration::ofSeconds(1_sl));
         }))));
      bar->addChild(SafePointer<Component>(button("Record 3 s"_s, Function<void()>([camera, recorder, log]() mutable {
            if (camera->isNull() || !camera->isRunning()) {
               log->append("Start the camera first"_s);
               return;
            }
            if (!recorder->isNull() && recorder->isRecording()) {
               log->append("Already recording"_s);
               return;
            }
            const com::srishticpp::io::File clip =
               com::srishticpp::io::File::createTempFile("round6-"_s, ".avi"_s);
            // This recording's own recorder: the timer stops the one it started, never a later one.
            CameraRecorder recording(camera.get());

            try {
               recording.start(VideoWriterBuilder::forFile(clip).container(VideoContainer::AVI)
                               .videoCodec(VideoCodec::RAW).overwrite(true));
            } catch (const Throwable& failure) {
               log->append("Recording refused: "_s + failure.getMessage());
               return;
            }
            recorder.get() = recording;
            log->append("Recording to "_s + clip.getPath());
            // What the camera delivered meanwhile, beside what the recorder wrote: a camera slows down by itself in
            // poor light, which is not frames lost by the recording.
            const slong before   = camera->frameCount();
            const Camera filming = camera.get();
            EventQueue::current().invokeLater(Function<void()>([recording, log, before, filming]() mutable {
               try {
                  recording.stop();
                  log->append(String::format("Recorded {} frames, {} dropped, of {} the camera delivered"_s,
                                             recording.framesWritten(), recording.framesDropped(),
                                             filming.frameCount() - before));
               } catch (const Throwable& failure) {
                  log->append("Recording failed: "_s + failure.getMessage());
               }
            }), com::srishticpp::time::Duration::ofSeconds(3_sl));
         }))));
      bar->addChild(SafePointer<Component>(button("Mirror"_s, Function<void()>([view]() mutable {
            view->setMirrored(!view->isMirrored());
         }))));
      bar->addChild(SafePointer<Component>(button("Fill"_s, Function<void()>([view]() mutable {
            view->setFillsBounds(!view->isFillsBounds());
         }))));
      bar->addChild(SafePointer<Component>(button("Stop"_s, Function<void()>([view, camera, log]() mutable {
            if (!camera->isNull()) {
               camera->stop();
               // The view keeps the last frame it was shown; handed its camera afresh, it shows that there is no
               // picture rather than a still that looks live.
               view->setCamera(camera.get());
               log->append("Camera stopped"_s);
            }
         }))));
      pane->addChild(SafePointer<Component>(bar));
      pane->addChild(SafePointer<Component>(view));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   static SafePointer<Component> bindingsPane(SafePointer<LogView> log) {
      SafePointer<Column>      pane    = SafePointer<Column>::create(8.0_sd);
      SafePointer<Slider>      slider  = SafePointer<Slider>::create();
      SafePointer<TextField>   field   = SafePointer<TextField>::create();
      SafePointer<Label>       caption = SafePointer<Label>::create(String::EMPTY);
      SafePointer<ProgressBar> bar     = SafePointer<ProgressBar>::create(0.0_sd, 100.0_sd, 0.0_sd);
      SafePointer<CheckBox>    details = SafePointer<CheckBox>::create("Show details"_s);
      SafePointer<Label>       more    = note("These details are visible while the box is ticked."_s);
      SafePointer<CheckBox>    agreed  = SafePointer<CheckBox>::create("I agree"_s);
      SafePointer<Button>      go      = button("Continue"_s, Function<void()>([log]() mutable {
            log->append("Continued"_s);
         }));
      SafePointer<Row> bar1 = row();
      // One value, owned by the application: the slider and the field each stay in step with it both ways, and the
      // caption and the bar follow it.
      Property<sdouble> volume(20.0_sd);

      slider->setRange(0.0_sd, 100.0_sd);
      slider->setStep(1.0_sd);
      (void)slider->valueProperty().bindBidirectional(volume);
      (void)field->textProperty().bindBidirectional(volume, Function<String(sdouble)>([](sdouble value) {
            return(String::format("{:.0f}"_s, value));
         }), Function<sdouble(String)>([slider](String written) {
            try {
               return(Double::parseDouble(written));
            } catch (const Throwable&) {
               return(slider->value());   // not a number yet: the value stays where it is
            }
         }));
      (void)caption->textProperty().bind(volume, Function<String(sdouble)>([](sdouble value) {
            return(String::format("Volume {:.0f}%"_s, value));
         }));
      (void)bar->valueProperty().bind(volume);
      (void)more->visibleProperty().bind(details->selectedProperty());
      (void)go->enabledProperty().bind(agreed->selectedProperty());
      (void)volume.observeChange(Function<void(sdouble, sdouble)>([log](sdouble before, sdouble now) mutable {
            log->append(String::format("volume {:.0f} -> {:.0f}"_s, before, now));
         }));
      slider->setLayoutParameters(slider->layoutParameters().withGrow(1.0_sd));
      bar1->addChild(SafePointer<Component>(slider));
      bar1->addChild(SafePointer<Component>(field));
      bar1->addChild(SafePointer<Component>(button("Reset"_s, Function<void()>([volume, details, agreed, log]() mutable {
            volume.set(20.0_sd);
            details->setSelected(false);
            agreed->setSelected(false);
            log->append("Bindings reset"_s);
         }))));
      pane->addChild(SafePointer<Component>(note(
                                               "Drag the slider or type a number: both, the caption and the bar "
                                               "follow one Property. A number past 100 is held to the slider's "
                                               "range. The boxes show a label and enable a button."_s)));
      pane->addChild(SafePointer<Component>(bar1));
      pane->addChild(SafePointer<Component>(caption));
      pane->addChild(SafePointer<Component>(bar));
      pane->addChild(SafePointer<Component>(details));
      pane->addChild(SafePointer<Component>(more));
      pane->addChild(SafePointer<Component>(agreed));
      SafePointer<Row> bar2 = row();

      bar2->addChild(SafePointer<Component>(go));
      pane->addChild(SafePointer<Component>(bar2));
      return(SafePointer<Component>(pane));
   }

   static Date firstDay() {
      return(Date::of(2026_si, 11_si, 21_si, 9_si, TimeZone::utc()));
   }

   static SafePointer<Component> propertiesPane(Property<String> document, Property<sbool> unsaved,
                                                SafePointer<LogView> log) {
      const Array<String>            sizes = Array<String>::of("Small"_s, "Medium"_s, "Large"_s);
      SafePointer<Column>            pane  = SafePointer<Column>::create(8.0_sd);
      SafePointer<ComboBox<String> > combo = SafePointer<ComboBox<String> >::create(
         SafePointer<ListModel<String> >(SafePointer<StringListModel>::create(sizes)));
      SafePointer<SegmentedControl> segments = SafePointer<SegmentedControl>::create(sizes);
      const Array<Tab> pages = Array<Tab>::of(
         Tab("s"_s, sizes[0_si], SafePointer<Component>(note("A small one."_s))),
         Tab("m"_s, sizes[1_si], SafePointer<Component>(note("A medium one."_s))),
         Tab("l"_s, sizes[2_si], SafePointer<Component>(note("A large one."_s))));
      SafePointer<TabView>        tabs    = SafePointer<TabView>::create(pages);
      SafePointer<Label>          chosen  = SafePointer<Label>::create(String::EMPTY);
      SafePointer<Dial>           dial    = SafePointer<Dial>::create(0.0_sd, 100.0_sd, 40.0_sd);
      SafePointer<Slider>         slider  = SafePointer<Slider>::create();
      SafePointer<RatingControl>  stars   = SafePointer<RatingControl>::create(5_si);
      SafePointer<DateTimePicker> picker  = SafePointer<DateTimePicker>::create();
      SafePointer<Label>          day     = SafePointer<Label>::create(String::EMPTY);
      SafePointer<TextField>      name    = SafePointer<TextField>::create();
      SafePointer<CheckBox>       checked = SafePointer<CheckBox>::create("Checked"_s);
      SafePointer<Button>         save    = button("Save"_s, Function<void()>([document, unsaved, log]() mutable {
            unsaved.set(false);
            log->append("Saved "_s + document.get());
         }));
      SafePointer<Row> pick  = row();
      SafePointer<Row> turn  = row();
      SafePointer<Row> dated = row();
      SafePointer<Row> named = row();
      // One selected index, owned by the application: the combo box, the segments and the tabs each stay in step
      // with it both ways, and the caption follows it. A two-way binding holds neither side: this property lives
      // because the caption's bind() and the buttons below hold it. An application keeps such a property in the
      // object that owns the state -- a member of its document or window class -- not in a local.
      Property<sint> size(1_si);

      (void)combo->selectedIndexProperty().bindBidirectional(size);
      (void)segments->selectedIndexProperty().bindBidirectional(size);
      (void)tabs->selectedIndexProperty().bindBidirectional(size);
      (void)chosen->textProperty().bind(size, Function<String(sint)>([sizes](sint index) {
            return(index < 0_si ? "Nothing chosen"_s : "Chosen: "_s + sizes[index]);
         }));
      (void)size.observeChange(Function<void(sint, sint)>([log](sint before, sint now) mutable {
            log->append(String::format("size {} -> {}"_s, before, now));
         }));
      // The dial and the slider are one value; the stars follow it, a star for every twenty.
      slider->setRange(0.0_sd, 100.0_sd);
      slider->setStep(1.0_sd);
      slider->setLayoutParameters(slider->layoutParameters().withGrow(1.0_sd));
      (void)slider->valueProperty().bindBidirectional(dial->valueProperty());
      (void)stars->valueProperty().bind(dial->valueProperty(), Function<sdouble(sdouble)>([](sdouble value) {
            return(value / 20.0_sd);
         }));
      (void)dial->valueProperty().observeChange(Function<void(sdouble, sdouble)>([log](sdouble, sdouble now) mutable {
            log->append(String::format("dial {:.0f}"_s, now));
         }));
      stars->setReadOnly(true);      // shown, not set: what it shows is the dial's
      picker->setValue(firstDay());
      (void)day->textProperty().bind(picker->valueProperty(), Function<String(Date)>([](Date value) {
            return("Picked: "_s + value.toString());
         }));
      // The field edits the document's name; Save needs a name and the box, two sources combined.
      name->setPlaceholder("Document name"_s);
      (void)name->textProperty().bindBidirectional(document);
      (void)save->enabledProperty().bind(name->textProperty(), checked->selectedProperty(),
                                         Function<sbool(String, sbool)>([](String text, sbool ok) {
            return(ok && !text.trim().isEmpty());
         }));
      (void)document.observeChange(Function<void(String, String)>([unsaved, log](String, String now) mutable {
            unsaved.set(true);      // the title and the shell's strip gain their "*"
            log->append("document \""_s + now + "\""_s);
         }));
      pick->addChild(SafePointer<Component>(combo));
      pick->addChild(SafePointer<Component>(segments));
      pick->addChild(SafePointer<Component>(chosen));
      pick->addChild(SafePointer<Component>(button("Next size"_s, Function<void()>([size]() mutable {
            size.set((size.get() + 1_si) % 3_si);      // set from code: every control follows
         }))));
      turn->addChild(SafePointer<Component>(dial));
      turn->addChild(SafePointer<Component>(slider));
      turn->addChild(SafePointer<Component>(stars));
      dated->addChild(SafePointer<Component>(picker));
      dated->addChild(SafePointer<Component>(day));
      named->addChild(SafePointer<Component>(name));
      named->addChild(SafePointer<Component>(checked));
      named->addChild(SafePointer<Component>(save));
      named->addChild(SafePointer<Component>(button("Reset"_s, Function<void()>(
                                                       [size, dial, picker, document, unsaved, checked, log]() mutable {
            size.set(1_si);
            dial->setValue(40.0_sd);
            picker->setValue(firstDay());
            document.set("Untitled"_s);
            unsaved.set(false);
            checked->setSelected(false);
            log->append("Properties reset"_s);
         }))));
      pane->addChild(SafePointer<Component>(note(
                                               "Choose a size in the combo box, the segments or the tabs: all three "
                                               "and the caption follow one Property. Turn the dial or drag the "
                                               "slider: they are one value and the stars follow. Type a name: the "
                                               "window's title follows it with a \"*\" until it is saved, and "
                                               "Save needs a name and the box."_s)));
      pane->addChild(SafePointer<Component>(pick));
      pane->addChild(SafePointer<Component>(tabs));
      pane->addChild(SafePointer<Component>(turn));
      pane->addChild(SafePointer<Component>(dated));
      pane->addChild(SafePointer<Component>(named));
      // The whole window read right to left: every row above mirrors, and the arrow keys that mean "toward the end"
      // turn round with it.
      SafePointer<CheckBox> mirrored = SafePointer<CheckBox>::create("Right to left"_s);

      (void)mirrored->selectedProperty().observeChange(Function<void(sbool, sbool)>([log](sbool, sbool right) mutable {
            Application::setLayoutDirection(right ? LayoutDirection::RIGHT_TO_LEFT : LayoutDirection::LEFT_TO_RIGHT);
            log->append(right ? "Reading right to left"_s : "Reading left to right"_s);
         }));
      pane->addChild(SafePointer<Component>(mirrored));
      return(SafePointer<Component>(pane));
   }

   static SafePointer<Component> dialogsPane(SafePointer<SrishtiWindow> shell, SafePointer<LogView> log) {
      SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);
      SafePointer<Row>    bar  = row();

      bar->addChild(SafePointer<Component>(button("Delete a file"_s, Function<void()>([shell, log]() mutable {
            MessageDialog ask(MessageType::QUESTION, "Delete"_s, "Move the file to the bin?"_s, Array<String>(),
                              Array<MessageDialogButton>::of(MessageDialogButton::YES, MessageDialogButton::NO));

            ask.setSuppressionKey("round6.delete"_s);
            CompletableFuture<DialogResult> answer = ask.show(shell->window());

            if (answer.isDone()) {
               log->append("Answered at once from the remembered choice: "_s + answer.get().actionId());
            }
         }))));
      bar->addChild(SafePointer<Component>(button("Ask again"_s, Function<void()>([log]() mutable {
            MessageDialog::forgetRememberedChoices();
            log->append("Every remembered answer forgotten"_s);
         }))));
      pane->addChild(SafePointer<Component>(note(
                                               "Tick \"Don't ask again\" and answer Yes: the next press answers at once. "
                                               "No is this dialog's cancel and is never remembered."_s)));
      pane->addChild(SafePointer<Component>(bar));
      return(SafePointer<Component>(pane));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::Round6Playground)
