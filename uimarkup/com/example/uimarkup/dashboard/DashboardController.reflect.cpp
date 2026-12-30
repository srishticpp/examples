// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: DashboardController.reflect.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: Reflection of the store dashboard's controller: what its document may bind to and call.
 */

#include "com/example/uimarkup/dashboard/DashboardController.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/ui/reflect/UiAnnotations.hpp"

// A document reaches a property only through SA_UiBindable and a method only through SA_UiHandler.
SR_CLASS(::com::example::uimarkup::dashboard::DashboardController,
   SR_CLASS_ANNOTATIONS(
      SA_UiController()
   ),
   SR_CONSTRUCTOR(),
   SR_METHOD(regionsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(periodsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(regionProperty,
      SA_UiBindable()
   ),
   SR_METHOD(periodProperty,
      SA_UiBindable()
   ),
   SR_METHOD(updatedProperty,
      SA_UiBindable()
   ),
   SR_METHOD(revenueTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(trendProperty,
      SA_UiBindable()
   ),
   SR_METHOD(bucketLabelsProperty,
      SA_UiBindable()
   ),
   SR_METHOD(targetProperty,
      SA_UiBindable()
   ),
   SR_METHOD(categoryNamesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(categorySharesProperty,
      SA_UiBindable()
   ),
   SR_METHOD(orderCountProperty,
      SA_UiBindable()
   ),
   SR_METHOD(revenueDetailProperty,
      SA_UiBindable()
   ),
   SR_METHOD(ordersDetailProperty,
      SA_UiBindable()
   ),
   SR_METHOD(conversionTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(conversionProperty,
      SA_UiBindable()
   ),
   SR_METHOD(fulfilmentProperty,
      SA_UiBindable()
   ),
   SR_METHOD(fulfilmentPercentProperty,
      SA_UiBindable()
   ),
   SR_METHOD(fulfilmentTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(ordersProperty,
      SA_UiBindable()
   ),
   SR_METHOD(selectionTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(statusTextProperty,
      SA_UiBindable()
   ),
   SR_METHOD(addSale,
      SA_UiHandler()
   ),
   SR_METHOD(toggleLanguage,
      SA_UiHandler()
   ),
   SR_METHOD(toggleTheme,
      SA_UiHandler()
   ),
   SR_METHOD(reset,
      SA_UiHandler()
   ),
   SR_METHOD(orderChosen,
      SA_UiHandler()
   ),
   SR_METHOD(initialize,
      SA_UiInitializer()
   )
);
