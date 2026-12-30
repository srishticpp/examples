// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartsController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The controller of the declarative playground's charts page.
 */
#include "com/example/ui/declarative/ChartsController.hpp"
#include "com/example/ui/declarative/ChartsPage.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/PropertyBinding.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/DefaultListModel.hpp"
#include "com/srishticpp/ui/control/ListModelEvent.hpp"
#include "com/srishticpp/ui/event/ListenerRegistration.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::control::DefaultListModel;
using com::srishticpp::ui::control::ListModelEvent;
using com::srishticpp::ui::event::ListenerRegistration;

namespace {
const sdouble FIRST_CPU      = 42.0_sd;
const sdouble FIRST_NEARNESS = 1.0_sd;
/// How many disk readings the bars keep: an older one leaves from the front as a new one arrives at the end.
const sint DISK_WINDOW = 12_si;

Array<sdouble> firstHistory() {
   return(Array<sdouble>::of(30.0_sd, 42.0_sd, 38.0_sd, 55.0_sd, 47.0_sd, 61.0_sd, 52.0_sd));
}

Array<Point> firstMemory() {
   return(Array<Point>::of(Point(0.0_sd, 20.0_sd), Point(1.0_sd, 24.0_sd), Point(2.0_sd, 22.0_sd),
                           Point(3.0_sd, 30.0_sd), Point(4.0_sd, 34.0_sd), Point(5.0_sd, 33.0_sd),
                           Point(6.0_sd, 36.0_sd)));
}

Array<Double> firstDisk() {
   return(Array<Double>::of(Double(8.0_sd), Double(12.0_sd), Double(6.0_sd), Double(14.0_sd), Double(10.0_sd),
                            Double(9.0_sd), Double(11.0_sd)));
}

Array<Point> firstSamples() {
   return(Array<Point>::of(Point(0.5_sd, 70.0_sd), Point(2.5_sd, 82.0_sd), Point(4.5_sd, 76.0_sd)));
}

Array<sdouble> firstSizes() {
   return(Array<sdouble>::of(2.0_sd, 6.0_sd, 3.0_sd));
}

Array<sdouble> firstLatencies() {
   return(Array<sdouble>::of(12.0_sd, 15.0_sd, 11.0_sd, 30.0_sd, 14.0_sd, 16.0_sd, 13.0_sd, 22.0_sd, 18.0_sd));
}

Array<Array<sdouble> > firstUnits() {
   return(Array<Array<sdouble> >::of(Array<sdouble>::of(5.0_sd, 7.0_sd, 2.0_sd), Array<sdouble>::of(3.0_sd, 4.0_sd,
                                                                                                    6.0_sd),
                                     Array<sdouble>::of(6.0_sd, 2.0_sd, 5.0_sd)));
}

Array<Vector3> firstCloud() {
   return(Array<Vector3>::of(Vector3(0.5_sd, 8.0_sd, 0.5_sd), Vector3(1.5_sd, 6.5_sd, 1.5_sd),
                             Vector3(2.5_sd, 7.5_sd, 2.0_sd)));
}

Array<sdouble> firstAcross() {
   return(Array<sdouble>::of(0.0_sd, 1.0_sd, 2.0_sd, 3.0_sd));
}

Array<sdouble> firstDepth() {
   return(Array<sdouble>::of(0.0_sd, 1.0_sd, 2.0_sd));
}

Array<Array<sdouble> > firstHeights() {
   return(Array<Array<sdouble> >::of(Array<sdouble>::of(1.0_sd, 2.0_sd, 2.5_sd, 1.5_sd),
                                     Array<sdouble>::of(2.0_sd, 3.5_sd, 3.0_sd, 2.0_sd),
                                     Array<sdouble>::of(1.5_sd, 2.5_sd, 2.0_sd, 1.0_sd)));
}

Array<String> firstBrowsers() {
   return(Array<String>::of("Firefox"_s, "Chrome"_s, "Safari"_s, "Other"_s));
}

Array<sdouble> firstShares() {
   return(Array<sdouble>::of(22.0_sd, 58.0_sd, 14.0_sd, 6.0_sd));
}

Array<String> firstFolders() {
   return(Array<String>::of("Photos"_s, "Music"_s, "Mail"_s, "Code"_s, "Other"_s));
}

Array<sdouble> firstSizesOnDisk() {
   return(Array<sdouble>::of(40.0_sd, 18.0_sd, 9.0_sd, 14.0_sd, 6.0_sd));
}

Array<Array<sdouble> > firstScores() {
   return(Array<Array<sdouble> >::of(Array<sdouble>::of(4.0_sd, 3.0_sd, 2.0_sd, 4.5_sd, 3.5_sd),
                                     Array<sdouble>::of(3.0_sd, 4.5_sd, 4.0_sd, 2.5_sd, 3.0_sd)));
}

Array<Array<Point> > firstWind() {
   DynamicArray<Point> gusts(8_si);
   DynamicArray<Point> calm(8_si);

   for (sint step = 0_si; step < 8_si; ++step) {
      const sdouble angle = static_cast<sdouble>(step) * 45.0_sd;

      gusts.add(Point(angle, 12.0_sd + static_cast<sdouble>((step * 7_si) % 15_si)));
      calm.add(Point(angle, 6.0_sd + static_cast<sdouble>((step * 3_si) % 7_si)));
   }
   return(Array<Array<Point> >::of(gusts.releaseAsArray(), calm.releaseAsArray()));
}

/** @brief The same numbers, the last first: a change every chart that draws them shows. */
Array<sdouble> rotated(const Array<sdouble>& values) {
   DynamicArray<sdouble> turned(values.length());

   for (sint i = 0_si; i < values.length(); ++i) {
      turned.add(values[(i + values.length() - 1_si) % values.length()]);
   }
   return(turned.releaseAsArray());
}
} // namespace

struct ChartsController::Data {
   Property<sdouble>                          dCpu{ FIRST_CPU };
   Property<Array<sdouble> >                  dHistory{ firstHistory() };
   Property<sdouble>                          dNearness{ FIRST_NEARNESS };
   Property<Array<Point> >                    dMemory{ firstMemory() };
   SafePointer<DefaultListModel<Double> >     dDiskReadings{ SafePointer<DefaultListModel<Double> >::create() };
   Property<SafePointer<ListModel<Double> > > dDisk{ SafePointer<ListModel<Double> >(null) };
   Property<Array<Point> >                    dSamples{ firstSamples() };
   Property<Array<sdouble> >                  dSizes{ firstSizes() };
   Property<Array<sdouble> >                  dLatencies{ firstLatencies() };
   Property<Array<Array<sdouble> > >          dUnits{ firstUnits() };
   Property<Array<Vector3> >                  dCloud{ firstCloud() };
   Property<Array<sdouble> >                  dAcross{ firstAcross() };
   Property<Array<sdouble> >                  dDepth{ firstDepth() };
   Property<Array<Array<sdouble> > >          dHeights{ firstHeights() };
   Property<Array<String> >                   dBrowsers{ firstBrowsers() };
   Property<Array<sdouble> >                  dShares{ firstShares() };
   Property<Array<String> >                   dFolders{ firstFolders() };
   Property<Array<sdouble> >                  dSizesOnDisk{ firstSizesOnDisk() };
   Property<Array<Array<sdouble> > >          dScores{ firstScores() };
   Property<Array<Array<Point> > >            dWind{ firstWind() };
   WeakPointer<Chart>                         dChart;
   WeakPointer<Chart3D>                       dSolid;
   WeakPointer<Gauge>                         dGauge;
   /// The log's observers of the sources, which reach this controller: closed when it goes.
   DynamicArray<PropertyBinding>              dObservers;
   /// The log's listener on the disk readings, closed when the controller goes.
   ListenerRegistration                       dDiskListener{ null };
};

ChartsController::ChartsController() : PlaygroundBench(ChartsPage::styleSheet()), mData(SafePointer<Data>::create()) {
   mData->dDiskReadings->setAll(firstDisk());
   mData->dDisk.set(SafePointer<ListModel<Double> >(mData->dDiskReadings));
   // A change the reader makes reaches the log through the bound source, which has it before the view's event.
   mData->dObservers.add(mData->dCpu.observe(Function<void(sdouble)>([this](sdouble value) {
         append(String::format("CPU: {:.1f}"_s, value));
      })));
   mData->dObservers.add(mData->dHistory.observe(Function<void(Array<sdouble>)>([this](Array<sdouble> value) {
         append(String::format("History: {} readings"_s, value.length()));
      })));
   mData->dObservers.add(mData->dNearness.observe(Function<void(sdouble)>([this](sdouble value) {
         append(String::format("3D zoom: {:.2f}"_s, value));
      })));
   mData->dObservers.add(mData->dShares.observe(Function<void(Array<sdouble>)>([this](Array<sdouble> value) {
         append(String::format("Shares: {} slices"_s, value.length()));
      })));
   mData->dObservers.add(mData->dScores.observe(Function<void(Array<Array<sdouble> >)>(
                                                   [this](Array<Array<sdouble> > value) {
         append(String::format("Scores: {} models"_s, value.length()));
      })));
   mData->dDiskListener = mData->dDiskReadings->addModelListener(Function<void(ListModelEvent<Double>)>(
                                                                    [this](ListModelEvent<Double> change) {
         append(String::format("Disk: {} readings"_s, change.newSize()));
      }));
}

ChartsController::~ChartsController() {
   for (sint i = 0_si; i < mData->dObservers.size(); ++i) {
      mData->dObservers[i].unbind();
   }
   mData->dDiskListener.close();
}

Property<sdouble> ChartsController::cpuProperty() {
   return(mData->dCpu);
}

Property<Array<sdouble> > ChartsController::historyProperty() {
   return(mData->dHistory);
}

Property<sdouble> ChartsController::nearnessProperty() {
   return(mData->dNearness);
}

Property<Array<Point> > ChartsController::memoryProperty() {
   return(mData->dMemory);
}

Property<SafePointer<ListModel<Double> > > ChartsController::diskProperty() {
   return(mData->dDisk);
}

Property<Array<Point> > ChartsController::samplesProperty() {
   return(mData->dSamples);
}

Property<Array<sdouble> > ChartsController::sizesProperty() {
   return(mData->dSizes);
}

Property<Array<sdouble> > ChartsController::latenciesProperty() {
   return(mData->dLatencies);
}

Property<Array<Array<sdouble> > > ChartsController::unitsProperty() {
   return(mData->dUnits);
}

Property<Array<Vector3> > ChartsController::cloudProperty() {
   return(mData->dCloud);
}

Property<Array<sdouble> > ChartsController::acrossProperty() {
   return(mData->dAcross);
}

Property<Array<sdouble> > ChartsController::depthProperty() {
   return(mData->dDepth);
}

Property<Array<Array<sdouble> > > ChartsController::heightsProperty() {
   return(mData->dHeights);
}

Property<Array<String> > ChartsController::browsersProperty() {
   return(mData->dBrowsers);
}

Property<Array<sdouble> > ChartsController::sharesProperty() {
   return(mData->dShares);
}

Property<Array<String> > ChartsController::foldersProperty() {
   return(mData->dFolders);
}

Property<Array<sdouble> > ChartsController::sizesOnDiskProperty() {
   return(mData->dSizesOnDisk);
}

Property<Array<Array<sdouble> > > ChartsController::scoresProperty() {
   return(mData->dScores);
}

Property<Array<Array<Point> > > ChartsController::windProperty() {
   return(mData->dWind);
}

SafePointer<Chart> ChartsController::chart() const {
   return(mData->dChart.lock());
}

void ChartsController::setChart(SafePointer<Chart> value) {
   mData->dChart = WeakPointer<Chart>(value);
}

SafePointer<Chart3D> ChartsController::solid() const {
   return(mData->dSolid.lock());
}

SafePointer<Gauge> ChartsController::gauge() const {
   return(mData->dGauge.lock());
}

void ChartsController::setGauge(SafePointer<Gauge> value) {
   mData->dGauge = WeakPointer<Gauge>(value);
}

void ChartsController::nextGaugeStyle() {
   SafePointer<Gauge> dial = mData->dGauge.lock();

   if (!dial) {
      return;
   }
   const Gauge::Style next = dial->style() == Gauge::Style::NEEDLE ? Gauge::Style::ARC :
                             dial->style() == Gauge::Style::ARC ? Gauge::Style::BAR : Gauge::Style::NEEDLE;

   dial->setStyle(next);
   append(next == Gauge::Style::ARC ? "Gauge: arc"_s : next == Gauge::Style::BAR ? "Gauge: bar"_s :
          "Gauge: needle"_s);
}

void ChartsController::setSolid(SafePointer<Chart3D> value) {
   mData->dSolid = WeakPointer<Chart3D>(value);
}

String ChartsController::percent(sdouble value) {
   return(String::format("{:.0f}%"_s, value));
}

void ChartsController::addReading() {
   const sdouble         reading = mData->dCpu.get();
   DynamicArray<sdouble> kept(mData->dHistory.get());

   kept.add(reading);
   mData->dHistory.set(kept.releaseAsArray());
   // One bar more at the end, and the oldest gone from the front past the window: the bars read the one new item.
   mData->dDiskReadings->add(Double(reading / 5.0_sd));
   if (mData->dDiskReadings->size() > DISK_WINDOW) {
      mData->dDiskReadings->removeRange(0_si, mData->dDiskReadings->size() - DISK_WINDOW);
   }
}

void ChartsController::shuffle() {
   mData->dShares.set(rotated(mData->dShares.get()));
   mData->dSizesOnDisk.set(rotated(mData->dSizesOnDisk.get()));
   mData->dLatencies.set(rotated(mData->dLatencies.get()));
   mData->dSizes.set(rotated(mData->dSizes.get()));
   DynamicArray<Array<sdouble> > scores(mData->dScores.get().length());

   for (const Array<sdouble>& row : mData->dScores.get()) {
      scores.add(rotated(row));
   }
   mData->dScores.set(scores.releaseAsArray());
   DynamicArray<Array<sdouble> > units(mData->dUnits.get().length());

   for (const Array<sdouble>& row : mData->dUnits.get()) {
      units.add(rotated(row));
   }
   mData->dUnits.set(units.releaseAsArray());
}

void ChartsController::resetValues() {
   mData->dCpu.set(FIRST_CPU);
   mData->dHistory.set(firstHistory());
   mData->dNearness.set(FIRST_NEARNESS);
   mData->dMemory.set(firstMemory());
   mData->dDiskReadings->setAll(firstDisk());
   mData->dSamples.set(firstSamples());
   mData->dSizes.set(firstSizes());
   mData->dLatencies.set(firstLatencies());
   mData->dUnits.set(firstUnits());
   mData->dCloud.set(firstCloud());
   mData->dAcross.set(firstAcross());
   mData->dDepth.set(firstDepth());
   mData->dHeights.set(firstHeights());
   mData->dBrowsers.set(firstBrowsers());
   mData->dShares.set(firstShares());
   mData->dFolders.set(firstFolders());
   mData->dSizesOnDisk.set(firstSizesOnDisk());
   mData->dScores.set(firstScores());
   mData->dWind.set(firstWind());
   SafePointer<Chart> plotted = mData->dChart.lock();

   if (plotted) {
      plotted->resetZoom();   // the reader's zoom and pan, which no source holds
   }
   SafePointer<Chart3D> turned = mData->dSolid.lock();

   if (turned) {
      turned->resetCamera();   // the reader's turn of the 3D chart, which no source holds either
   }
   SafePointer<Gauge> dial = mData->dGauge.lock();

   if (dial) {
      dial->setStyle(Gauge::Style::NEEDLE);   // the look the page opened with
   }
}
} // namespace com::example::ui::declarative
