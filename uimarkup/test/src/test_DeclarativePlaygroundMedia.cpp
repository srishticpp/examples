// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundMedia.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's media page: it loads its resources through its
 *              opener, the views take their tags, the bound views follow their sources both ways, Reset puts them
 *              back, and the log keeps its room.
 */

#include "com/example/ui/declarative/MediaController.hpp"
#include "com/example/ui/declarative/MediaPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/LottieView.hpp"
#include "com/srishticpp/ui/control/Slider.hpp"
#include "com/srishticpp/ui/control/TextField.hpp"
#include "com/srishticpp/ui/control/VideoView.hpp"
#include "com/srishticpp/ui/control/VirtualKeyboard.hpp"
#include "com/srishticpp/ui/diagram/DiagramView.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/map/MapView.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/particles/ParticleSystem.hpp"
#include "com/srishticpp/ui/particles/ParticleView.hpp"
#include "com/srishticpp/ui/scene/GraphicsItem.hpp"
#include "com/srishticpp/ui/scene/GraphicsScene.hpp"
#include "com/srishticpp/ui/scene/GraphicsView.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/ui/scene3d/SceneView3D.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::MediaController;
using com::example::ui::declarative::MediaPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::LottieView;
using com::srishticpp::ui::control::Slider;
using com::srishticpp::ui::control::TextField;
using com::srishticpp::ui::control::VideoView;
using com::srishticpp::ui::control::VirtualKeyboard;
using com::srishticpp::ui::diagram::DiagramView;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::map::GeoPoint;
using com::srishticpp::ui::map::MapView;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::time::Duration;
using com::srishticpp::ui::particles::ParticleView;
using com::srishticpp::ui::scene::GraphicsItem;
using com::srishticpp::ui::scene::GraphicsView;
using com::srishticpp::ui::scene3d::SceneView3D;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded media page.
class MediaCheck final {
public:
   MediaCheck() = delete;

   /// Runs @p test on the UI thread of a headless application, and leaves the theme and style sheets as it found them.
   static void onUiThread(Function<void(UiRobot)> test) {
      UiTest::run(Function<SafePointer<Component>()>([]() {
            return(SafePointer<Component>(SafePointer<Column>::create()));
         }), Function<void(UiRobot)>([test](UiRobot robot) mutable {
            test.apply(robot);
            for (const StyleSheet& sheet : Application::styleSheets()) {
               (void)Application::removeStyleSheet(sheet);
            }
            ThemeManager::clearOverride();
         }));
   }

   static LoadedUi load() {
      MediaPage::prepareApplication();
      return(MarkupLoader().loadDocument(MediaPage::document(), "views/media.xml"_s, MediaPage::options()));
   }

   static sbool logged(const SafePointer<MediaController>& controller, const String& line) {
      for (const SafePointer<Component>& child : controller->log()->children()) {
         const SafePointer<Label> label = Class::tryCast<Label>(child);

         if (!label.isNull() && label->text().contains(line)) {
            return(true);
         }
      }
      return(false);
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Rectangle local  = component->bounds();
      const Point     origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), local.width(), local.height()));
   }

   /// Every visible component under @p component that reaches outside @p area, named with where it is.
   static void outside(const SafePointer<Component>& component, const Rectangle& area, DynamicArray<String>& found) {
      if (!component->isVisible()) {
         return;
      }
      const Rectangle   at    = inWindow(component);
      constexpr sdouble slack = 0.5_sd;

      // Half a pixel: a layout that rounds to the pixel grid may land a hair past an edge it fits.
      if (at.x() < area.x() - slack || at.y() < area.y() - slack || at.right() > area.right() + slack ||
          at.bottom() > area.bottom() + slack) {
         found.add(String::format("{} at {}"_s, component->getClass().getSimpleName(), at));
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      // What a scroll view holds is scrolled and clipped by it: a page larger than a PDF viewer is read by scrolling.
      if (!container.isNull() && Class::tryCast<ScrollView>(component).isNull()) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }
};
} // namespace

TEST(DeclarativePlaygroundMediaTest, TheResourcesComeThroughTheOpenerAndEveryViewIsBuilt) {
   MediaCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MediaCheck::load();

      MediaPage::open(loaded);
      robot.settle();
      EXPECT_EQ(loaded.lookup<LottieView>("lottie"_s)->composition().name(), "Turning square"_s);
      EXPECT_FALSE(loaded.lookup<VideoView>("video"_s)->source().isNull());
      EXPECT_EQ(loaded.lookup<GraphicsView>("graphics"_s)->scene().items().length(), 4_si);
      EXPECT_EQ(loaded.lookup<SceneView3D>("scene3d"_s)->scene().root().children().length(), 2_si);
      EXPECT_EQ(loaded.lookup<MapView>("map"_s)->markers().length(), 2_si);
      EXPECT_EQ(loaded.lookup<DiagramView>("diagram"_s)->nodeCount(), 3_si);
      EXPECT_EQ(loaded.lookup<VirtualKeyboard>("keys"_s)->layouts().length(), 2_si);
      loaded.window().close();
   }));
}

// The bound sources follow the views and the views their sources, and Reset puts every source back.
TEST(DeclarativePlaygroundMediaTest, TheBoundViewsFollowTheirSourcesAndResetPutsThemBack) {
   MediaCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MediaCheck::load();
      SafePointer<MediaController> controller = Class::tryCast<MediaController>(loaded.controller());
      SafePointer<MapView>         map        = loaded.lookup<MapView>("map"_s);
      SafePointer<DiagramView>     diagram    = loaded.lookup<DiagramView>("diagram"_s);
      SafePointer<VirtualKeyboard> keys       = loaded.lookup<VirtualKeyboard>("keys"_s);

      ASSERT_FALSE(controller.isNull());
      MediaPage::open(loaded);
      robot.settle();
      EXPECT_EQ(diagram->selectedNodeId(), "review"_s);
      diagram->setSelectedNodeId("done"_s);
      EXPECT_EQ(controller->nodeProperty().get(), "done"_s);
      EXPECT_TRUE(MediaCheck::logged(controller, "Diagram node: done"_s));
      controller->flyAway();
      EXPECT_EQ(map->center(), GeoPoint(48.8566_sd, 2.3522_sd));   // the place set, not its round trip
      EXPECT_EQ(controller->centerProperty().get(), GeoPoint(48.8566_sd, 2.3522_sd));
      EXPECT_EQ(map->zoomLevel(), 6.0_sd);
      map->setZoomLevel(8.0_sd);
      EXPECT_EQ(controller->zoomProperty().get(), 8.0_sd);
      keys->setCurrentLayoutIndex(1_si);
      keys->setShifted(true);
      EXPECT_EQ(controller->layoutProperty().get(), 1_si);
      EXPECT_TRUE(controller->shiftProperty().get());
      controller->togglePlaying();
      EXPECT_FALSE(loaded.lookup<LottieView>("lottie"_s)->isPlaying());   // through its binding, not by injection
      EXPECT_FALSE(controller->animatingProperty().get());
      // The slider under the animation and the animation share one position, bound both ways through the controller.
      SafePointer<LottieView> lottie = loaded.lookup<LottieView>("lottie"_s);
      SafePointer<Slider>     scrub  = loaded.lookup<Slider>("position"_s);

      scrub->setValue(0.5_sd);
      EXPECT_EQ(lottie->progress(), 0.5_sd);
      EXPECT_EQ(controller->positionProperty().get(), 0.5_sd);
      lottie->setProgress(0.25_sd);
      EXPECT_EQ(scrub->value(), 0.25_sd);
      // What no source holds, moved by the reader: an item dragged, the 3D camera turned, the video's place, the
      // particles grown.
      SafePointer<GraphicsView> drawing = loaded.lookup<GraphicsView>("graphics"_s);
      SafePointer<SceneView3D>  solid   = loaded.lookup<SceneView3D>("scene3d"_s);
      SafePointer<VideoView>    video   = loaded.lookup<VideoView>("video"_s);
      SafePointer<ParticleView> sparks  = loaded.lookup<ParticleView>("particles"_s);
      SafePointer<GraphicsItem> card    = drawing->scene().items()[0_si];
      const Point cardAt     = card->position();
      const sdouble yaw      = solid->yaw();
      const sdouble distance = solid->distance();

      card->setPosition(Point(cardAt.x() + 50.0_sd, cardAt.y() + 30.0_sd));
      solid->setCamera(yaw + 40.0_sd, solid->pitch(), distance + 2.0_sd);
      video->seek(Duration::ofMillis(500_sl));   // headless there is no decoder to move it; Reset still rewinds it
      sparks->system().step(0.5_sd);
      ASSERT_GT(sparks->system().particleCount(), 0_si);
      controller->reset();
      robot.settle();
      EXPECT_EQ(diagram->selectedNodeId(), "review"_s);
      EXPECT_EQ(controller->nodeProperty().get(), "review"_s);
      EXPECT_EQ(map->center(), GeoPoint(17.385_sd, 78.4867_sd));
      EXPECT_EQ(map->zoomLevel(), 4.0_sd);
      EXPECT_EQ(keys->currentLayoutIndex(), 0_si);
      EXPECT_FALSE(keys->isShifted());
      EXPECT_TRUE(lottie->isPlaying());
      EXPECT_TRUE(controller->animatingProperty().get());
      EXPECT_EQ(lottie->progressProperty().get(), 0.0_sd);   // the position the slider set, put back
      EXPECT_EQ(controller->positionProperty().get(), 0.0_sd);
      EXPECT_EQ(scrub->value(), 0.0_sd);
      EXPECT_EQ(card->position(), cardAt);
      EXPECT_DOUBLE_EQ(solid->yaw(), yaw);
      EXPECT_DOUBLE_EQ(solid->distance(), distance);
      EXPECT_EQ(video->position(), Duration::ofMillis(0_sl));
      EXPECT_FALSE(video->isPlaying());
      EXPECT_TRUE(sparks->isPlaying());
      EXPECT_LT(sparks->system().particleCount(), 5_si);   // started over: at most what was born since
      loaded.window().close();
   }));
}

// A clip no platform decodes is reported to the log, whenever its reader gets to it, and nothing throws.
TEST(DeclarativePlaygroundMediaTest, AClipThatCannotPlayIsReported) {
   MediaCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MediaCheck::load();
      SafePointer<MediaController> controller = Class::tryCast<MediaController>(loaded.controller());

      MediaPage::open(loaded);
      robot.settle();
      controller->playVideo();
      // Waited for by the event, not a count of settles: the failure comes from the view's reader thread, and how
      // soon depends on the platform. On macOS the first open loads the video backends, about 90 ms, which 200
      // settles (4 ms there) never reached.
      const slong deadline = System::nanoTime() + 10000000000_sl;

      while (!MediaCheck::logged(controller, "Video failed"_s) && System::nanoTime() < deadline) {
         robot.settle();
         Thread::sleep(1_sl);
      }
      EXPECT_TRUE(MediaCheck::logged(controller, "Video failed"_s));
      loaded.window().close();
   }));
}

// Every event is a line of the log: fifty of them, and every view keeps the room it had. Headless, the window opens
// clamped to a smaller screen, where two views stacked in one column once left the map 24 pixels.
TEST(DeclarativePlaygroundMediaTest, TheViewsKeepTheirRoomAsTheLogFills) {
   MediaCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MediaCheck::load();
      SafePointer<MediaController> controller = Class::tryCast<MediaController>(loaded.controller());
      const Array<String> ids = Array<String>::of("video"_s, "camera"_s, "lottie"_s, "particles"_s, "graphics"_s,
                                                  "scene3d"_s, "map"_s, "diagram"_s, "keys"_s);

      MediaPage::open(loaded);
      robot.settle();
      DynamicArray<Rectangle> before(ids.length());

      for (const String& id : ids) {
         const Rectangle bounds = MediaCheck::inWindow(loaded.lookup<Component>(id));

         EXPECT_GT(bounds.height(), 60.0_sd) << id;
         before.add(bounds);
      }
      for (sint i = 0_si; i < 50_si; ++i) {
         controller->togglePlaying();
         robot.settle();
         for (sint at = 0_si; at < ids.length(); ++at) {
            ASSERT_EQ(MediaCheck::inWindow(loaded.lookup<Component>(ids[at])), before[at]) << ids[at];
         }
      }
      loaded.window().close();
   }));
}

// Every component of the page, not only the ones a test names, stays inside the window the page opens in.
TEST(DeclarativePlaygroundMediaTest, EveryComponentFitsItsWindow) {
   MediaCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MediaCheck::load();

      MediaPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      MediaCheck::outside(loaded.component(), MediaCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      loaded.window().close();
   }));
}
