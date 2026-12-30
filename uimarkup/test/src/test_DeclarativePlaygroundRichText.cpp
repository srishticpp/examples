// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundRichText.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's rich text page: its resource comes through the
 *              opener, the bound editor follows its sources both ways, the reader's typing and the toolbar reach the
 *              sources, the page's switches reach every component, and Reset puts everything back.
 */
#include "com/example/ui/declarative/RichTextController.hpp"
#include "com/example/ui/declarative/RichTextPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/richtext/ParagraphStyle.hpp"
#include "com/srishticpp/ui/richtext/RichTextEditor.hpp"
#include "com/srishticpp/ui/richtext/RichTextOutlineView.hpp"
#include "com/srishticpp/ui/richtext/RichTextToolbar.hpp"
#include "com/srishticpp/ui/richtext/RichTextToolbarPreset.hpp"
#include "com/srishticpp/ui/richtext/SrishtiRichTextEditor.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::RichTextController;
using com::example::ui::declarative::RichTextPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::richtext::ParagraphStyle;
using com::srishticpp::ui::richtext::RichTextDocument;
using com::srishticpp::ui::richtext::RichTextEditor;
using com::srishticpp::ui::richtext::RichTextOutlineView;
using com::srishticpp::ui::richtext::RichTextToolbar;
using com::srishticpp::ui::richtext::RichTextToolbarPreset;
using com::srishticpp::ui::richtext::SrishtiRichTextEditor;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded rich text page.
class RichTextCheck final {
public:
   RichTextCheck() = delete;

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
      RichTextPage::prepareApplication();
      return(MarkupLoader().loadDocument(RichTextPage::document(), "views/richtext.xml"_s, RichTextPage::options()));
   }

   static sbool logged(const SafePointer<RichTextController>& controller, const String& line) {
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

TEST(DeclarativePlaygroundRichTextTest, TheResourceComesThroughTheOpenerAndEveryComponentIsBuilt) {
   RichTextCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = RichTextCheck::load();

      RichTextPage::open(loaded);
      robot.settle();
      SafePointer<RichTextEditor> notes = loaded.lookup<RichTextEditor>("notes"_s);

      EXPECT_EQ(notes->document().block(0_si).style().kind(), ParagraphStyle::Kind::HEADING_1);
      EXPECT_EQ(loaded.lookup<RichTextToolbar>("toolbar"_s)->editor().getPointer(), notes.getPointer());
      SafePointer<RichTextOutlineView> outline = loaded.lookup<RichTextOutlineView>("outline"_s);

      EXPECT_EQ(outline->editor().getPointer(), notes.getPointer());
      EXPECT_EQ(outline->rows().length(), 3_si);   // "Release notes" and its two sections
      SafePointer<SrishtiRichTextEditor> field = loaded.lookup<SrishtiRichTextEditor>("field"_s);

      EXPECT_EQ(field->toolbarPreset(), RichTextToolbarPreset::MINIMAL);
      EXPECT_EQ(field->document().block(0_si).style().kind(), ParagraphStyle::Kind::HEADING_2);
      EXPECT_TRUE(loaded.lookup<RichTextEditor>("empty"_s)->document().toPlainText().isEmpty());
      loaded.window().close();
   }));
}

// The bound sources follow the editor and the editor its sources; typing reaches the source and the log, and Reset puts
// the notes, the field and the editable flag back.
TEST(DeclarativePlaygroundRichTextTest, TheBoundEditorFollowsItsSourcesAndResetPutsThemBack) {
   RichTextCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = RichTextCheck::load();
      SafePointer<RichTextController>    controller = Class::tryCast<RichTextController>(loaded.controller());
      SafePointer<RichTextEditor>        notes      = loaded.lookup<RichTextEditor>("notes"_s);
      SafePointer<SrishtiRichTextEditor> field      = loaded.lookup<SrishtiRichTextEditor>("field"_s);
      const RichTextDocument first      = notes->document();
      const RichTextDocument fieldFirst = field->document();

      ASSERT_FALSE(controller.isNull());
      RichTextPage::open(loaded);
      robot.settle();
      // The page opens a window of its own, which the robot does not drive: the editor is driven through its API, and
      // uimarkup's MarkupRichTextTest drives the same binding through the window's input path.
      notes->selectAll();
      notes->insertText("Typed by the reader"_s);
      robot.settle();
      EXPECT_EQ(controller->notesProperty().get().toPlainText(), "Typed by the reader"_s);
      EXPECT_TRUE(RichTextCheck::logged(controller, "Notes: 1 blocks, 19 characters"_s));
      controller->toggleEditable();
      EXPECT_FALSE(notes->isEditable());
      notes->insertText("x"_s);
      EXPECT_EQ(notes->document().toPlainText(), "Typed by the reader"_s);
      controller->replaceNotes();
      EXPECT_EQ(notes->document().blockCount(), 2_si);
      field->setText("Changed field"_s);
      field->setToolbarPreset(RichTextToolbarPreset::FULL);
      controller->reset();
      robot.settle();
      EXPECT_TRUE(notes->document().equals(first));
      EXPECT_TRUE(notes->isEditable());
      EXPECT_TRUE(field->document().equals(fieldFirst));
      EXPECT_EQ(field->toolbarPreset(), RichTextToolbarPreset::MINIMAL);
      loaded.window().close();
   }));
}

// The page's switches reach every component, and Reset puts them back: disabled and enabled again, turned right to
// left, themed and styled, the notes are an enabled, editable editor once more.
TEST(DeclarativePlaygroundRichTextTest, TheSwitchesReachEveryComponent) {
   RichTextCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = RichTextCheck::load();
      SafePointer<RichTextController> controller = Class::tryCast<RichTextController>(loaded.controller());
      SafePointer<RichTextEditor>     notes      = loaded.lookup<RichTextEditor>("notes"_s);

      RichTextPage::open(loaded);
      robot.settle();
      controller->toggleEnabled();
      robot.settle();
      EXPECT_FALSE(notes->isEnabledInTree());
      EXPECT_FALSE(loaded.lookup<Component>("outline"_s)->isEnabledInTree());
      EXPECT_FALSE(loaded.lookup<Component>("field"_s)->isEnabledInTree());
      controller->toggleEnabled();
      controller->toggleDirection();
      controller->nextTheme();
      controller->toggleStyleSheet();
      robot.settle();
      controller->reset();
      robot.settle();
      EXPECT_TRUE(notes->isEnabledInTree());
      EXPECT_TRUE(notes->isEditable());
      loaded.window().close();
   }));
}

// Every event is a line of the log: fifty of them, and every component keeps the room it had.
TEST(DeclarativePlaygroundRichTextTest, TheComponentsKeepTheirRoomAsTheLogFills) {
   RichTextCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = RichTextCheck::load();
      SafePointer<RichTextController> controller = Class::tryCast<RichTextController>(loaded.controller());
      const Array<String> ids = Array<String>::of("outline"_s, "toolbar"_s, "field"_s, "empty"_s);

      RichTextPage::open(loaded);
      robot.settle();
      DynamicArray<Rectangle> before(ids.length());

      for (const String& id : ids) {
         const Rectangle bounds = RichTextCheck::inWindow(loaded.lookup<Component>(id));

         EXPECT_GT(bounds.height(), 20.0_sd) << id;
         before.add(bounds);
      }
      for (sint i = 0_si; i < 50_si; ++i) {
         controller->toggleEditable();
         robot.settle();
         for (sint at = 0_si; at < ids.length(); ++at) {
            ASSERT_EQ(RichTextCheck::inWindow(loaded.lookup<Component>(ids[at])), before[at]) << ids[at];
         }
      }
      loaded.window().close();
   }));
}

// Every component of the page, not only the ones a test names, stays inside the window the page opens in.
TEST(DeclarativePlaygroundRichTextTest, EveryComponentFitsItsWindow) {
   RichTextCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = RichTextCheck::load();

      RichTextPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      RichTextCheck::outside(loaded.component(), RichTextCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      loaded.window().close();
   }));
}
