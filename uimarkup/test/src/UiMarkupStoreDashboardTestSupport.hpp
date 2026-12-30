// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: UiMarkupStoreDashboardTestSupport.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The helpers the test_UiMarkupStoreDashboard* tests share.
 *              follow the filters and a recorded sale, a chosen order is described, French translates every caption
 *              and choice, the theme switches, Reset puts it all back, and it fits its window.
 */

#pragma once

#ifndef DASHBOARDTEST_UIMARKUPSTOREDASHBOARDTESTSUPPORT_HPP
#define DASHBOARDTEST_UIMARKUPSTOREDASHBOARDTESTSUPPORT_HPP

#include "com/example/uimarkup/dashboard/DashboardController.hpp"
#include "com/example/uimarkup/dashboard/DashboardWindow.hpp"
#include "com/example/uimarkup/dashboard/SalesFigures.hpp"
#include "com/srishticpp/io/ConfinedDirectory.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/Properties.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/ui/UiRobot.hpp"
#include "com/srishticpp/testing/ui/UiTest.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/ui/chart/BarSeries.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/ui/chart/LineSeries.hpp"
#include "com/srishticpp/ui/chart/CategoryAxis.hpp"
#include "com/srishticpp/ui/chart/Chart.hpp"
#include "com/srishticpp/ui/chart/PieChart.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/ComboBox.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"
#include "com/srishticpp/ui/control/TableRow.hpp"
#include "com/srishticpp/ui/control/TableView.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/markup/MarkupLoader.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"
#include "com/srishticpp/ui/theme/ThemeMode.hpp"
#include "com/srishticpp/util/ResourceBundle.hpp"

using namespace com::srishticpp::lang;
using com::example::uimarkup::dashboard::DashboardController;
using com::example::uimarkup::dashboard::DashboardWindow;
using com::example::uimarkup::dashboard::SalesFigures;
using com::srishticpp::io::ConfinedDirectory;
using com::srishticpp::io::File;
using com::srishticpp::testing::ui::UiRobot;
using com::srishticpp::testing::ui::UiTest;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::Window;
using com::srishticpp::ui::chart::BarSeries;
using com::srishticpp::ui::chart::LineSeries;
using com::srishticpp::ui::chart::CategoryAxis;
using com::srishticpp::ui::chart::Chart;
using com::srishticpp::ui::chart::PieChart;
using com::srishticpp::ui::control::Button;
using com::srishticpp::ui::control::ComboBox;
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::control::SrishtiWindow;
using com::srishticpp::ui::control::TableRow;
using com::srishticpp::ui::control::TableView;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::markup::LoadedUi;
using com::srishticpp::ui::markup::MarkupLoader;
using com::srishticpp::ui::markup::MarkupLoadOptions;
using com::srishticpp::ui::theme::Theme;
using com::srishticpp::ui::theme::ThemeManager;
using com::srishticpp::ui::theme::ThemeMode;
using com::srishticpp::util::ResourceBundle;

/** @brief What every test_UiMarkupStoreDashboard* file shares. */
namespace dashboardtest {
/// Checks over the dashboard's view, shown in the robot's window at the dashboard's size.
class DashboardCheck final {
public:
   DashboardCheck() = delete;

   /// The view the window shows (view.xml) over the controller and style sheet, as the window document has them, so
   /// every gesture enters through the robot's window's own input path.
   static String harness() {
      return("<Column xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
             "        xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
             "        xmlns:app=\"cpp:com::example::uimarkup::dashboard\"\n"
             "        s:controller=\"app:DashboardController\" s:stylesheets=\"@style/dashboard.css\">\n"
             "   <s:include s:id=\"view\" source=\"view.xml\" Column.margin=\"12 16\" Column.grow=\"1\"/>\n"
             "</Column>\n"_s);
   }

   /// Runs @p test against the view in English, and leaves the strings, the locale and the theme as it found them.
   static void onView(Function<void(UiRobot, LoadedUi)> test) {
      onView(DashboardWindow::openingSize(), test);
   }

   /// The same, in a window of @p size.
   static void onView(Size size, Function<void(UiRobot, LoadedUi)> test) {
      DynamicArray<LoadedUi> held;   // a copy shares it: the content's load reaches the test

      UiTest::run(size, Function<SafePointer<Component>()>([held]() mutable {
            prepare();
            const File files = DashboardWindow::resources();

            held.add(MarkupLoader(MarkupLoadOptions().withOpener(ConfinedDirectory(files).opener()))
                     .loadDocument(harness(), "test/harness.xml"_s,
                                   MarkupLoadOptions().withOpener(ConfinedDirectory(files).opener())));
            return(SafePointer<Component>(held[0_si].component()));
         }), Function<void(UiRobot)>([test, held](UiRobot robot) mutable {
            robot.settle();
            try {
               test.apply(robot, held[0_si]);
            } catch (...) {
               restore();   // a failed test leaves no French and no pinned theme for the next one
               throw;
            }
            restore();
         }));
   }

   static void prepare() {
      DashboardWindow::installTranslations(DashboardWindow::resources());
      UiStrings::setLocale(Locale::ENGLISH());
   }

   static void restore() {
      UiStrings::setProvider(SafePointer<ResourceBundle>(null));
      UiStrings::clearLocale();
      ThemeManager::reset();
   }

   static SafePointer<DashboardController> controller(const LoadedUi& loaded) {
      return(Class::tryCast<DashboardController>(loaded.controller()));
   }

   static Rectangle inWindow(const SafePointer<Component>& component) {
      const Point origin = component->localToWindow(Point(0.0_sd, 0.0_sd));

      return(Rectangle(origin.x(), origin.y(), component->bounds().width(), component->bounds().height()));
   }

   /// Every shown component under @p component that reaches outside @p area, named with where it is.
   static void outside(const SafePointer<Component>& component, const Rectangle& area, DynamicArray<String>& found) {
      if (!component->isVisible()) {
         return;
      }
      const Rectangle   at    = inWindow(component);
      constexpr sdouble slack = 0.5_sd;

      if (at.x() < area.x() - slack || at.y() < area.y() - slack || at.right() > area.right() + slack ||
          at.bottom() > area.bottom() + slack) {
         found.add(String::format("{} at {}"_s, component->getClass().getSimpleName(), at));
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);
      const String kind = component->getClass().getSimpleName();

      // A table's rows scroll inside it, and run past its edge by design: the table itself is what must fit.
      if (!container.isNull() && !kind.startsWith("TableView"_s)) {
         for (const SafePointer<Component>& child : container->children()) {
            outside(child, area, found);
         }
      }
   }

   /// The lowest edge of anything drawn inside @p component -- a shown component holding no others -- in window
   /// coordinates. Containers are not asked: one stretched to its card's foot holds empty space, it does not fill it.
   static sdouble deepestFoot(const SafePointer<Component>& component) {
      sdouble foot = 0.0_sd;
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (container.isNull() || container->childCount() == 0_si) {
         return(inWindow(component).bottom());
      }
      for (const SafePointer<Component>& child : container->children()) {
         if (child->isVisible()) {
            foot = Math::max(foot, deepestFoot(child));
         }
      }
      return(foot);
   }

   /// The revenue chart's bars, its first series.
   static BarSeries& bars(const LoadedUi& loaded) {
      return(*Class::tryCast<BarSeries>(loaded.lookup<Chart>("view/revenueChart"_s)->seriesAt(0_si).getPointer()));
   }

   /// The revenue chart's category axis.
   static CategoryAxis& days(const LoadedUi& loaded) {
      return(*Class::tryCast<CategoryAxis>(loaded.lookup<Chart>("view/revenueChart"_s)->xAxis().getPointer()));
   }

   /// The revenue the bars show now.
   static sdouble barsTotal(const LoadedUi& loaded) {
      const Array<sdouble> values = bars(loaded).values();
      sdouble total = 0.0_sd;

      for (const sdouble value : values) {
         total += value;
      }
      return(total);
   }

   /// The height of what @p name names, in window coordinates.
   static sdouble heightOf(const LoadedUi& loaded, const String& name) {
      return(inWindow(loaded.lookup<Component>(name)).height());
   }

   /// The table's chosen order's number, or the empty string.
   static String chosenOrder(const LoadedUi& loaded) {
      const Optional<TableRow<String> > chosen = loaded.lookup<TableView<String> >("view/orders"_s)->selectedRow();

      return(chosen.isPresent() ? chosen.get().valueAt(0_si) : String::EMPTY);
   }

   /// Every shown component under @p component that has no room to be seen, named with its size. A container holding
   /// nothing -- a card's empty header row -- shows nothing to be seen, and is passed over.
   static void squeezed(const SafePointer<Component>& component, DynamicArray<String>& found) {
      if (!component->isVisible()) {
         return;
      }
      const Rectangle at = inWindow(component);
      const SafePointer<Container> held = Class::tryCast<Container>(component);

      if ((held.isNull() || held->childCount() > 0_si) && (at.width() < 1.0_sd || at.height() < 1.0_sd)) {
         found.add(String::format("{} at {}"_s, component->getClass().getSimpleName(), at));
      }
      const SafePointer<Container> container = Class::tryCast<Container>(component);

      if (!container.isNull() && !component->getClass().getSimpleName().startsWith("TableView"_s)) {
         for (const SafePointer<Component>& child : container->children()) {
            squeezed(child, found);
         }
      }
   }

   /// The keys a translation file holds.
   static Properties keysOf(const String& name) {
      Properties properties;

      properties.load(ConfinedDirectory(DashboardWindow::resources()).opener().apply(name).get());
      return(properties);
   }
};
} // namespace dashboardtest

#endif // DASHBOARDTEST_UIMARKUPSTOREDASHBOARDTESTSUPPORT_HPP
