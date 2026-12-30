// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: NavigationController.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's navigation pages' controller.
 */

#include "com/example/ui/declarative/NavigationController.hpp"
#include "com/example/ui/declarative/NavigationPage.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/ui/control/NavigationRail.hpp"
#include "com/srishticpp/ui/control/PageIndicator.hpp"
#include "com/srishticpp/ui/control/Pagination.hpp"
#include "com/srishticpp/ui/control/SwipeView.hpp"
#include "com/srishticpp/ui/control/TabView.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::ui::control::NavigationRail;
using com::srishticpp::ui::control::PageIndicator;
using com::srishticpp::ui::control::Pagination;
using com::srishticpp::ui::control::SwipeView;
using com::srishticpp::ui::control::TabView;

namespace {
constexpr sint INITIAL_PAGE    = 1_si;
constexpr sint INITIAL_DOT     = 1_si;
constexpr sint INITIAL_SECTION = 1_si;
constexpr sint INITIAL_TAB     = 0_si;
constexpr sint INITIAL_STEP    = 0_si;
} // namespace

struct NavigationController::Data {
   Property<sint>  dPage { INITIAL_PAGE };
   Property<sint>  dDot { INITIAL_DOT };
   Property<sint>  dSection { INITIAL_SECTION };
   Property<sbool> dWide { false };
   Property<sint>  dTab { INITIAL_TAB };
   Property<sint>  dStep { INITIAL_STEP };
};

NavigationController::NavigationController()
   : PlaygroundBench(NavigationPage::styleSheet()), mData(SafePointer<Data>::create()) {
}

Property<sint> NavigationController::pageProperty() {
   return(mData->dPage);
}

Property<sint> NavigationController::dotProperty() {
   return(mData->dDot);
}

Property<sint> NavigationController::sectionProperty() {
   return(mData->dSection);
}

Property<sbool> NavigationController::wideProperty() {
   return(mData->dWide);
}

Property<sint> NavigationController::tabProperty() {
   return(mData->dTab);
}

Property<sint> NavigationController::stepProperty() {
   return(mData->dStep);
}

void NavigationController::changeValues() {
   Data& data = mData.get();

   data.dPage.set((data.dPage.get() + 1_si) % 3_si);
   data.dDot.set((data.dDot.get() + 1_si) % 4_si);
   data.dSection.set((data.dSection.get() + 1_si) % 2_si);
   data.dWide.set(!data.dWide.get());
   data.dTab.set((data.dTab.get() + 1_si) % 2_si);
   data.dStep.set((data.dStep.get() + 1_si) % 3_si);
   append(String::format("Values changed from code: page {}, dot {}, section {}, wide {}, tab {}, step {}"_s,
                         data.dPage.get(), data.dDot.get(), data.dSection.get(), data.dWide.get(), data.dTab.get(),
                         data.dStep.get()));
}

void NavigationController::record(const SafePointer<Component>& component, DynamicArray<Function<void()> >& out) {
   // A control bound to a source is put back by putting the source back; the rest are put back one by one, to the
   // page, dot, destination, width or tab the document gave them.
   SafePointer<Pagination>     pager     = Class::tryCast<Pagination>(component);
   SafePointer<PageIndicator>  indicator = Class::tryCast<PageIndicator>(component);
   SafePointer<NavigationRail> rail      = Class::tryCast<NavigationRail>(component);
   SafePointer<TabView>        tabs      = Class::tryCast<TabView>(component);
   SafePointer<SwipeView>      pages     = Class::tryCast<SwipeView>(component);

   if (pager && !pager->currentPageProperty().isBound()) {
      const sint page = pager->currentPage();

      out.add(Function<void()>([pager, page]() mutable {
            pager->setCurrentPage(page);
         }));
   } else if (indicator && !indicator->currentIndexProperty().isBound() && !indicator->attachedView()) {
      const sint dot = indicator->currentIndex();

      out.add(Function<void()>([indicator, dot]() mutable {
            indicator->setCurrentIndex(dot);
         }));
   } else if (rail && !rail->selectedIndexProperty().isBound()) {
      const sint  section = rail->selectedIndex();
      const sbool wide    = rail->isExpanded();

      out.add(Function<void()>([rail, section, wide]() mutable {
            rail->setSelectedIndex(section);
            rail->setExpanded(wide);
         }));
   } else if (tabs && !tabs->selectedIndexProperty().isBound()) {
      const sint tab = tabs->selectedIndex();

      out.add(Function<void()>([tabs, tab]() mutable {
            tabs->selectTab(tab);
         }));
   } else if (pages && !pages->currentIndexProperty().isBound()) {
      const sint step = pages->currentIndex();

      out.add(Function<void()>([pages, step]() mutable {
            pages->setCurrentIndexImmediately(step);
         }));
   }
}

void NavigationController::resetValues() {
   mData->dPage.set(INITIAL_PAGE);
   mData->dDot.set(INITIAL_DOT);
   mData->dSection.set(INITIAL_SECTION);
   mData->dWide.set(false);
   mData->dTab.set(INITIAL_TAB);
   mData->dStep.set(INITIAL_STEP);
}
} // namespace com::example::ui::declarative
