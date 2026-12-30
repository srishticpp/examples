// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: ChartAxesController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the chart axes page's controller.
 */

#include "com/example/ui/declarative/ChartAxesController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

SR_CLASS(::com::example::ui::declarative::ChartAxesController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_BASE(::com::example::ui::declarative::PlaygroundBench),
   SR_CONSTRUCTOR(),
   SR_PROPERTY(logChart, setLogChart,
      SA_UiInject(required)
   ),
   SR_PROPERTY(histogramChart, setHistogramChart,
      SA_UiInject(required)
   ),
   SR_METHOD(dayLabel,
      SA_UiHandler()
   ),
   SR_METHOD(thousands,
      SA_UiHandler()
   ),
   SR_METHOD(addPoint,
      SA_UiHandler()
   )
);
