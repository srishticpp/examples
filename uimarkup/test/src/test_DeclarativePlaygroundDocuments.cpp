// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_DeclarativePlaygroundDocuments.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the declarative playground's documents page: it loads its resources through its
 *              opener, fits its window, the log keeps its room, the bound views follow their sources both ways, and
 *              Reset puts them back.
 */

#include "com/example/ui/declarative/DocumentsController.hpp"
#include "com/example/ui/declarative/DocumentsPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/control/CodeView.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/LogView.hpp"
#include "com/srishticpp/ui/control/MarkdownView.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/control/WebView.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/pdf/PdfViewer.hpp"
#include "com/srishticpp/ui/style/StyleSheet.hpp"
#include "com/srishticpp/ui/svg/SvgView.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

using namespace com::srishticpp::lang;
using com::example::ui::declarative::DocumentsController;
using com::example::ui::declarative::DocumentsPage;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::control::CodeView;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::LogView;
using com::srishticpp::ui::control::MarkdownView;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::control::WebView;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::pdf::PdfViewer;
using com::srishticpp::ui::style::StyleSheet;
using com::srishticpp::ui::svg::SvgView;
using com::srishticpp::ui::theme::ThemeManager;

namespace {
/// Checks over the loaded documents page.
class DocumentsCheck final {
public:
   DocumentsCheck() = delete;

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
      DocumentsPage::prepareApplication();
      return(MarkupLoader().loadDocument(DocumentsPage::document(), "views/documents.xml"_s, DocumentsPage::options()));
   }

   static sbool logged(const SafePointer<DocumentsController>& controller, const String& line) {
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

TEST(DeclarativePlaygroundDocumentsTest, TheResourcesComeThroughTheOpener) {
   DocumentsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DocumentsCheck::load();

      DocumentsPage::open(loaded);
      robot.settle();
      EXPECT_TRUE(loaded.lookup<MarkdownView>("markdown"_s)->text().startsWith("## Markdown from a resource"_s));
      EXPECT_EQ(loaded.lookup<SvgView>("badge"_s)->document().size().width(), 120.0_sd);
      EXPECT_GT(loaded.lookup<PdfViewer>("pdf"_s)->pageCount(), 0_si);
      EXPECT_EQ(loaded.lookup<WebView>("web"_s)->title(), "Home"_s);
      loaded.window().close();
   }));
}

// The bound sources follow the views and the views their sources, and Reset puts every source back.
TEST(DeclarativePlaygroundDocumentsTest, TheBoundViewsFollowTheirSourcesAndResetPutsThemBack) {
   DocumentsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DocumentsCheck::load();
      SafePointer<DocumentsController>   controller = Class::tryCast<DocumentsController>(loaded.controller());
      SafePointer<CodeView>              code       = loaded.lookup<CodeView>("code"_s);
      SafePointer<WebView>               web        = loaded.lookup<WebView>("web"_s);
      SafePointer<PdfViewer>             pdf        = loaded.lookup<PdfViewer>("pdf"_s);
      const String first = code->text();

      ASSERT_FALSE(controller.isNull());
      DocumentsPage::open(loaded);
      robot.settle();
      code->setText("[1, 2]"_s);
      EXPECT_EQ(controller->codeProperty().get(), "[1, 2]"_s);
      EXPECT_TRUE(DocumentsCheck::logged(controller, "Code: 6 characters"_s));
      controller->secondPage();
      EXPECT_EQ(web->title(), "Second"_s);
      pdf->setZoom(2.0_sd);
      EXPECT_EQ(controller->zoomProperty().get(), 2.0_sd);
      controller->appendLine();
      EXPECT_EQ(controller->trace()->text().contains("a line the application appended"_s), true);
      controller->reset();
      robot.settle();
      EXPECT_EQ(code->text(), first);
      EXPECT_EQ(web->title(), "Home"_s);
      EXPECT_EQ(pdf->zoom(), 0.75_sd);
      EXPECT_EQ(controller->trace()->text(), String::EMPTY);
      loaded.window().close();
   }));
}

// The wide, unwrapped code opens at the start of its lines in either direction -- its left end, since code reads
// left to right, with its line numbers at the edge of what shows -- keeps the reader's place when the direction
// turns, and Reset puts it back at the start.
TEST(DeclarativePlaygroundDocumentsTest, WideCodeOpensAtItsStartEdgeInEitherDirection) {
   DocumentsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DocumentsCheck::load();
      SafePointer<DocumentsController> controller = Class::tryCast<DocumentsController>(loaded.controller());
      SafePointer<ScrollView>          wide       = loaded.lookup<ScrollView>("wideScroll"_s);

      DocumentsPage::open(loaded);
      robot.settle();
      const sdouble end = wide->maximumScrollX();

      ASSERT_GT(end, 0.0_sd);
      EXPECT_EQ(wide->scrollX(), 0.0_sd);
      // Right to left too: code reads left to right, so it opens at the start of its lines.
      controller->toggleDirection();
      robot.settle();
      EXPECT_EQ(wide->scrollX(), 0.0_sd);
      wide->scrollTo(25.0_sd, 0.0_sd);
      controller->toggleDirection();
      robot.settle();
      EXPECT_EQ(wide->scrollX(), 25.0_sd);
      controller->toggleDirection();
      robot.settle();
      EXPECT_EQ(wide->scrollX(), 25.0_sd);
      // Changed, as the reader's typing changes it, and Reset puts the page's text back. The page has a window of its
      // own, which the robot does not drive, so the change is made through the view.
      SafePointer<CodeView> code = loaded.lookup<CodeView>("wideCode"_s);
      const String text          = code->text();

      code->setText(text + " typed"_s);
      ASSERT_FALSE(code->text().equals(text));
      controller->reset();
      robot.settle();
      EXPECT_EQ(wide->scrollX(), 0.0_sd);
      EXPECT_EQ(code->text(), text);
      loaded.window().close();
   }));
}

// Every event is a line of the log: fifty of them, the views above keep the room they had.
TEST(DeclarativePlaygroundDocumentsTest, TheViewsKeepTheirRoomAsTheLogFills) {
   DocumentsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DocumentsCheck::load();
      SafePointer<DocumentsController> controller = Class::tryCast<DocumentsController>(loaded.controller());

      DocumentsPage::open(loaded);
      robot.settle();
      const SafePointer<Component> code = SafePointer<Component>(loaded.lookup<CodeView>("code"_s));
      const Rectangle before            = DocumentsCheck::inWindow(code);

      // The bound code view takes a double share of its split: about 110 pixels on Windows, against 61 with a single
      // share, which Linux's taller text took under 60. The floor leaves room for taller text and fails a single share.
      EXPECT_GT(before.height(), 90.0_sd);
      for (sint i = 0_si; i < 50_si; ++i) {
         controller->toggleReducedMotion();
         robot.settle();
         ASSERT_EQ(DocumentsCheck::inWindow(code), before);
      }
      loaded.window().close();
   }));
}

// Every component of the page, not only the ones a test names, stays inside the window the page opens in.
TEST(DeclarativePlaygroundDocumentsTest, EveryComponentFitsItsWindow) {
   DocumentsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DocumentsCheck::load();

      DocumentsPage::open(loaded);
      robot.settle();
      DynamicArray<String> outside;

      DocumentsCheck::outside(loaded.component(), DocumentsCheck::inWindow(loaded.component()), outside);
      EXPECT_EQ(String::join(", "_s, outside.releaseAsArray()), String::EMPTY);
      loaded.window().close();
   }));
}

// The reading column -- Markdown, HTML, a formula, prose and the badge -- shows whole at the size the page opens at,
// in either direction: the fit check above stops at a scroll view. Stacked in one column, the padded formula, the
// prose and the badge ran 12 pixels past the view in the application and 90 here, and put a scroll bar on it.
TEST(DeclarativePlaygroundDocumentsTest, TheReadingColumnShowsWholeWithoutScrolling) {
   DocumentsCheck::onUiThread(Function<void(UiRobot)>([](UiRobot robot) {
      const LoadedUi loaded = DocumentsCheck::load();
      SafePointer<DocumentsController> controller = Class::tryCast<DocumentsController>(loaded.controller());
      SafePointer<ScrollView>          reading    = loaded.lookup<ScrollView>("readingScroll"_s);

      DocumentsPage::open(loaded);
      robot.settle();
      EXPECT_EQ(reading->maximumScrollY(), 0.0_sd);
      controller->toggleDirection();
      robot.settle();
      EXPECT_EQ(reading->maximumScrollY(), 0.0_sd);
      loaded.window().close();
   }));
}
