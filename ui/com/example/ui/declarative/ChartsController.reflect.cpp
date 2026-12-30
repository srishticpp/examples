// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartsController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Registers the charts page's controller.
 */
#include "com/example/ui/declarative/ChartsController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::ChartsController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_METHOD(cpuProperty,
      SA_UiBindable()
   ),
   SR_METHOD(historyProperty,
      SA_UiBindable()
   ),
   SR_METHOD(nearnessProperty,
      SA_UiBindable()
   ),
   SR_METHOD(memoryProperty,
      SA_UiBindable()
   ),
   SR_METHOD(diskProperty,
      SA_UiBindable()
   ),
   SR_METHOD(samplesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(sizesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(latenciesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(unitsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(cloudProperty,
      SA_UiBindable()
   ),
   SR_METHOD(acrossProperty,
      SA_UiBindable()
   ),
   SR_METHOD(depthProperty,
      SA_UiBindable()
   ),
   SR_METHOD(heightsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(browsersProperty,
      SA_UiBindable()
   ),
   SR_METHOD(sharesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(foldersProperty,
      SA_UiBindable()
   ),
   SR_METHOD(sizesOnDiskProperty,
      SA_UiBindable()
   ),
   SR_METHOD(scoresProperty,
      SA_UiBindable()
   ),
   SR_METHOD(windProperty,
      SA_UiBindable()
   ),
   SR_PROPERTY(chart, setChart,
      SA_UiInject(required)
   ),
   SR_PROPERTY(solid, setSolid,
      SA_UiInject(required)
   ),
   SR_PROPERTY(gauge, setGauge,
      SA_UiInject(required)
   ),
   SR_METHOD(nextGaugeStyle,
      SA_UiHandler()
   ),
   SR_METHOD(percent,
      SA_UiHandler()
   ),
   SR_METHOD(addReading,
      SA_UiHandler()
   ),
   SR_METHOD(shuffle,
      SA_UiHandler()
   )
);
