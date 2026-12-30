// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a playground for the scene, zoom and pan, and the round 5 additions.
//
// The Scene tab is a floor plan in a GraphicsScene: rooms, furniture turned and scaled on the rooms they stand
// in, labels, a door drawn as a path, and a handle that takes the pointer itself. Click to select, Shift or
// Ctrl/Command to add or toggle, drag to move everything selected, drag on the floor for a rubber band, the
// arrows to nudge, Tab to walk the focusable items, Escape to clear. Every event the view raises is written to
// the log at the bottom, and Reset puts the plan back as it started.
#include "com/example/ui/graphics/Face.hpp"
#include "com/example/ui/graphics/FontSample.hpp"
#include "com/example/ui/graphics/ModuleTable.hpp"
#include "com/example/ui/graphics/TurnHandle.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/speech/SpeechSynthesizer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::diagram;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::scene;
using namespace com::srishticpp::speech;

namespace com::example::ui::graphics {

/** @brief A tabbed playground for the graphics scene, zoom and pan, layouts, fonts, speech and shaped windows. */
class ScenePlayground {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("Scene playground"_s);
      SafePointer<LogView>       log   = SafePointer<LogView>::create();

      shell->setSubtitle("Graphics scene and view, zoom and pan"_s);
      log->setMaximumLines(500_si);
      log->setLayoutParameters(log->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      Array<Tab> tabs = Array<Tab>::of(Tab("scene"_s, "Scene"_s, scenePane(log)),
                                       Tab("zoom"_s, "Zoom and pan"_s, zoomPane(log)),
                                       Tab("layout"_s, "Layout"_s, layoutPane(shell, log)),
                                       Tab("fonts"_s, "Fonts and colours"_s, fontsPane(shell, log)),
                                       Tab("speech"_s, "Speech"_s, speechPane(log)),
                                       Tab("windows"_s, "Shaped windows"_s, windowsPane(shell, log)));
      SafePointer<TabView> pages = SafePointer<TabView>::create(tabs);
      SafePointer<Column>  body  = SafePointer<Column>::create(8.0_sd);

      pages->setLayoutParameters(pages->layoutParameters().withGrow(4.0_sd).withShrink(1.0_sd));
      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(12.0_sd)));
      body->addChild(SafePointer<Component>(pages));
      body->addChild(SafePointer<Component>(log));
      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(1100.0_sd, 820.0_sd);
      shell->open();
   }

private:
   /** @brief The plan: rooms with furniture on them, labels, a door, and a handle that turns a table. */
   static void buildPlan(GraphicsScene scene) {
      scene.clear();
      const Array<String> names = Array<String>::of("Kitchen"_s, "Living room"_s, "Study"_s);

      for (sint i = 0_si; i < names.length(); ++i) {
         SafePointer<RectangleItem> room = SafePointer<RectangleItem>::create(
            Rectangle(0.0_sd, 0.0_sd, 260.0_sd, 200.0_sd));

         room->setName(names[i]);
         room->setPosition(Point(20.0_sd + static_cast<sdouble>(i) * 280.0_sd, 20.0_sd));
         room->setFill(Paint(Brush::solid(colour(0.55_sd + 0.1_sd * i, 0.7_sd, 0.85_sd)), 0.35_sd));
         room->setCornerRadius(4.0_sd);
         room->setSelectable(true);
         room->setMovable(true);
         room->setFocusable(true);
         room->setTooltip(names[i]);
         scene.addItem(SafePointer<GraphicsItem>(room));

         SafePointer<TextItem> label = SafePointer<TextItem>::create(names[i]);

         label->setPosition(Point(10.0_sd, 8.0_sd));
         room->addChild(SafePointer<GraphicsItem>(label));

         // A table on the room, turned and scaled about its own middle: it rides with the room.
         SafePointer<RectangleItem> table = SafePointer<RectangleItem>::create(
            Rectangle(0.0_sd, 0.0_sd, 80.0_sd, 40.0_sd));

         table->setName(names[i] + " table"_s);
         table->setPosition(Point(90.0_sd, 90.0_sd));
         table->setTransformOrigin(Point(40.0_sd, 20.0_sd));
         table->setRotation(15.0_sd * static_cast<sdouble>(i));
         table->setScale(1.0_sd + 0.15_sd * static_cast<sdouble>(i));
         table->setFill(Paint(colour(0.7_sd, 0.5_sd, 0.3_sd)));
         table->setSelectable(true);
         table->setMovable(true);
         table->setFocusable(true);
         room->addChild(SafePointer<GraphicsItem>(table));

         SafePointer<TurnHandle> handle = SafePointer<TurnHandle>::create();

         handle->setPosition(Point(80.0_sd, 20.0_sd));
         table->addChild(SafePointer<GraphicsItem>(handle));

         for (sint seat = 0_si; seat < 4_si; ++seat) {
            SafePointer<EllipseItem> chair = SafePointer<EllipseItem>::create(
               Rectangle(-9.0_sd, -9.0_sd, 18.0_sd, 18.0_sd));

            chair->setPosition(Point(seat < 2_si ? 20.0_sd + 40.0_sd * seat : 20.0_sd + 40.0_sd * (seat - 2_si),
                                     seat < 2_si ? -14.0_sd : 54.0_sd));
            chair->setFill(Paint(colour(0.3_sd, 0.55_sd, 0.35_sd)));
            chair->setSelectable(true);
            chair->setMovable(true);
            table->addChild(SafePointer<GraphicsItem>(chair));
         }
      }
      // A door: a quarter circle and its leaf, drawn as one path, and a wall drawn as a thick line.
      PathBuilder door;

      door.moveTo(Point(0.0_sd, 0.0_sd)).lineTo(Point(0.0_sd, -50.0_sd));
      door.moveTo(Point(0.0_sd, -50.0_sd)).quadraticTo(Point(50.0_sd, -50.0_sd), Point(50.0_sd, 0.0_sd));
      SafePointer<PathItem> swing = SafePointer<PathItem>::create(door.build());

      swing->setPosition(Point(320.0_sd, 290.0_sd));
      swing->setPen(Pen(colour(0.6_sd, 0.2_sd, 0.2_sd), 2.0_sd));
      swing->setSelectable(true);
      swing->setMovable(true);
      swing->setTooltip("A door"_s);
      scene.addItem(SafePointer<GraphicsItem>(swing));

      SafePointer<LineItem> wall = SafePointer<LineItem>::create(Point(0.0_sd, 0.0_sd), Point(840.0_sd, 0.0_sd));

      wall->setPosition(Point(20.0_sd, 240.0_sd));
      wall->setPen(Pen(colour(0.35_sd, 0.35_sd, 0.4_sd), 6.0_sd));
      wall->setZValue(-1.0_sd);
      scene.addItem(SafePointer<GraphicsItem>(wall));
   }

   /** @brief Scatters @p count small items across a large area, which is what the spatial index is for. */
   static void scatter(GraphicsScene scene, sint count) {
      for (sint i = 0_si; i < count; ++i) {
         SafePointer<EllipseItem> dot = SafePointer<EllipseItem>::create(Rectangle(-4.0_sd, -4.0_sd, 8.0_sd, 8.0_sd));

         dot->setPosition(Point(static_cast<sdouble>((i * 97_si) % 2400_si) - 400.0_sd,
                                static_cast<sdouble>((i * 61_si) % 1600_si) + 320.0_sd));
         dot->setFill(Paint(colour(0.2_sd + 0.6_sd * static_cast<sdouble>(i % 7_si) / 7.0_sd, 0.4_sd, 0.8_sd)));
         dot->setOutlined(false);
         dot->setSelectable(true);
         dot->setMovable(true);
         scene.addItem(SafePointer<GraphicsItem>(dot));
      }
   }

   static String describe(const Array<SafePointer<GraphicsItem> >& items) {
      if (items.length() == 0_si) {
         return("nothing"_s);
      }
      StringBuilder text;

      for (sint i = 0_si; i < items.length() && i < 4_si; ++i) {
         if (i > 0_si) {
            text.append(", "_s);
         }
         text.append(items[i]->name().isEmpty() ? "an item"_s : items[i]->name());
      }
      if (items.length() > 4_si) {
         text.append(String::format(" and {} more"_s, items.length() - 4_si));
      }
      return(text.toString());
   }

   static SafePointer<Component> scenePane(SafePointer<LogView> log) {
      GraphicsScene             scene;
      SafePointer<GraphicsView> view = SafePointer<GraphicsView>::create(scene);

      buildPlan(scene);
      view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      WeakPointer<GraphicsView> weak(view);

      (void)view->addEventListener(EventType::SELECTION_CHANGED, onEvent(Function<void()>([scene, log]() mutable {
            log->append("Selection: "_s + describe(scene.selectedItems()));
         })));
      (void)view->addEventListener(EventType::ACTION, Function<void(SafePointer<Event>)>(
                                      [scene, log](SafePointer<Event> raised) mutable {
            ActionEvent *action = Class::tryCast<ActionEvent>(raised.getPointer());

            if (action != null) {
               log->append(action->commandId() + ": "_s + describe(scene.selectedItems()));
            }
         }));

      SafePointer<Row> controls = SafePointer<Row>::create(8.0_sd);

      controls->addChild(SafePointer<Component>(button("Reset"_s, Function<void()>([scene, weak, log]() mutable {
            buildPlan(scene);
            SafePointer<GraphicsView> shown = weak.lock();

            if (shown) {
               shown->setInteractive(true);
               shown->setRubberBandEnabled(true);
               shown->navigator().reset();
            }
            log->append("Reset the plan"_s);
         }))));
      controls->addChild(SafePointer<Component>(button("Add 500 dots"_s, Function<void()>([scene, log]() mutable {
            scatter(scene, 500_si);
            log->append(String::format("Added 500 dots: {} items in the scene"_s, scene.items().length()));
         }))));
      controls->addChild(SafePointer<Component>(button("Turn selection"_s, Function<void()>([scene, log]() mutable {
            const Array<SafePointer<GraphicsItem> > picked = scene.selectedItems();

            for (sint i = 0_si; i < picked.length(); ++i) {
               SafePointer<GraphicsItem> item = picked[i];

               item->setRotation(item->rotation() + 15.0_sd);
            }
            log->append(String::format("Turned {} items by 15 degrees"_s, picked.length()));
         }))));
      controls->addChild(SafePointer<Component>(button("Bring to front"_s, Function<void()>([scene, log]() mutable {
            const Array<SafePointer<GraphicsItem> > picked = scene.selectedItems();

            for (sint i = 0_si; i < picked.length(); ++i) {
               SafePointer<GraphicsItem> item = picked[i];

               item->setZValue(item->zValue() + 1.0_sd);
            }
            log->append("Raised the selection one step"_s);
         }))));
      auto onHideOrShow = Function<void()>([scene, log]() mutable {
            const Array<SafePointer<GraphicsItem> > picked = scene.selectedItems();

            for (sint i = 0_si; i < picked.length(); ++i) {
               SafePointer<GraphicsItem> item = picked[i];

               item->setOpacity(item->opacity() > 0.6_sd ? 0.4_sd : 1.0_sd);
            }
            log->append("Faded or restored the selection"_s);
         });

      controls->addChild(SafePointer<Component>(button("Hide / show selection"_s, onHideOrShow)));
      auto onInteractive = Function<void(sbool)>([weak, log](sbool on) mutable {
            SafePointer<GraphicsView> shown = weak.lock();

            if (shown) {
               shown->setInteractive(on);
            }
            log->append(on ? "The view selects and moves"_s : "The view only looks"_s);
         });

      controls->addChild(SafePointer<Component>(check("Interactive"_s, true, onInteractive)));
      auto onRubberBand = Function<void(sbool)>([weak, log](sbool on) mutable {
            SafePointer<GraphicsView> shown = weak.lock();

            if (shown) {
               shown->setRubberBandEnabled(on);
            }
            log->append(on ? "A drag on the floor draws a band"_s : "A drag on the floor pans"_s);
         });

      controls->addChild(SafePointer<Component>(check("Rubber band"_s, true, onRubberBand)));

      SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

      pane->addChild(SafePointer<Component>(controls));
      pane->addChild(SafePointer<Component>(view));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   /** @brief A picture to zoom into: a gradient under a one-pixel checker, so actual size shows every pixel sharp. */
   static Image testPicture() {
      const sint           width  = 1600_si;
      const sint           height = 1000_si;
      DynamicArray<subyte> pixels(width * height * 4_si);

      for (sint y = 0_si; y < height; ++y) {
         for (sint x = 0_si; x < width; ++x) {
            const sbool dot = ((x / 1_si + y / 1_si) % 2_si == 0_si) && (x > 700_si && x < 900_si && y > 400_si &&
                                                                         y < 600_si);
            const sint red   = dot ? 0_si : (x * 255_si) / width;
            const sint green = dot ? 0_si : (y * 255_si) / height;
            const sint blue  = dot ? 0_si : 160_si;

            pixels.add(static_cast<subyte>(red));
            pixels.add(static_cast<subyte>(green));
            pixels.add(static_cast<subyte>(blue));
            pixels.add(static_cast<subyte>(255_si));
         }
      }
      return(Image(Bitmap(width, height, Bitmap::PixelFormat::RGBA8, pixels.releaseAsArray())));
   }

   /** @brief The buttons every zoomable view shares, and a line saying where it stands. */
   static SafePointer<Component> navigationBar(const String& what, ViewportNavigator navigator,
                                               SafePointer<LogView> log) {
      SafePointer<Row>   bar     = SafePointer<Row>::create(6.0_sd);
      SafePointer<Label> reading = SafePointer<Label>::create(what + ": zoom 100%"_s);
      WeakPointer<Label> weak(reading);
      const auto         act = [navigator, log, what](const String& name, Function<void(ViewportNavigator)> step) {
                                  return(button(name, Function<void()>([navigator, log, what, name, step]() mutable {
               step.apply(navigator);
               log->append(String::format("{}: {} -> zoom {:.0f}%"_s, what, name, navigator.zoom() * 100.0_sd));
            })));
                               };

      auto onFit = Function<void(ViewportNavigator)>([](ViewportNavigator n) mutable {
            n.fitToWindow();
         });

      bar->addChild(SafePointer<Component>(act("Fit"_s, onFit)));
      bar->addChild(SafePointer<Component>(act("Actual size"_s, Function<void(ViewportNavigator)>(
                                                  [](ViewportNavigator n) mutable {
            n.actualSize();
         }))));
      auto onZoomIn = Function<void(ViewportNavigator)>([](ViewportNavigator n) mutable {
            n.zoomIn();
         });

      bar->addChild(SafePointer<Component>(act("In"_s, onZoomIn)));
      auto onZoomOut = Function<void(ViewportNavigator)>([](ViewportNavigator n) mutable {
            n.zoomOut();
         });

      bar->addChild(SafePointer<Component>(act("Out"_s, onZoomOut)));
      auto onReset = Function<void(ViewportNavigator)>([](ViewportNavigator n) mutable {
            n.reset();
         });

      bar->addChild(SafePointer<Component>(act("Reset"_s, onReset)));
      bar->addChild(SafePointer<Component>(reading));
      // Kept for the window's life: the playground never lets the view go.
      ViewportNavigator watched = navigator;

      (void)watched.addChangeListener(Function<void(ViewportNavigator)>([weak, what](ViewportNavigator changed) {
            SafePointer<Label> shown = weak.lock();

            if (shown) {
               shown->setText(String::format("{}: zoom {:.0f}%"_s, what, changed.zoom() * 100.0_sd));
            }
         }));
      return(SafePointer<Component>(bar));
   }

   /** @brief Every zoomable view at once: a photo viewer, a diagram, and the scene, sharing one navigator type. */
   static SafePointer<Component> zoomPane(SafePointer<LogView> log) {
      SafePointer<ImageView> photo = SafePointer<ImageView>::create(testPicture());

      photo->setNavigable(true);
      photo->setLayoutParameters(photo->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<DiagramView> diagram = SafePointer<DiagramView>::create();
      const Array<String>      names   = Array<String>::of("lang"_s, "io"_s, "time"_s, "util"_s, "net"_s, "http"_s,
                                                           "ui"_s);

      // Placed by hand, left to right by dependency: an arranged diagram keeps its nodes where the arrangement puts
      // them and refuses a drag, and this one is here to show nodes dragging and joining at any zoom.
      const Array<sint> columns = Array<sint>::of(3_si, 2_si, 1_si, 1_si, 1_si, 0_si, 0_si);
      const Array<sint> rows    = Array<sint>::of(1_si, 0_si, 2_si, 1_si, 0_si, 0_si, 2_si);

      for (sint i = 0_si; i < names.length(); ++i) {
         SafePointer<DiagramNode> node = SafePointer<DiagramNode>::create(names[i], names[i]);

         node->setPosition(Point(40.0_sd + 180.0_sd * static_cast<sdouble>(columns[i]),
                                 40.0_sd + 80.0_sd * static_cast<sdouble>(rows[i])));
         diagram->addNode(node);
      }
      (void)diagram->connect("io"_s, "lang"_s);
      (void)diagram->connect("time"_s, "lang"_s);
      (void)diagram->connect("util"_s, "lang"_s);
      (void)diagram->connect("net"_s, "io"_s);
      (void)diagram->connect("http"_s, "net"_s);
      (void)diagram->connect("ui"_s, "time"_s);
      diagram->setEditable(true);
      diagram->setGridShown(true);
      diagram->setNavigable(true);
      diagram->setLayoutParameters(diagram->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Column> left  = SafePointer<Column>::create(6.0_sd);
      SafePointer<Column> right = SafePointer<Column>::create(6.0_sd);

      left->addChild(navigationBar("Photo"_s, photo->navigator(), log));
      left->addChild(SafePointer<Component>(note("Wheel or pinch zooms about the pointer; drag pans; Command or Ctrl "
                                                 "with 0 fits, with 1 is actual size."_s)));
      left->addChild(SafePointer<Component>(photo));
      right->addChild(navigationBar("Diagram"_s, diagram->navigator(), log));
      right->addChild(SafePointer<Component>(note("Command or Ctrl with the wheel zooms; wheel or middle drag pans; "
                                                  "nodes still drag and join at any zoom."_s)));
      right->addChild(SafePointer<Component>(diagram));
      left->setLayoutParameters(left->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      right->setLayoutParameters(right->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Row> pane = SafePointer<Row>::create(12.0_sd);

      pane->addChild(SafePointer<Component>(left));
      pane->addChild(SafePointer<Component>(right));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   /** @brief Tool bars around a split holding a table: every layout a reader changes, saved and put back. */
   static SafePointer<Component> layoutPane(SafePointer<SrishtiWindow> shell, SafePointer<LogView> log) {
      SafePointer<ToolBarArea>        area  = SafePointer<ToolBarArea>::create();
      SafePointer<SplitView>          split = SafePointer<SplitView>::create(Orientation::HORIZONTAL);
      SafePointer<TableView<String> > table = SafePointer<TableView<String> >::create(
         SafePointer<TableModel<String> >(SafePointer<ModuleTable>::create()));
      SafePointer<Label> notes = note(
         "Drag the divider, carry or resize a heading, right-click a tool bar to move or hide it, then Save. "
         "Scramble changes everything; Restore puts back what was saved."_s);
      const Array<String> names = Array<String>::of("File"_s, "Edit"_s, "View"_s);

      for (sint i = 0_si; i < names.length(); ++i) {
         SafePointer<ToolBar> bar = SafePointer<ToolBar>::create();

         for (sint k = 0_si; k < 3_si; ++k) {
            const String caption = names[i] + " "_s + String::valueOf(k + 1_si);

            bar->addItem(SafePointer<Component>(SafePointer<Button>::create(caption)));
         }
         area->addToolBar(names[i].toLowerCase(), names[i], bar, i == 2_si ? ToolBarEdge::LEFT : ToolBarEdge::TOP);
      }
      split->addPane(SafePointer<Component>(notes), 1.0_sd);
      split->addPane(SafePointer<Component>(table), 2.0_sd);
      area->setContent(SafePointer<Component>(split));
      area->setLayoutParameters(area->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      // ACTION rises from everything inside the area -- the table's headings too -- so keep the area's own.
      auto onRaised = Function<void(SafePointer<Event>)>([log](SafePointer<Event> raised) mutable {
            ActionEvent *action = Class::tryCast<ActionEvent>(raised.getPointer());

            if (action != null && action->commandId().equals("toolbar.layout"_s)) {
               log->append("Tool bars changed from their menu"_s);
            }
         });

      (void)area->addEventListener(EventType::ACTION, onRaised);

      // What Save keeps: one text per thing, as an application would keep them in its preferences.
      SafePointer<Array<String> > kept = SafePointer<Array<String> >::create(Array<String>::filled(4_si));
      SafePointer<Row>            bar  = SafePointer<Row>::create(6.0_sd);

      auto onSave = Function<void()>([shell, area, split, table, kept, log]() mutable {
            kept.get()[0] = shell->window().saveGeometry();
            kept.get()[1] = area->saveState();
            kept.get()[2] = split->saveState();
            kept.get()[3] = table->saveColumnState();
            for (sint i = 0_si; i < 4_si; ++i) {
               log->append("Saved "_s + kept.get()[i]);
            }
         });

      bar->addChild(SafePointer<Component>(button("Save"_s, onSave)));
      bar->addChild(SafePointer<Component>(button("Scramble"_s, Function<void()>([area, split, table, log]() mutable {
            area->moveToolBar("file"_s, ToolBarEdge::BOTTOM, -1_si);
            area->setToolBarShown("edit"_s, !area->isToolBarShown("edit"_s));
            split->setPaneWeight(0_si, 3.0_sd);
            split->setPaneWeight(1_si, 1.0_sd);
            table->moveColumn(0_si, table->columnCount() - 1_si);
            log->append("Scrambled the tool bars, the divider and the columns"_s);
         }))));
      auto onRestore = Function<void()>([shell, area, split, table, kept, log]() mutable {
            if (kept.get()[0].isEmpty()) {
               log->append("Nothing saved yet"_s);
               return;
            }
            Window window = shell->window();

            log->append(String::format("Restored window {}, tool bars {}, split {}, columns {}"_s,
                                       window.restoreGeometry(kept.get()[0]), area->restoreState(kept.get()[1]),
                                       split->restoreState(kept.get()[2]), table->restoreColumnState(kept.get()[3])));
         });

      bar->addChild(SafePointer<Component>(button("Restore"_s, onRestore)));
      auto onRestoreDamaged = Function<void()>([shell, area, split, table, log]() mutable {
            Window window = shell->window();

            // Every one refuses and changes nothing: another kind, a newer version, a broken field, nonsense.
            log->append(String::format("Damaged: window {}, tool bars {}, split {}, columns {}"_s,
                                       window.restoreGeometry("srishti-window/9;bounds=1,2,3,4"_s),
                                       area->restoreState("srishti-split/1;panes=2"_s),
                                       split->restoreState("srishti-split/1;panes=2;weights=1,x"_s),
                                       table->restoreColumnState("rubbish"_s)));
         });

      bar->addChild(SafePointer<Component>(button("Restore damaged text"_s, onRestoreDamaged)));

      SafePointer<Column> pane = SafePointer<Column>::create(6.0_sd);

      pane->addChild(SafePointer<Component>(bar));
      pane->addChild(SafePointer<Component>(area));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   /** @brief A font combo box over a line of sample text, and a colour dialog with its eyedropper. */
   static SafePointer<Component> fontsPane(SafePointer<SrishtiWindow> shell, SafePointer<LogView> log) {
      SafePointer<FontComboBox> fonts  = SafePointer<FontComboBox>::create();
      SafePointer<FontSample>   sample = SafePointer<FontSample>::create();
      SafePointer<CheckBox>     mono   = SafePointer<CheckBox>::create("Families with \"Mono\" in the name only"_s);
      SafePointer<Label>        swatch = SafePointer<Label>::create("Colour: none picked yet"_s);
      WeakPointer<FontSample>   weakSample(sample);
      WeakPointer<FontComboBox> weakFonts(fonts);

      auto onFont = Function<void()>([weakSample, weakFonts, log]() mutable {
            SafePointer<FontSample>   shown  = weakSample.lock();
            SafePointer<FontComboBox> chosen = weakFonts.lock();

            if (shown && chosen) {
               shown->setFont(chosen->currentFont(20.0_sd));
               log->append("Font: "_s + chosen->currentFamily());
            }
         });

      (void)fonts->addEventListener(EventType::VALUE_CHANGED, onEvent(onFont));
      (void)mono->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weakFonts, mono, log]() mutable {
            SafePointer<FontComboBox> chosen = weakFonts.lock();

            if (!chosen) {
               return;
            }
            chosen->setFamilyFilter(mono->isSelected() ? Function<sbool(String)>([](String family) {
               return(family.contains("Mono"_s));
            }) : Function<sbool(String)>(null));
            log->append(String::format("Font list: {} families"_s, chosen->families().length()));
         })));
      sample->setFont(fonts->currentFont(20.0_sd));

      SafePointer<Row> colours = SafePointer<Row>::create(8.0_sd);

      auto onColourDial = Function<void()>([shell, swatch, log]() mutable {
            ColorDialog dialog("Choose a colour"_s, Color::of(0.2_sd, 0.5_sd, 0.9_sd));

            (void)dialog.show(shell->window());
            log->append(ScreenColorPicker::isSupported() ?
                        "Opened the colour dialog: Pick from Screen is offered"_s :
                        "Opened the colour dialog: this desktop cannot be picked from"_s);
         });

      colours->addChild(SafePointer<Component>(button("Colour dialog..."_s, onColourDial)));
      colours->addChild(SafePointer<Component>(button("Pick from screen"_s, Function<void()>([swatch, log]() mutable {
            if (!ScreenColorPicker::isSupported()) {
               log->append("ScreenColorPicker::isSupported() is false here"_s);
               return;
            }
            com::srishticpp::concurrent::CompletableFuture<Color> picked = ScreenColorPicker::pickColor();

            waitForPick(picked, swatch, log);
         }))));
      colours->addChild(SafePointer<Component>(swatch));

      SafePointer<Column> pane = SafePointer<Column>::create(10.0_sd);

      pane->addChild(SafePointer<Component>(fonts));
      pane->addChild(SafePointer<Component>(mono));
      pane->addChild(SafePointer<Component>(sample));
      pane->addChild(SafePointer<Component>(colours));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   /** @brief Reads a pick's answer on a later turn of the UI thread, where it arrives. */
   static void waitForPick(com::srishticpp::concurrent::CompletableFuture<Color> picked, SafePointer<Label> swatch,
                           SafePointer<LogView> log) {
      if (!picked.isDone()) {
         EventQueue::current().invokeLater(Function<void()>([picked, swatch, log]() {
               waitForPick(picked, swatch, log);
            }), com::srishticpp::time::Duration::ofMillis(30_sl));
         return;
      }
      try {
         com::srishticpp::concurrent::CompletableFuture<Color> done = picked;
         const Color          color = done.get();
         SafePointer<Label>   shown = swatch;
         SafePointer<LogView> told  = log;
         const String         text  = String::format(
            "#{:02X}{:02X}{:02X}"_s, static_cast<sint>(Math::round(color.red() * 255.0_sd)),
            static_cast<sint>(Math::round(color.green() * 255.0_sd)),
            static_cast<sint>(Math::round(color.blue() * 255.0_sd)));

         shown->setText("Colour: "_s + text);
         told->append("Picked "_s + text);
      } catch (const Throwable& gaveUp) {
         SafePointer<LogView> told = log;

         told->append("No colour: "_s + gaveUp.getMessage());
      }
   }

   /** @brief Text read aloud: voices, language, rate, volume, pause, resume, stop, and every report in the log. */
   static SafePointer<Component> speechPane(SafePointer<LogView> log) {
      SafePointer<SpeechSynthesizer> speaker = SafePointer<SpeechSynthesizer>::create();
      SafePointer<TextArea>          text    = SafePointer<TextArea>::create(
         "Srishti reads this aloud through the system's own voices. Pause it part-way, then resume."_s);
      const Array<Voice> voices = SpeechSynthesizer::availableVoices();
      SafePointer<Label> status = SafePointer<Label>::create(
         SpeechSynthesizer::isSupported() ? String::format("{} voices on this system"_s, voices.length()) :
         "No speech engine on this system: speaking is refused"_s);

      // The speech module runs handlers on its own thread; these write to the log, so they come to the UI thread.
      speaker->setHandlerExecutor(EventQueue::current().executor());
      speaker->setStateHandler(Function<void(SpeechState)>([log](SpeechState now) mutable {
            log->append(now == SpeechState::SPEAKING ? "Speech: speaking"_s : now == SpeechState::PAUSED ?
                        "Speech: paused"_s : "Speech: ready"_s);
         }));
      speaker->setFinishedHandler(Function<void(slong)>([log](slong utterance) mutable {
            log->append(String::format("Speech: utterance {} finished"_s, utterance));
         }));
      speaker->setErrorHandler(Function<void(slong, String)>([log](slong utterance, String why) mutable {
            log->append(String::format("Speech: utterance {} failed: {}"_s, utterance, why));
         }));
      SafePointer<Row> controls = SafePointer<Row>::create(6.0_sd);

      controls->addChild(SafePointer<Component>(button("Speak"_s, Function<void()>([speaker, text, log]() mutable {
            try {
               log->append(String::format("Speech: queued utterance {}"_s, speaker->speak(text->text())));
            } catch (const Throwable& refused) {
               log->append("Speech refused: "_s + refused.getMessage());
            }
         }))));
      controls->addChild(SafePointer<Component>(button("Pause"_s, Function<void()>([speaker, log]() mutable {
            if (speaker->canPause()) {
               speaker->pause();
            } else {
               log->append("This engine cannot pause"_s);
            }
         }))));
      controls->addChild(SafePointer<Component>(button("Resume"_s, Function<void()>([speaker]() mutable {
            speaker->resume();
         }))));
      controls->addChild(SafePointer<Component>(button("Stop"_s, Function<void()>([speaker]() mutable {
            speaker->stop();
         }))));
      auto onNextVoice = Function<void()>([speaker, voices, log]() mutable {
            if (voices.length() == 0_si) {
               log->append("No voices to choose from"_s);
               return;
            }
            sint at = -1_si;

            for (sint i = 0_si; i < voices.length(); ++i) {
               if (voices[i].equals(speaker->voice())) {
                  at = i;
               }
            }
            const Voice next = voices[(at + 1_si) % voices.length()];

            speaker->setVoice(next);
            log->append(String::format("Voice: {} ({})"_s, next.name(), next.language()));
         });

      controls->addChild(SafePointer<Component>(button("Next voice"_s, onNextVoice)));
      controls->addChild(SafePointer<Component>(button("French"_s, Function<void()>([speaker, log]() mutable {
            log->append(speaker->setLanguage("fr"_s) ? "Voice: "_s + speaker->voice().name() :
                        "No French voice installed"_s);
         }))));

      SafePointer<Slider> rate   = SafePointer<Slider>::create(-1.0_sd, 1.0_sd, 0.0_sd);
      SafePointer<Slider> volume = SafePointer<Slider>::create(0.0_sd, 1.0_sd, 1.0_sd);

      (void)rate->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([speaker, rate]() mutable {
            speaker->setRate(rate->value());
         })));
      (void)volume->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([speaker, volume]() mutable {
            speaker->setVolume(volume->value());
         })));
      SafePointer<Row> sliders = SafePointer<Row>::create(8.0_sd);

      rate->setLayoutParameters(rate->layoutParameters().withGrow(1.0_sd));
      volume->setLayoutParameters(volume->layoutParameters().withGrow(1.0_sd));
      sliders->addChild(SafePointer<Component>(SafePointer<Label>::create("Rate"_s)));
      sliders->addChild(SafePointer<Component>(rate));
      sliders->addChild(SafePointer<Component>(SafePointer<Label>::create("Volume"_s)));
      sliders->addChild(SafePointer<Component>(volume));

      SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);

      text->setLayoutParameters(text->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      pane->addChild(SafePointer<Component>(controls));
      pane->addChild(SafePointer<Component>(sliders));
      pane->addChild(SafePointer<Component>(status));
      pane->addChild(SafePointer<Component>(text));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

   /** @brief Windows that are not rectangles, or not there for the pointer, and what this desktop can do of each. */
   static SafePointer<Component> windowsPane(SafePointer<SrishtiWindow> shell, SafePointer<LogView> log) {
      SafePointer<Column> pane = SafePointer<Column>::create(8.0_sd);
      SafePointer<Row>    row  = SafePointer<Row>::create(8.0_sd);
      // A handle holding a null-state window, not a null handle: create(null) would be the latter.
      SafePointer<Window> open = SafePointer<Window>::create(Window(null));

      row->addChild(SafePointer<Component>(button("Round window"_s, Function<void()>([shell, open, log]() mutable {
            SafePointer<Face> disc = SafePointer<Face>::create("Press \"Close it\" to close"_s);
            const Rectangle at     = shell->window().bounds();
            Window face            = Window::builder().title("Round"_s)
                                     .bounds(Rectangle(at.x() + at.width() / 2.0_sd - 110.0_sd, at.y() + 140.0_sd,
                                                       220.0_sd, 220.0_sd))
                                     .kind(WindowKind::POPUP).owner(shell->window())
                                     .content(SafePointer<Component>(disc))
                                     .build();

            face.setTransparentBackground(true);
            face.setShape(PathBuilder().addEllipse(Rectangle(0.0_sd, 0.0_sd, 220.0_sd, 220.0_sd)).build());
            face.show();
            log->append(String::format("Round window: clear background {}, shape {}"_s,
                                       face.supportsTransparentBackground() ? "supported"_s : "not supported"_s,
                                       face.supportsShape() ? "supported"_s : "not supported"_s));
            if (!open->isNull() && !open->isClosed()) {
               open->close();
            }
            open.get() = face;
         }))));
      auto onClickThrough = Function<void()>([shell, open, log]() mutable {
            const Rectangle at = shell->window().bounds();
            Window overlay     = Window::builder().title("Overlay"_s)
                                 .bounds(Rectangle(at.x() + 40.0_sd, at.y() + 120.0_sd, 360.0_sd, 120.0_sd))
                                 .kind(WindowKind::POPUP).owner(shell->window())
                                 .content(SafePointer<Component>(SafePointer<Face>::create(
                                                                    "Clicks pass through me"_s)))
                                 .build();

            overlay.setTransparentBackground(true);
            overlay.setInputTransparent(true);
            overlay.setOpacity(0.8_sd);
            overlay.show();
            log->append(String::format("Overlay: input transparency {}"_s,
                                       overlay.supportsInputTransparency() ? "supported"_s : "not supported"_s));
            if (!open->isNull() && !open->isClosed()) {
               open->close();
            }
            open.get() = overlay;
         });

      row->addChild(SafePointer<Component>(button("Click-through overlay"_s, onClickThrough)));
      row->addChild(SafePointer<Component>(button("Close it"_s, Function<void()>([open, log]() mutable {
            if (!open->isNull() && !open->isClosed()) {
               open->close();
               log->append("Closed the shaped window"_s);
            }
         }))));
      pane->addChild(SafePointer<Component>(row));
      pane->addChild(SafePointer<Component>(note(
                                               "The round window is cut to a circle: press just outside the circle "
                                               "and the press goes to what is behind. The overlay lets every press "
                                               "through; press the window under it."_s)));
      pane->setLayoutParameters(pane->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      return(SafePointer<Component>(pane));
   }

private:
   static Function<void(SafePointer<Event>)> onEvent(Function<void()> action) {
      return(Function<void(SafePointer<Event>)>([action](SafePointer<Event>) mutable {
            action.apply();
         }));
   }

   static SafePointer<Button> button(const String& text, Function<void()> action) {
      SafePointer<Button> made = SafePointer<Button>::create(text);

      (void)made->addEventListener(EventType::ACTION, onEvent(action));
      return(made);
   }

   static SafePointer<CheckBox> check(const String& text, sbool selected, Function<void(sbool)> action) {
      SafePointer<CheckBox> made = SafePointer<CheckBox>::create(text);

      made->setSelected(selected);
      WeakPointer<CheckBox> weak(made);

      (void)made->addEventListener(EventType::VALUE_CHANGED, onEvent(Function<void()>([weak, action]() mutable {
            SafePointer<CheckBox> box = weak.lock();

            if (box) {
               action.apply(box->isSelected());
            }
         })));
      return(made);
   }

   /** @brief A line of instructions, wrapped to the width it is given rather than cut short with an ellipsis. */
   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> made = SafePointer<Label>::create(text);

      made->setOverflow(Label::Overflow::WRAP);
      return(made);
   }

   static Color colour(sdouble red, sdouble green, sdouble blue) {
      return(Color::of(red, green, blue));
   }
};
} // namespace com::example::ui::graphics

SRISHTI_UI_MAIN(com::example::ui::graphics::ScenePlayground)
