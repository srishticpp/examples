// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DashboardController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the store dashboard.
 */

#include "com/example/uimarkup/dashboard/DashboardController.hpp"
#include "com/example/uimarkup/dashboard/SalesFigures.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/PropertyBinding.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/UiStrings.hpp"
#include "com/srishticpp/ui/chart/Chart.hpp"
#include "com/srishticpp/ui/control/AbstractTableModel.hpp"
#include "com/srishticpp/ui/control/DefaultListModel.hpp"
#include "com/srishticpp/ui/control/TableRow.hpp"
#include "com/srishticpp/ui/control/TableView.hpp"
#include "com/srishticpp/ui/event/ListenerRegistration.hpp"
#include "com/srishticpp/ui/graphics/Color.hpp"
#include "com/srishticpp/ui/theme/Theme.hpp"
#include "com/srishticpp/ui/theme/ThemeColorToken.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"
#include "com/srishticpp/ui/theme/ThemeMode.hpp"

namespace com::example::uimarkup::dashboard {
using com::srishticpp::ui::UiStrings;
using com::srishticpp::ui::chart::Chart;
using com::srishticpp::ui::control::AbstractTableModel;
using com::srishticpp::ui::control::DefaultListModel;
using com::srishticpp::ui::control::TableRow;
using com::srishticpp::ui::control::TableView;
using com::srishticpp::ui::event::ListenerRegistration;
using com::srishticpp::ui::graphics::Color;
using com::srishticpp::ui::theme::ThemeColorToken;
using com::srishticpp::ui::theme::ThemeManager;
using com::srishticpp::ui::theme::ThemeMode;

namespace {
/// The translation keys the controller shows: a status, a region, a period and a category each by index.
class Keys final {
public:
   Keys() = delete;

   static const Array<String> STATUS_KEYS;
   static const Array<String> REGION_KEYS;
   static const Array<String> PERIOD_KEYS;
   static const Array<String> CATEGORY_KEYS;
};

const Array<String> Keys::STATUS_KEYS = Array<String>::of("dash.status.new"_s, "dash.status.packed"_s,
                                                          "dash.status.shipped"_s, "dash.status.delivered"_s);
const Array<String> Keys::REGION_KEYS = Array<String>::of("dash.region.all"_s, "dash.region.north"_s,
                                                          "dash.region.south"_s, "dash.region.east"_s,
                                                          "dash.region.west"_s);
const Array<String> Keys::PERIOD_KEYS = Array<String>::of("dash.period.week"_s, "dash.period.month"_s,
                                                          "dash.period.quarter"_s);
const Array<String> Keys::CATEGORY_KEYS = Array<String>::of("dash.category.books"_s, "dash.category.games"_s,
                                                            "dash.category.music"_s, "dash.category.toys"_s);

/** The orders the table lists: the latest of the region chosen, with their status in the language in force. */
class SalesOrders final : public AbstractTableModel<String> {
public:
   SalesOrders() : mData(SafePointer<Data>::create()) {
      restore();
   }

   /// The sample orders, and none recorded today.
   void restore() {
      Data& data = mData.get();

      data.dAll.clear();
      add("A-1041"_s, "Asha Rao"_s, 1250.0_sd, 3_si, 1_si);
      add("A-1042"_s, "Ravi Kumar"_s, 89.5_sd, 1_si, 2_si);
      add("A-1043"_s, "Meera Iyer"_s, 4020.75_sd, 2_si, 3_si);
      add("A-1044"_s, "Jonas Weber"_s, 312.0_sd, 0_si, 4_si);
      add("A-1045"_s, "Lin Wu"_s, 640.25_sd, 3_si, 1_si);
      add("A-1046"_s, "Claire Martin"_s, 75.0_sd, 2_si, 3_si);
      add("A-1047"_s, "Kofi Mensah"_s, 1999.99_sd, 1_si, 2_si);
      add("A-1048"_s, "Ana Souza"_s, 455.0_sd, 3_si, 4_si);
      data.dRecorded = 0_si;
      data.dRegion   = -1_si;   // whatever is listed now goes: the next show() lists afresh
   }

   /// A new order of @p total in @p region, at the top of the list -- and of the table, if it lists @p region, as one
   /// row inserted: the table keeps the order the reader chose, where reloading the whole list forgot it.
   String record(sdouble total, sint region) {
      requireChangeable();
      Data& data = mData.get();

      ++data.dRecorded;
      const String        number = String::format("T-{}"_s, 2000_si + data.dRecorded);
      const Array<String> order  = Array<String>::of(number, UiStrings::of("dash.sale"_s, data.dRecorded),
                                                     String::format("{:.2f}"_s, total), String::valueOf(0_si),
                                                     String::valueOf(region));

      data.dAll.insert(0_si, order);
      if (data.dRegion == 0_si || data.dRegion == region) {
         data.dShown.insert(0_si, listed(order));
         fireRowsInserted(0_si, 1_si);
      }
      return(number);
   }

   /// The sales recorded today.
   sint recorded() const {
      return(mData->dRecorded);
   }

   /// Lists @p region's orders (all of them for 0) in the language in force. Another region is another list, and the
   /// table is told it was reset; the same region's orders are the same rows, told only that their words changed, so
   /// a new language or figure keeps the order the reader chose. Answers whether it did.
   sbool show(sint region) {
      requireChangeable();
      Data&      data   = mData.get();
      const sint before = data.dShown.size();

      data.dShown.clear();
      for (sint i = 0_si; i < data.dAll.size(); ++i) {
         const Array<String> order = data.dAll[i];

         if (region == 0_si || Integer::parseInt(order[4_si]) == region) {
            data.dShown.add(listed(order));
         }
      }
      if (region != data.dRegion || before != data.dShown.size()) {
         data.dRegion = region;
         fireReset();
         return(false);
      }
      if (before > 0_si) {
         fireRowsChanged(0_si, before);
      }
      return(true);
   }

   /// How many listed orders are shipped or delivered.
   sint onTime() const {
      sint count = 0_si;

      for (sint i = 0_si; i < mData->dShown.size(); ++i) {
         const String status = mData->dShown[i][3_si];

         count += status.equals(UiStrings::of(Keys::STATUS_KEYS[2_si])) ||
                  status.equals(UiStrings::of(Keys::STATUS_KEYS[3_si])) ? 1_si : 0_si;
      }
      return(count);
   }

   sint rowCount() const override {
      return(mData->dShown.size());
   }

   sint columnCount() const override {
      return(4_si);
   }

   String columnName(sint column) const override {
      return(UiStrings::of(Array<String>::of("dash.order"_s, "dash.customer"_s, "dash.total"_s,
                                             "dash.status"_s)[column]));
   }

   String get(sint row, sint column) const override {
      return(mData->dShown[row][column]);
   }

   sbool equals(const Object& other) const override {
      return(this == &other);
   }

   HashCode hashCode() const override {
      return(isNull() ? HashCode::ZERO : HashCode::of(reinterpret_cast<sulong>(this)));
   }

   sbool isNull() const override {
      return(!mData);
   }

   String toString() const override {
      return("SalesOrders"_s);
   }

private:
   /// An order as the table lists it: number, customer, total and status in words.
   static Array<String> listed(const Array<String>& order) {
      return(Array<String>::of(order[0_si], order[1_si], order[2_si],
                               UiStrings::of(Keys::STATUS_KEYS[Integer::parseInt(order[3_si])])));
   }

   void add(const String& number, const String& customer, sdouble total, sint status, sint region) {
      mData->dAll.add(Array<String>::of(number, customer, String::format("{:.2f}"_s, total), String::valueOf(status),
                                        String::valueOf(region)));
   }

   struct Data {
      /// Every order: number, customer, total, status index and region, newest first.
      DynamicArray<Array<String> > dAll;
      /// The orders listed: number, customer, total and status in words.
      DynamicArray<Array<String> > dShown;
      sint                         dRecorded { 0_si };
      /// The region listed, or -1 before anything is.
      sint                         dRegion { -1_si };
   };

   SafePointer<Data> mData;
};
} // namespace

struct DashboardController::Data {
   SafePointer<DefaultListModel<String> >      dRegionNames = SafePointer<DefaultListModel<String> >::create();
   SafePointer<DefaultListModel<String> >      dPeriodNames = SafePointer<DefaultListModel<String> >::create();
   SafePointer<SalesOrders>                    dOrderRows   = SafePointer<SalesOrders>::create();
   Property<SafePointer<ListModel<String> > >  dRegions { SafePointer<ListModel<String> >(null) };
   Property<SafePointer<ListModel<String> > >  dPeriods { SafePointer<ListModel<String> >(null) };
   Property<sint>                              dRegion { 0_si };
   Property<sint>                              dPeriod { 0_si };
   Property<String>                            dUpdated { String::EMPTY };
   Property<String>                            dRevenueText { String::EMPTY };
   Property<Array<sdouble> >                   dTrend { Array<sdouble>() };
   Property<Array<String> >                    dBucketLabels { Array<String>() };
   Property<Array<sdouble> >                   dTarget { Array<sdouble>() };
   Property<Array<String> >                    dCategoryNames { Array<String>() };
   Property<Array<sdouble> >                   dCategoryShares { Array<sdouble>() };
   Property<sdouble>                           dOrderCount { 0.0_sd };
   Property<String>                            dRevenueDetail { String::EMPTY };
   Property<String>                            dOrdersDetail { String::EMPTY };
   Property<sdouble>                           dConversion { 0.0_sd };
   Property<String>                            dConversionText { String::EMPTY };
   Property<sdouble>                           dFulfilment { 0.0_sd };
   Property<String>                            dFulfilmentPercent { String::EMPTY };
   Property<String>                            dFulfilmentText { String::EMPTY };
   Property<SafePointer<TableModel<String> > > dOrders { SafePointer<TableModel<String> >(null) };
   Property<String>                            dSelectionText { String::EMPTY };
   Property<String>                            dStatusText { String::EMPTY };
   /// Today's recorded revenue, by region (index 1 to 4), added to the last bar of every period.
   DynamicArray<sdouble>                       dToday;
   sbool                                       dFrench { false };
   WeakPointer<TableView<String> >             dTable;
   /// The revenue chart, whose title -- what one bar holds: a day, a week or a month -- follows the period. A chart's
   /// title is not bindable, so the controller writes it.
   WeakPointer<Chart>                          dRevenueChart;
   DynamicArray<PropertyBinding>               dObservers;
   ListenerRegistration                        dLocaleListener { null };

   Data() {
      for (sint i = 0_si; i <= SalesFigures::REGIONS; ++i) {
         dToday.add(0.0_sd);
      }
   }

   /// The filters' choices, renamed in place so what each filter has chosen stays chosen.
   void nameChoices() {
      name(dRegionNames, Keys::REGION_KEYS);
      name(dPeriodNames, Keys::PERIOD_KEYS);
   }

   static void name(SafePointer<DefaultListModel<String> > model, const Array<String>& keys) {
      for (sint i = 0_si; i < keys.length(); ++i) {
         const String shown = UiStrings::of(keys[i]);

         if (i < model->size()) {
            if (!model->get(i).equals(shown)) {
               (void)model->set(i, shown);
            }
         } else {
            model->add(shown);
         }
      }
   }

   /// The label of bucket @p bucket of @p period.
   static String bucketLabel(sint period, sint bucket) {
      if (period == 0_si) {
         return(UiStrings::of(String::format("dash.day.{}"_s, bucket + 1_si)));
      }
      if (period == 1_si) {
         return(UiStrings::of("dash.week"_s, bucket + 1_si));
      }
      return(UiStrings::of(String::format("dash.month.{}"_s, bucket + 1_si)));
   }

   /// Today's revenue recorded in @p region (all of it for 0).
   sdouble today(sint region) const {
      if (region != 0_si) {
         return(dToday[region]);
      }
      sdouble sum = 0.0_sd;

      for (sint i = 1_si; i <= SalesFigures::REGIONS; ++i) {
         sum += dToday[i];
      }
      return(sum);
   }

   /// Every figure worked out again from the filters, the sample figures and today's sales.
   /// Whether the strings shown are French, whoever chose it: the system or the language button.
   static sbool frenchShown() {
      return(UiStrings::locale().getLanguage().equals("fr"_s));
   }

   /// Whether the palette shown is dark, whoever chose it: the system or the theme button.
   static sbool darkShown() {
      const Color surface = ThemeManager::theme().color(ThemeColorToken::SURFACE);

      return(0.2126_sd * surface.red() + 0.7152_sd * surface.green() + 0.0722_sd * surface.blue() < 0.5_sd);
   }

   void refresh() {
      const sint         region  = Math::max(0_si, Math::min(dRegion.get(), SalesFigures::REGIONS));
      const sint         period  = Math::max(0_si, Math::min(dPeriod.get(), 2_si));
      const sint         buckets = SalesFigures::bucketCount(period);
      SafePointer<Chart> chart   = dRevenueChart.lock();

      if (!chart.isNull()) {
         chart->setTitle(UiStrings::of(period == 0_si ? "dash.revenueByDay"_s :
                                       period == 1_si ? "dash.revenueByWeek"_s : "dash.revenueByMonth"_s));
      }
      DynamicArray<sdouble> revenue(buckets);
      DynamicArray<sdouble> target(buckets);
      DynamicArray<String>  labels(buckets);
      sdouble total = 0.0_sd;

      for (sint bucket = 0_si; bucket < buckets; ++bucket) {
         const sdouble value = SalesFigures::revenue(region, period, bucket) +
                               (bucket == buckets - 1_si ? today(region) : 0.0_sd);

         revenue.add(value);
         target.add(SalesFigures::target(region, period));
         labels.add(bucketLabel(period, bucket));
         total += value;
      }
      // The revenue chart's days, bars and line, the sparkline's trend and the pie: each bound in the document.
      dBucketLabels.set(labels.releaseAsArray());
      dTrend.set(revenue.releaseAsArray());
      dTarget.set(target.releaseAsArray());
      DynamicArray<String> names(Keys::CATEGORY_KEYS.length());

      for (const String& key : Keys::CATEGORY_KEYS) {
         names.add(UiStrings::of(key));
      }
      dCategoryNames.set(names.releaseAsArray());
      dCategoryShares.set(SalesFigures::categoryShares(region));
      dRevenueText.set(String::format("{:,d}"_s, static_cast<slong>(Math::round(total))));
      dOrderCount.set(Math::round(total / 85.0_sd));
      sdouble aimedAt = 0.0_sd;

      for (sint bucket = 0_si; bucket < buckets; ++bucket) {
         aimedAt += SalesFigures::target(region, period);
      }
      const String reached = String::format("{:.0f}%"_s, 100.0_sd * total / aimedAt);

      dRevenueDetail.set(UiStrings::of("dash.revenueDetail"_s, reached));
      dOrdersDetail.set(UiStrings::of("dash.ordersDetail"_s,
                                      String::format("{:.0f}"_s, total / Math::max(1.0_sd, dOrderCount.get()))));
      dConversion.set(SalesFigures::conversion(region, period));
      dConversionText.set(String::format("{:.1f}%"_s, dConversion.get()));
      const sbool kept   = dOrderRows->show(region);
      const sint  listed = dOrderRows->rowCount();
      const sint  onTime = dOrderRows->onTime();

      dFulfilment.set(listed == 0_si ? 0.0_sd : 100.0_sd * static_cast<sdouble>(onTime) / static_cast<sdouble>(listed));
      dFulfilmentPercent.set(String::format("{:.0f}%"_s, dFulfilment.get()));
      dFulfilmentText.set(UiStrings::of("dash.fulfilmentText"_s, onTime, listed));
      dUpdated.set(UiStrings::of("dash.updated"_s, dOrderRows->recorded()));
      dStatusText.set(UiStrings::of("dash.statusText"_s, UiStrings::of(Keys::REGION_KEYS[region]),
                                    UiStrings::of(Keys::PERIOD_KEYS[period]),
                                    String::format("{:.0f}"_s, dOrderCount.get()), dRevenueText.get()));
      // Another region's list chose nothing; the same list keeps its choice, said again in the language in force.
      if (kept) {
         describeChoice();
      } else {
         dSelectionText.set(UiStrings::of("dash.nothingSelected"_s));
      }
   }

   /// The order chosen in the table, said in a sentence.
   void describeChoice() {
      const SafePointer<TableView<String> > table = dTable.lock();

      if (table.isNull()) {
         dSelectionText.set(UiStrings::of("dash.nothingSelected"_s));
         return;
      }
      const Optional<TableRow<String> > chosen = table->selectedRow();

      if (!chosen.isPresent()) {
         dSelectionText.set(UiStrings::of("dash.nothingSelected"_s));
         return;
      }
      const TableRow<String> row = chosen.get();

      dSelectionText.set(UiStrings::of("dash.selectedOrder"_s, row.valueAt(0_si), row.valueAt(1_si),
                                       row.valueAt(2_si), row.valueAt(3_si)));
   }

   ~Data() {
      for (sint i = 0_si; i < dObservers.size(); ++i) {
         dObservers[i].unbind();
      }
      if (!dLocaleListener.isNull()) {
         dLocaleListener.close();
      }
   }
};

DashboardController::DashboardController() : mData(SafePointer<Data>::create()) {
   Data& data = mData.get();

   data.nameChoices();
   data.dRegions.set(SafePointer<ListModel<String> >(data.dRegionNames));
   data.dPeriods.set(SafePointer<ListModel<String> >(data.dPeriodNames));
   data.dOrders.set(SafePointer<TableModel<String> >(data.dOrderRows));
   data.refresh();
   // Each observer holds the data weakly: a bound control holds its source property, which may outlive the controller.
   const WeakPointer<Data> weak(mData);

   data.dObservers.add(data.dRegion.observe(Function<void(sint)>([weak](sunused sint value) {
         SafePointer<Data> held = weak.lock();

         if (!held.isNull()) {
            held->refresh();
         }
      })));
   data.dObservers.add(data.dPeriod.observe(Function<void(sint)>([weak](sunused sint value) {
         SafePointer<Data> held = weak.lock();

         if (!held.isNull()) {
            held->refresh();
         }
      })));
}

DashboardController::~DashboardController() = default;

Property<SafePointer<ListModel<String> > > DashboardController::regionsProperty() {
   return(mData->dRegions);
}

Property<SafePointer<ListModel<String> > > DashboardController::periodsProperty() {
   return(mData->dPeriods);
}

Property<sint> DashboardController::regionProperty() {
   return(mData->dRegion);
}

Property<sint> DashboardController::periodProperty() {
   return(mData->dPeriod);
}

Property<String> DashboardController::updatedProperty() {
   return(mData->dUpdated);
}

Property<String> DashboardController::revenueTextProperty() {
   return(mData->dRevenueText);
}

Property<Array<sdouble> > DashboardController::trendProperty() {
   return(mData->dTrend);
}

Property<Array<String> > DashboardController::bucketLabelsProperty() {
   return(mData->dBucketLabels);
}

Property<Array<sdouble> > DashboardController::targetProperty() {
   return(mData->dTarget);
}

Property<Array<String> > DashboardController::categoryNamesProperty() {
   return(mData->dCategoryNames);
}

Property<Array<sdouble> > DashboardController::categorySharesProperty() {
   return(mData->dCategoryShares);
}

Property<sdouble> DashboardController::orderCountProperty() {
   return(mData->dOrderCount);
}

Property<String> DashboardController::revenueDetailProperty() {
   return(mData->dRevenueDetail);
}

Property<String> DashboardController::ordersDetailProperty() {
   return(mData->dOrdersDetail);
}

Property<String> DashboardController::conversionTextProperty() {
   return(mData->dConversionText);
}

Property<sdouble> DashboardController::conversionProperty() {
   return(mData->dConversion);
}

Property<sdouble> DashboardController::fulfilmentProperty() {
   return(mData->dFulfilment);
}

Property<String> DashboardController::fulfilmentPercentProperty() {
   return(mData->dFulfilmentPercent);
}

Property<String> DashboardController::fulfilmentTextProperty() {
   return(mData->dFulfilmentText);
}

Property<SafePointer<TableModel<String> > > DashboardController::ordersProperty() {
   return(mData->dOrders);
}

Property<String> DashboardController::selectionTextProperty() {
   return(mData->dSelectionText);
}

Property<String> DashboardController::statusTextProperty() {
   return(mData->dStatusText);
}

void DashboardController::addSale() {
   Data&      data   = mData.get();
   const sint region = data.dRegion.get() == 0_si ? 1_si : data.dRegion.get();
   // Each sale a little larger than the one before, so two in a row are told apart.
   const sdouble total = 250.0_sd + 50.0_sd * static_cast<sdouble>(data.dOrderRows->recorded());

   data.dToday[region] = data.dToday[region] + total;
   (void)data.dOrderRows->record(total, region);
   data.refresh();
}

void DashboardController::toggleLanguage() {
   Data& data = mData.get();

   // From the language shown, not a flag of the controller's own: on a French system the dashboard opens in French.
   data.dFrench = !Data::frenchShown();
   // The documents' %key captions follow by themselves; the locale listener works out the rest again.
   UiStrings::setLocale(data.dFrench ? Locale::FRENCH() : Locale::ENGLISH());
}

void DashboardController::toggleTheme() {
   // From the palette shown, not the mode: following a dark system, the mode is SYSTEM and the first press must give
   // light, not pin the dark already shown.
   ThemeManager::setMode(Data::darkShown() ? ThemeMode::LIGHT : ThemeMode::DARK);
}

void DashboardController::reset() {
   Data& data = mData.get();

   for (sint i = 0_si; i < data.dToday.size(); ++i) {
      data.dToday[i] = 0.0_sd;
   }
   data.dOrderRows->restore();
   data.dRegion.set(0_si);
   data.dPeriod.set(0_si);
   ThemeManager::setMode(ThemeMode::SYSTEM);
   if (Data::frenchShown()) {
      toggleLanguage();
   }
   data.refresh();
}

void DashboardController::orderChosen() {
   mData->describeChoice();
}

void DashboardController::initialize(const LoadedUi& loaded) {
   Data& data = mData.get();

   // The view is view.xml, included as "view" by the window and by the tests alike.
   data.dTable        = WeakPointer<TableView<String> >(loaded.lookup<TableView<String> >("view/orders"_s));
   data.dRevenueChart = WeakPointer<Chart>(loaded.lookup<Chart>("view/revenueChart"_s));
   const WeakPointer<Data> weak(mData);

   data.dLocaleListener = UiStrings::addLocaleChangeListener(Function<void()>([weak]() {
         SafePointer<Data> held = weak.lock();

         if (!held.isNull()) {
            held->nameChoices();
            held->refresh();
         }
      }));
   data.refresh();
}
} // namespace com::example::uimarkup::dashboard
