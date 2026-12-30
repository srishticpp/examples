// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DashboardController.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the store dashboard: the figures and chart data its document binds to, the orders
 *              table, and the handlers of its filters and buttons.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_DASHBOARD_DASHBOARDCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_DASHBOARD_DASHBOARDCONTROLLER_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Property.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/ListModel.hpp"
#include "com/srishticpp/ui/control/TableModel.hpp"
#include "com/srishticpp/ui/markup/LoadedUi.hpp"

namespace com::example::uimarkup::dashboard {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::ListModel;
using com::srishticpp::ui::control::TableModel;
using com::srishticpp::ui::markup::LoadedUi;
/// @endcond

/**
 * The store dashboard's logic. The document says what shows; this works out what it says, from one model: the region
 * and period chosen, the sample figures (SalesFigures) and the sales recorded today. When either filter changes, a
 * sale is recorded or the language changes, every figure is worked out again:
 * - the key figures are properties the document binds to -- `${revenueText}`, `${trend}`, `${orderCount}`,
 *   `${conversion}`, `${fulfilment}` -- so their controls follow by themselves;
 * - so are the two charts' data: the revenue chart's days, bars and target line bind `${bucketLabels}`, `${trend}` and
 *   `${target}` on the axis and series in its slots, and the category pie `${categoryNames}` and `${categoryShares}`,
 *   so nothing here reaches into a chart;
 * - the orders table is a table model, which announces each change it makes.
 * Every string it makes is a translation, made again in the new language.
 */
class DashboardController : public DefaultObject {
public:
   DashboardController();

   ~DashboardController() override;

   /// The regions the region filter offers, "all" first, in the language in force.
   Property<SafePointer<ListModel<String> > > regionsProperty();

   /// The periods the period filter offers.
   Property<SafePointer<ListModel<String> > > periodsProperty();

   /// The region chosen: 0 for all of them, then 1 to 4.
   Property<sint> regionProperty();

   /// The period chosen: 0 a week, 1 a month, 2 a quarter.
   Property<sint> periodProperty();

   /// "Sales recorded today: 2".
   Property<String> updatedProperty();

   /// The period's revenue, formatted.
   Property<String> revenueTextProperty();

   /// The revenue of each bucket of the period: the sparkline's line.
   Property<Array<sdouble> > trendProperty();

   /// The name of each bucket of the period -- a day, a week, a month -- along the revenue chart.
   Property<Array<String> > bucketLabelsProperty();

   /// The target of each bucket: the revenue chart's line.
   Property<Array<sdouble> > targetProperty();

   /// The product categories, in the language in force: the pie's slices.
   Property<Array<String> > categoryNamesProperty();

   /// Each category's share of the region's sales: the pie's values.
   Property<Array<sdouble> > categorySharesProperty();

   /// How many orders the period's revenue stands for.
   Property<sdouble> orderCountProperty();

   /// The period's revenue against its target: "94% of the target".
   Property<String> revenueDetailProperty();

   /// The average order: "Average order 85".
   Property<String> ordersDetailProperty();

   /// The share of visits that end in a sale, in percent.
   Property<sdouble> conversionProperty();

   /// The conversion, as a percentage: "2.4%".
   Property<String> conversionTextProperty();

   /// The share of the region's listed orders shipped or delivered, in percent.
   Property<sdouble> fulfilmentProperty();

   /// The fulfilment, as a percentage: "63%".
   Property<String> fulfilmentPercentProperty();

   /// "5 of 7 orders shipped on time".
   Property<String> fulfilmentTextProperty();

   /// The region's latest orders: order, customer, total and status.
   Property<SafePointer<TableModel<String> > > ordersProperty();

   /// The order chosen in the table, said in a sentence, or how to choose one.
   Property<String> selectionTextProperty();

   /// The status bar's summary of what is shown.
   Property<String> statusTextProperty();

   /// Record a sale: a new order in the region chosen (North when all are), its revenue added to today's bar.
   void addSale();

   /// Switch between English and French.
   void toggleLanguage();

   /// Switch between the light and the dark theme.
   void toggleTheme();

   /// Everything back as it opened: all regions, this week, no sales recorded, English, the system's theme.
   void reset();

   /// The table's selection changed.
   void orderChosen();

   /// The initializer: finds the table whose selection the controller reads, and works every figure out.
   void initialize(const LoadedUi& loaded);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::dashboard

#endif // COM_EXAMPLE_UIMARKUP_DASHBOARD_DASHBOARDCONTROLLER_HPP
