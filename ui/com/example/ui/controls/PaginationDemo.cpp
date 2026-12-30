// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: pagination over a long list -- results shown twenty at a time.
//
// Click a page number or an arrow, or click once and use the arrow keys, Home and End. With many pages the row
// folds the ones far from the current page into an ellipsis.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief Pagination over a long list -- results shown twenty at a time. */
class PaginationDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Column>     content = SafePointer<Column>::create(14.0_sd);
      SafePointer<Label>      shown   = SafePointer<Label>::create(resultsOn(0_si));
      SafePointer<Pagination> pages   = SafePointer<Pagination>::create((RESULTS + PER_PAGE - 1_si) / PER_PAGE);
      SafePointer<Row>        bar     = SafePointer<Row>::create(0.0_sd);

      pages->setAccessibleName("Results pages"_s);
      pages->addEventListener(EventType::VALUE_CHANGED, Function<void(SafePointer<Event>)>(
                                 [pages, shown](SafePointer<Event>) mutable {
            shown->setText(resultsOn(pages->currentPage()));
         }));
      bar->addChild(pages);
      content->addChild(shown);
      content->addChild(bar);
      content->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(content);
      Window::builder().title("Pagination"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 460.0_sd, 160.0_sd))
      .content(page).build().show();
   }

private:
   static constexpr sint RESULTS  = 487_si;
   static constexpr sint PER_PAGE = 20_si;

   /** @brief The lines of results on @p page. */
   static String resultsOn(sint page) {
      const sint first = page * PER_PAGE;
      const sint last  = first + PER_PAGE < RESULTS ? first + PER_PAGE : RESULTS;

      return(String::format("Results {} to {} of {}"_s, first + 1_si, last, RESULTS));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::PaginationDemo)
