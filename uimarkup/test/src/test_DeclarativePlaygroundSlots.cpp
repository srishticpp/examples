// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundSlots.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the playground tags the completeness audit found on no page: the slots and images
 *              page (ImageView, Effect, Tooltip, CustomCursor, PdfEditor), the media page's map polygons and the
 *              windows page's plain Window.
 */

#include "com/example/ui/declarative/MediaPage.hpp"
#include "com/example/ui/declarative/SlotsController.hpp"
#include "com/example/ui/declarative/SlotsPage.hpp"
#include "com/example/ui/declarative/WindowsController.hpp"
#include "com/example/ui/declarative/WindowsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/ImageView.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/ToggleButton.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/map/MapView.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/pdf/PdfEditor.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::MediaPage;
using com::example::ui::declarative::SlotsController;
using com::example::ui::declarative::SlotsPage;
using com::example::ui::declarative::WindowsController;
using com::example::ui::declarative::WindowsPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::ImageView;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::ToggleButton;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::map::MapView;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::pdf::PdfEditor;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the pages the completeness audit filled.
class SlotsCheck final {
public:
   SlotsCheck() = delete;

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
      SlotsPage::prepareApplication();
      return(MarkupLoader().loadDocument(SlotsPage::document(), "views/slots.xml"_s, SlotsPage::options()));
   }

   static sbool logged(const SafePointer<SlotsController>& controller, const String& line) {
      for (const SafePointer<Component>& child : controller->log()->children()) {
         const SafePointer<Label> label = Class::tryCast<Label>(child);

         if (!label.isNull() && label->text().contains(line)) {
            return(true);
         }
      }
      return(false);
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Point origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), component->bounds().width(), component->bounds().height()));
   }
};
} // namespace

// The images are read through the opener and decoded, each view in its own scale mode, the disabled one too.
TEST(DeclarativePlaygroundSlotsTest, EveryImageViewShowsTheBadgeThroughTheOpener) {
   SlotsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = SlotsCheck::load();

      SlotsPage::open(loaded);
      robot.settle();
      for (const String& name : Array<String>::of("fit"_s, "fill"_s, "none"_s, "faded"_s, "off"_s)) {
         const SafePointer<ImageView> view = loaded.lookup<ImageView>(name);

         ASSERT_FALSE(view->image().isNull()) << name;
         EXPECT_EQ(view->image().logicalSize().width(), 96.0_sd) << name;
         EXPECT_GT(SlotsCheck::inWindow(SafePointer<Component>(view)).height(), 30.0_sd) << name;
      }
      EXPECT_FALSE(loaded.lookup<ImageView>("off"_s)->isEnabled());
      loaded.window().close();
   }));
}

// Every slot value reaches its component: an effect, both kinds of rich tooltip, a custom cursor.
TEST(DeclarativePlaygroundSlotsTest, TheSlotValuesReachTheirButtons) {
   SlotsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = SlotsCheck::load();

      SlotsPage::open(loaded);
      robot.settle();
      EXPECT_FALSE(loaded.lookup<Button>("shadow"_s)->effect().isNull());
      EXPECT_FALSE(loaded.lookup<Button>("plainTip"_s)->richTooltip().isNull());
      EXPECT_FALSE(loaded.lookup<Button>("titledTip"_s)->richTooltip().isNull());
      EXPECT_FALSE(loaded.lookup<Button>("cross"_s)->customCursor().isNull());
      loaded.window().close();
   }));
}

// The PDF editor opens the document through the opener; the click handler logs; Reset logs too.
TEST(DeclarativePlaygroundSlotsTest, ThePdfEditorOpensAndTheBenchWorks) {
   SlotsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = SlotsCheck::load();
      SafePointer<SlotsController> controller = Class::tryCast<SlotsController>(loaded.controller());

      SlotsPage::open(loaded);
      robot.settle();
      EXPECT_EQ(loaded.lookup<PdfEditor>("editor"_s)->pageCount(), 1_si);
      controller->imageClicked();
      controller->toggleEnabled();
      robot.settle();
      EXPECT_TRUE(SlotsCheck::logged(controller, "Image clicked"_s));
      EXPECT_FALSE(loaded.lookup<PdfEditor>("editor"_s)->isEnabledInTree());
      controller->reset();
      robot.settle();
      EXPECT_TRUE(loaded.lookup<PdfEditor>("editor"_s)->isEnabledInTree());
      EXPECT_TRUE(SlotsCheck::logged(controller, "Reset"_s));
      loaded.window().close();
   }));
}

// Reset puts both toggle buttons back as the page made them, after each was turned the other way.
TEST(DeclarativePlaygroundSlotsTest, ResetPutsTheToggleButtonsBack) {
   SlotsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = SlotsCheck::load();
      SafePointer<SlotsController> controller = Class::tryCast<SlotsController>(loaded.controller());

      SlotsPage::open(loaded);
      robot.settle();
      SafePointer<ToggleButton> bold   = loaded.lookup<ToggleButton>("toggle"_s);
      SafePointer<ToggleButton> italic = loaded.lookup<ToggleButton>("toggleOn"_s);

      bold->setSelected(true);
      italic->setSelected(false);
      robot.settle();
      controller->reset();
      robot.settle();
      EXPECT_FALSE(bold->isSelected());
      EXPECT_TRUE(italic->isSelected());
      loaded.window().close();
   }));
}

// The page fits the playground's work area, and the PDF editor has room.
TEST(DeclarativePlaygroundSlotsTest, ThePageFitsItsWindow) {
   SlotsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = SlotsCheck::load();

      SlotsPage::open(loaded);
      robot.settle();
      const Rectangle window = SlotsCheck::inWindow(loaded.component());
      const Rectangle editor = SlotsCheck::inWindow(SafePointer<Component>(loaded.lookup<PdfEditor>("editor"_s)));
      const Rectangle cross  = SlotsCheck::inWindow(SafePointer<Component>(loaded.lookup<Button>("cross"_s)));

      EXPECT_GT(editor.height(), 200.0_sd);
      EXPECT_LE(editor.right(), window.right() + 0.5_sd);
      EXPECT_LE(cross.bottom(), window.bottom() + 0.5_sd);
      loaded.window().close();
   }));
}

// The media page's map holds its two polygons, the filled one and the outlined one.
TEST(DeclarativePlaygroundSlotsTest, TheMapHoldsItsPolygons) {
   SlotsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      MediaPage::prepareApplication();
      const LoadedUi loaded = MarkupLoader().loadDocument(MediaPage::document(), "views/media.xml"_s,
                                                          MediaPage::options());

      MediaPage::open(loaded);
      robot.settle();
      EXPECT_EQ(loaded.lookup<MapView>("map"_s)->polygons().length(), 2_si);
      loaded.window().close();
   }));
}

// The windows page's Plain window opens a document whose root is a Window tag, with its title.
TEST(DeclarativePlaygroundSlotsTest, ThePlainWindowOpensFromItsDocument) {
   SlotsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = MarkupLoader().loadDocument(WindowsPage::document(), "views/windows.xml"_s,
                                                          MarkupLoadOptions());
      SafePointer<WindowsController> controller = Class::tryCast<WindowsController>(loaded.controller());

      WindowsPage::open(loaded);
      robot.settle();
      controller->showWindow();
      robot.settle();
      const LoadedUi shown = controller->lastShown();

      ASSERT_FALSE(shown.isNull());
      EXPECT_TRUE(shown.isWindow());
      EXPECT_EQ(shown.window().title(), "A plain window"_s);
      shown.window().close();
      loaded.window().close();
   }));
}
