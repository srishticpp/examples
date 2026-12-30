// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: test_UiMarkupStoreDashboard.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Regression tests of the store dashboard: it loads from its files, its key figures, charts and table
 *              follow the filters and a recorded sale, a chosen order is described, French translates every caption
 *              and choice, the theme switches, Reset puts it all back, and it fits its window.
 */

#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "UiMarkupStoreDashboardTestSupport.hpp"

using namespace dashboardtest;

// It opens on every region and this week: seven bars that add up to the revenue shown, four slices, every order.
TEST(UiMarkupStoreDashboardTest, OpensWithEveryFigureDrawnFromOneModel) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      sdouble expected = 0.0_sd;

      for (sint day = 0_si; day < 7_si; ++day) {
         expected += SalesFigures::revenue(0_si, 0_si, day);
      }
      ASSERT_FALSE(controller.isNull());
      EXPECT_EQ(DashboardCheck::days(loaded).categories().length(), 7_si);
      EXPECT_EQ(DashboardCheck::barsTotal(loaded), expected);
      EXPECT_EQ(controller->revenueTextProperty().get(), String::format("{:,d}"_s, static_cast<slong>(expected)));
      EXPECT_EQ(controller->trendProperty().get().length(), 7_si);
      EXPECT_EQ(loaded.lookup<PieChart>("view/categories"_s)->sliceCount(), 4_si);
      EXPECT_EQ(controller->ordersProperty().get()->rowCount(), 8_si);
      EXPECT_EQ(controller->fulfilmentTextProperty().get(), "5 of 8 orders shipped on time"_s);
      EXPECT_EQ(controller->updatedProperty().get(), "Sales recorded today: 0"_s);
      (void)robot;
   }));
}

// The region filter, driven by the keyboard as a reader would: the figures, the charts and the table follow it.
TEST(UiMarkupStoreDashboardTest, ChoosingARegionRedrawsEveryFigure) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      const sdouble before = DashboardCheck::barsTotal(loaded);

      robot.click(SafePointer<Component>(loaded.lookup<ComboBox<String> >("view/region"_s)));
      robot.pressKey("ArrowDown"_s);
      robot.pressKey("Enter"_s);
      robot.settle();
      EXPECT_EQ(controller->regionProperty().get(), 1_si);
      EXPECT_LT(DashboardCheck::barsTotal(loaded), before);
      EXPECT_EQ(controller->ordersProperty().get()->rowCount(), 2_si);   // North's two orders
      EXPECT_TRUE(controller->statusTextProperty().get().startsWith("North, This week"_s));
   }));
}

// A month is four weekly bars and a quarter three monthly ones, each labelled.
TEST(UiMarkupStoreDashboardTest, ThePeriodSetsTheBarsAndTheirLabels) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);

      const SafePointer<Chart> chart = loaded.lookup<Chart>("view/revenueChart"_s);

      EXPECT_EQ(chart->title(), "Revenue by day"_s);
      controller->periodProperty().set(1_si);
      robot.settle();
      EXPECT_EQ(DashboardCheck::days(loaded).categories(),
                Array<String>::of("Week 1"_s, "Week 2"_s, "Week 3"_s, "Week 4"_s));
      EXPECT_EQ(chart->title(), "Revenue by week"_s);   // the title names what one bar holds
      controller->periodProperty().set(2_si);
      robot.settle();
      EXPECT_EQ(DashboardCheck::bars(loaded).values().length(), 3_si);
      EXPECT_EQ(chart->title(), "Revenue by month"_s);
      EXPECT_EQ(loaded.lookup<ComboBox<String> >("view/period"_s)->selectedIndex(), 2_si);   // bound both ways
   }));
}

// Record a sale: a new order tops the table, today's bar and every figure grow, and a second sale is told apart.
TEST(UiMarkupStoreDashboardTest, RecordingASaleMovesEveryFigure) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      const sdouble before = DashboardCheck::barsTotal(loaded);
      const sdouble orders = controller->orderCountProperty().get();

      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/addSale"_s)));
      robot.settle();
      EXPECT_EQ(DashboardCheck::barsTotal(loaded), before + 250.0_sd);
      EXPECT_GT(controller->orderCountProperty().get(), orders);
      EXPECT_EQ(controller->ordersProperty().get()->get(0_si, 0_si), "T-2001"_s);
      EXPECT_EQ(controller->ordersProperty().get()->get(0_si, 3_si), "New"_s);
      EXPECT_EQ(controller->updatedProperty().get(), "Sales recorded today: 1"_s);
      EXPECT_EQ(controller->fulfilmentTextProperty().get(), "5 of 9 orders shipped on time"_s);
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/addSale"_s)));
      robot.settle();
      EXPECT_EQ(DashboardCheck::barsTotal(loaded), before + 550.0_sd);
      EXPECT_EQ(controller->ordersProperty().get()->get(0_si, 0_si), "T-2002"_s);
   }));
}

// A click on a row describes the order beside the table; a new filter forgets it.
TEST(UiMarkupStoreDashboardTest, ChoosingAnOrderDescribesIt) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      SafePointer<TableView<String> >  table      = loaded.lookup<TableView<String> >("view/orders"_s);
      const Rectangle area = DashboardCheck::inWindow(SafePointer<Component>(table));

      EXPECT_EQ(controller->selectionTextProperty().get(), "Choose an order to see it here."_s);
      // The second row: below the header and the first row.
      robot.clickAt(Point(area.x() + 60.0_sd, area.y() + 30.0_sd + 30.0_sd + 15.0_sd));
      robot.settle();
      EXPECT_TRUE(controller->selectionTextProperty().get().startsWith("A-1042 for Ravi Kumar"_s))
         << controller->selectionTextProperty().get();
      controller->regionProperty().set(3_si);
      robot.settle();
      EXPECT_EQ(controller->selectionTextProperty().get(), "Choose an order to see it here."_s);
   }));
}

// French: every caption in the documents, every choice in the filters -- the choice kept -- every status in the
// table and every figure's words; English turns it back.
TEST(UiMarkupStoreDashboardTest, FrenchTranslatesCaptionsChoicesAndFigures) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      SafePointer<ComboBox<String> >   region     = loaded.lookup<ComboBox<String> >("view/region"_s);

      controller->regionProperty().set(2_si);
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/language"_s)));
      robot.settle();
      EXPECT_EQ(loaded.lookup<Button>("view/addSale"_s)->text(), u8"Enregistrer une vente"_s);
      EXPECT_EQ(loaded.lookup<Button>("view/language"_s)->text(), "English"_s);
      EXPECT_EQ(region->selectedIndex(), 2_si);
      EXPECT_EQ(controller->regionsProperty().get()->get(2_si), "Sud"_s);
      EXPECT_EQ(controller->ordersProperty().get()->get(0_si, 3_si), u8"Emballée"_s);
      EXPECT_TRUE(controller->statusTextProperty().get().startsWith("Sud, Cette semaine"_s));
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/language"_s)));
      robot.settle();
      EXPECT_EQ(loaded.lookup<Button>("view/addSale"_s)->text(), "Record a sale"_s);
      EXPECT_EQ(controller->regionsProperty().get()->get(2_si), "South"_s);
   }));
}

// The charts draw what the controller's properties hold, bound on their own elements: the controller never reaches into
// a chart, so a write from code is refused while the binding holds the series, and the period, the region and the
// language reach the bars, the target line, the days and the pie through the bindings alone.
TEST(UiMarkupStoreDashboardTest, TheChartsAreBoundToTheControllersFiguresAndNotDrawnByIt) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      SafePointer<Chart>               chart      = loaded.lookup<Chart>("view/revenueChart"_s);
      SafePointer<PieChart>            pie        = loaded.lookup<PieChart>("view/categories"_s);
      const LineSeries *target = Class::tryCast<LineSeries>(chart->seriesAt(1_si).getPointer());

      ASSERT_TRUE(target != null);
      EXPECT_THROW((void)DashboardCheck::bars(loaded).setValues(Array<sdouble>::of(1.0_sd)), IllegalStateException);
      EXPECT_EQ(DashboardCheck::bars(loaded).values(), controller->trendProperty().get());
      EXPECT_EQ(target->values(), controller->targetProperty().get());
      controller->periodProperty().set(2_si);
      controller->regionProperty().set(3_si);
      robot.settle();
      EXPECT_EQ(target->values().length(), 3_si);
      EXPECT_EQ(target->values()[0_si], SalesFigures::target(3_si, 2_si));
      EXPECT_EQ(DashboardCheck::days(loaded).categories(), controller->bucketLabelsProperty().get());
      EXPECT_EQ(pie->values(), SalesFigures::categoryShares(3_si));
      const String english = pie->nameAt(0_si);

      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/language"_s)));
      robot.settle();
      EXPECT_NE(pie->nameAt(0_si), english);
      EXPECT_EQ(pie->names(), controller->categoryNamesProperty().get());
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/language"_s)));
      robot.settle();
      EXPECT_EQ(pie->nameAt(0_si), english);
   }));
}

// The theme button pins dark and light; the one sheet names only theme tokens, so it serves both.
TEST(UiMarkupStoreDashboardTest, TheThemeButtonSwitchesDarkAndLight) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/theme"_s)));
      robot.settle();
      EXPECT_EQ(ThemeManager::mode(), ThemeMode::DARK);
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/theme"_s)));
      robot.settle();
      EXPECT_EQ(ThemeManager::mode(), ThemeMode::LIGHT);
   }));
}

// Under a dark system theme the first press gives light: the button reads the palette shown, not the mode, which is
// SYSTEM there, and pinning DARK changed nothing on screen.
TEST(UiMarkupStoreDashboardTest, TheThemeButtonsFirstPressChangesADarkSystemsPalette) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      ThemeManager::setTheme(Theme::dark());
      robot.settle();
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/theme"_s)));
      robot.settle();
      EXPECT_EQ(ThemeManager::mode(), ThemeMode::LIGHT);
   }));
}

// Opened in French -- a French system -- the language button gives English at once, and Reset gives English too. The
// button kept a flag of its own that said English, so its first press set French again and Reset did nothing.
TEST(UiMarkupStoreDashboardTest, OpenedInFrenchTheLanguageButtonAndResetGiveEnglish) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      const SafePointer<Button> addSale = loaded.lookup<Button>("view/addSale"_s);

      UiStrings::setLocale(Locale::FRENCH());
      robot.settle();
      const String french = addSale->text();

      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/language"_s)));
      robot.settle();
      EXPECT_EQ(addSale->text(), "Record a sale"_s);
      UiStrings::setLocale(Locale::FRENCH());
      robot.settle();
      EXPECT_EQ(addSale->text(), french);
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/reset"_s)));
      robot.settle();
      EXPECT_EQ(addSale->text(), "Record a sale"_s);
   }));
}

// Reset: every region, this week, no sales, English and the system's theme, whatever was changed before it.
TEST(UiMarkupStoreDashboardTest, ResetPutsEverythingBack) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      const sdouble first = DashboardCheck::barsTotal(loaded);

      controller->addSale();
      controller->regionProperty().set(4_si);
      controller->periodProperty().set(2_si);
      controller->toggleLanguage();
      controller->toggleTheme();
      robot.click(SafePointer<Component>(loaded.lookup<Button>("view/reset"_s)));
      robot.settle();
      EXPECT_EQ(controller->regionProperty().get(), 0_si);
      EXPECT_EQ(controller->periodProperty().get(), 0_si);
      EXPECT_EQ(DashboardCheck::barsTotal(loaded), first);
      EXPECT_EQ(controller->ordersProperty().get()->rowCount(), 8_si);
      EXPECT_EQ(loaded.lookup<Button>("view/addSale"_s)->text(), "Record a sale"_s);
      EXPECT_EQ(ThemeManager::mode(), ThemeMode::SYSTEM);
   }));
}

// The whole view fits the dashboard's window, in English and in the longer French captions.
TEST(UiMarkupStoreDashboardTest, TheViewFitsItsWindowInEitherLanguage) {
   DashboardCheck::onView(Function<void(UiRobot, LoadedUi)>([](UiRobot robot, LoadedUi loaded) {
      SafePointer<DashboardController> controller = DashboardCheck::controller(loaded);
      const Rectangle window = DashboardCheck::inWindow(loaded.component());

      for (sint pass = 0_si; pass < 2_si; ++pass) {
         DynamicArray<String> found;

         DashboardCheck::outside(loaded.component(), window, found);
         EXPECT_EQ(found.size(), 0_si) << String::join(", "_s, found.releaseAsArray());
         EXPECT_GT(DashboardCheck::inWindow(loaded.lookup<Component>("view/orders"_s)).height(), 120.0_sd);
         controller->toggleLanguage();
         robot.settle();
      }
   }));
}
