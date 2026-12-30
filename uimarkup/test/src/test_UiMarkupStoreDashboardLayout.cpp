// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_UiMarkupStoreDashboardLayout.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the store dashboard: it loads from its files, its key figures, charts and table
 *              follow the filters and a recorded sale, a chosen order is described, French translates every caption
 *              and choice, the theme switches, Reset puts it all back, and it fits its window.
 */

#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "UiMarkupStoreDashboardTestSupport.hpp"

using namespace dashboardtest;

// Every %key the documents use is translated in English and French, and the two files hold the same keys.
TEST(UiMarkupStoreDashboardTest, EveryKeyIsTranslatedInBothLanguages) {
   const Properties english = DashboardCheck::keysOf("i18n/Messages.properties"_s);
   const Properties french  = DashboardCheck::keysOf("i18n/Messages_fr.properties"_s);

   sint used = 0_si;

   for (const String& name : Array<String>::of("dashboard.xml"_s, "view.xml"_s)) {
      SafePointer<InputStream> stream = ConfinedDirectory(DashboardWindow::resources()).opener().apply(name);

      ASSERT_FALSE(stream.isNull()) << name;
      const Array<subyte> bytes = stream->readAllBytes();
      const String        text(reinterpret_cast<const schar *>(bytes.begin()), bytes.length());
      sint at = text.indexOf("\"%"_s);

      while (at >= 0_si) {
         const sint   end = text.indexOf("\""_s, at + 2_si);
         const String key = text.substring(at + 2_si, end);

         if (key.startsWith("%"_s)) {   // %% is a literal percent sign, not a key
            at = text.indexOf("\"%"_s, end + 1_si);
            continue;
         }
         ++used;
         EXPECT_FALSE(english.getProperty(key).isNull()) << key;
         EXPECT_FALSE(french.getProperty(key).isNull()) << key;
         at = text.indexOf("\"%"_s, end + 1_si);
      }
   }
   EXPECT_GT(used, 20_si);
   for (const String& key : english.propertyNames()) {
      EXPECT_FALSE(french.getProperty(key).isNull()) << key;
   }
   for (const String& key : french.propertyNames()) {
      EXPECT_FALSE(english.getProperty(key).isNull()) << key;
   }
}

// The four key figures fill their cards: no card leaves a band of empty space under its content, whichever card
// decides the row's height, and the row stays short enough to leave the charts and the table their room.
TEST(UiMarkupStoreDashboardTest, EveryKeyFigureFillsItsCard) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      const Array<String> cards = Array<String>::of("view/revenueCard"_s, "view/ordersCard"_s,
                                                    "view/conversionCard"_s, "view/fulfilmentCard"_s);

      EXPECT_LE(DashboardCheck::inWindow(loaded.lookup<Component>("view/figures"_s)).height(), 150.0_sd);
      for (const String& name : cards) {
         const SafePointer<Component> card = loaded.lookup<Component>(name);
         const Rectangle box = DashboardCheck::inWindow(card);
         const sdouble foot  = DashboardCheck::deepestFoot(card);

         // What the card itself pads below its content is the only space left under it.
         EXPECT_LE(box.bottom() - foot, 24.0_sd) << String::format("{}: card {} content ends at {}"_s, name, box,
                                                                   foot);
      }
      (void)robot;
   }));
}

// A dozen sales: the table holds twenty orders and scrolls, and the charts keep the room they opened with. The table
// asked for every row's height and the layout gave it the charts' room, so after seven sales the bar chart was an
// empty strip and the donut a dot.
TEST(UiMarkupStoreDashboardTest, ManySalesLeaveTheChartsTheirRoom) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      const sdouble bars  = DashboardCheck::heightOf(loaded, "view/revenueChart"_s);
      const sdouble pie   = DashboardCheck::heightOf(loaded, "view/categories"_s);
      const sdouble table = DashboardCheck::heightOf(loaded, "view/orders"_s);

      for (sint sale = 0_si; sale < 12_si; ++sale) {
         robot.click(SafePointer<Component>(loaded.lookup<Button>("view/addSale"_s)));
         robot.settle();
      }
      EXPECT_EQ(controller->ordersProperty().get()->rowCount(), 20_si);
      EXPECT_NEAR(DashboardCheck::heightOf(loaded, "view/revenueChart"_s), bars, 0.5_sd);
      EXPECT_NEAR(DashboardCheck::heightOf(loaded, "view/categories"_s), pie, 0.5_sd);
      EXPECT_NEAR(DashboardCheck::heightOf(loaded, "view/orders"_s), table, 0.5_sd);
      EXPECT_GT(bars, 180.0_sd);
      DynamicArray<String> found;

      DashboardCheck::outside(loaded.component(), DashboardCheck::inWindow(loaded.component()), found);
      EXPECT_EQ(found.size(), 0_si) << String::join(", "_s, found.releaseAsArray());
   }));
}

// A sale recorded, and the language changed, with an order chosen: the order stays chosen and described. The table
// was reloaded whole for each, which forgot the choice.
TEST(UiMarkupStoreDashboardTest, ASaleOrANewLanguageKeepsTheChosenOrder) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      SafePointer<TableView<String> >  table      = loaded.lookup<TableView<String> >("view/orders"_s);
      const Rectangle area = DashboardCheck::inWindow(SafePointer<Component>(table));

      robot.clickAt(Point(area.x() + 60.0_sd, area.y() + 30.0_sd + 30.0_sd + 15.0_sd));
      robot.settle();
      ASSERT_EQ(DashboardCheck::chosenOrder(loaded), "A-1042"_s);
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/addSale"_s)));
      robot.settle();
      EXPECT_EQ(controller->ordersProperty().get()->get(0_si, 0_si), "T-2001"_s);
      EXPECT_EQ(DashboardCheck::chosenOrder(loaded), "A-1042"_s);
      EXPECT_TRUE(controller->selectionTextProperty().get().startsWith("A-1042 for Ravi Kumar"_s))
         << controller->selectionTextProperty().get();
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/language"_s)));
      robot.settle();
      EXPECT_EQ(DashboardCheck::chosenOrder(loaded), "A-1042"_s);
      EXPECT_TRUE(controller->selectionTextProperty().get().startsWith("A-1042"_s))
         << controller->selectionTextProperty().get();
      EXPECT_NE(controller->selectionTextProperty().get(), UiStrings::of("dash.nothingSelected"_s));
   }));
}

// Choosing an order writes a sentence beside the table: the card keeps its width and the table its own. The card took
// the sentence's width on one line, and the table narrowed by as much.
TEST(UiMarkupStoreDashboardTest, ChoosingAnOrderLeavesTheTableItsWidth) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<TableView<String> > table = loaded.lookup<TableView<String> >("view/orders"_s);
      const Rectangle before = DashboardCheck::inWindow(SafePointer<Component>(table));
      const Rectangle card   = DashboardCheck::inWindow(loaded.lookup<Component>("view/selectionCard"_s));

      robot.clickAt(Point(before.x() + 60.0_sd, before.y() + 30.0_sd + 30.0_sd + 15.0_sd));
      robot.settle();
      ASSERT_EQ(DashboardCheck::chosenOrder(loaded), "A-1042"_s);
      EXPECT_NEAR(DashboardCheck::inWindow(SafePointer<Component>(table)).width(), before.width(), 0.5_sd);
      EXPECT_NEAR(DashboardCheck::inWindow(loaded.lookup<Component>("view/selectionCard"_s)).width(), card.width(),
                  0.5_sd);
      EXPECT_GT(before.width(), card.width());
   }));
}

// The window's title is translated with its subtitle: a shell's title is its constructor's argument, which a %key
// gives once, at load, and it stayed English in French.
TEST(UiMarkupStoreDashboardTest, TheWindowsTitleFollowsTheLanguage) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      const LoadedUi window = DashboardWindow::load(DashboardWindow::resources());
      const SafePointer<SrishtiWindow> shell = window.root<SafePointer<SrishtiWindow> >();

      EXPECT_EQ(shell->title(), "Store dashboard"_s);
      UiStrings::setLocale(Locale::FRENCH());
      robot.settle();
      EXPECT_EQ(shell->title(), "Tableau de bord du magasin"_s);
      EXPECT_EQ(shell->subtitle(), UiStrings::of("dash.subtitle"_s));
      UiStrings::setLocale(Locale::ENGLISH());
      robot.settle();
      EXPECT_EQ(shell->title(), "Store dashboard"_s);
      (void)loaded;
   }));
}

// The dashboard's own window, asked to be smaller than it allows: it stays at its least size, and there the whole view
// fits inside it and every part has room to be seen, the charts and the table included, in English and in the longer
// French. The window could be made as narrow as the reader liked, and at 960 wide in French the count of today's sales
// was squeezed to nothing.
TEST(UiMarkupStoreDashboardTest, AtItsLeastSizeTheWindowStillShowsEverything) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      const LoadedUi window = DashboardWindow::load(DashboardWindow::resources());
      const SafePointer<SrishtiWindow> shell = window.root<SafePointer<SrishtiWindow> >();

      DashboardWindow::open(window);
      Window opened = shell->window();   // a handle onto the shell's window, changed and closed through it

      opened.setBounds(Rectangle(0.0_sd, 0.0_sd, 400.0_sd, 300.0_sd));
      robot.settle();
      EXPECT_EQ(opened.minimumSize(), DashboardWindow::minimumSize());
      EXPECT_GE(opened.bounds().width(), DashboardWindow::minimumSize().width() - 0.5_sd) << opened.bounds();
      EXPECT_GE(opened.bounds().height(), DashboardWindow::minimumSize().height() - 0.5_sd) << opened.bounds();
      const SafePointer<Component> view = window.lookup<Component>("view"_s);

      for (sint pass = 0_si; pass < 2_si; ++pass) {
         const Rectangle area(0.0_sd, 0.0_sd, opened.bounds().width(), opened.bounds().height());
         DynamicArray<String> outside;
         DynamicArray<String> squeezed;

         DashboardCheck::outside(view, area, outside);
         DashboardCheck::squeezed(view, squeezed);
         EXPECT_EQ(outside.size(), 0_si) << String::join(", "_s, outside.releaseAsArray());
         EXPECT_EQ(squeezed.size(), 0_si) << String::join(", "_s, squeezed.releaseAsArray());
         EXPECT_GT(DashboardCheck::heightOf(window, "view/revenueChart"_s), 100.0_sd);
         EXPECT_GT(DashboardCheck::heightOf(window, "view/orders"_s), 100.0_sd);
         UiStrings::setLocale(Locale::FRENCH());   // and in the longer French captions
         robot.settle();
      }
      opened.close();
      robot.settle();
      (void)loaded;
   }));
}
