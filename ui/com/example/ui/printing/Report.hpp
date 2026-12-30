// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the printable report the printing demo prints, previews and saves.
#pragma once

#ifndef COM_EXAMPLE_UI_PRINTING_REPORT_HPP
#define COM_EXAMPLE_UI_PRINTING_REPORT_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::printing {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::print;
/// @endcond

/**
 * @brief The report: a heading on each page, then as many numbered lines as
 *        the page's margins leave room for, so the page count follows the
 *        page setup.
 *
 * It holds no state: every page is painted from the PageSetup it is given.
 */
class Report final : public Printable, public DefaultObject {
public:
   /// @brief Creates the report.
   Report() = default;

   ~Report() override = default;

   /**
    * @brief How many pages the report's lines need on @p page.
    * @param page the paper and margins being printed on
    * @return the page count, at least one
    */
   sint pageCount(const PageSetup& page) override;

   /**
    * @brief Paints page @p index: its heading, its share of the lines and a footer.
    * @param canvas the page's canvas, in points, with its origin at the margins' corner
    * @param index the zero-based page number
    * @param page the paper and margins being printed on
    */
   void paintPage(Canvas& canvas, sint index, const PageSetup& page) override;

private:
   /// @brief How many lines the report has: enough for a few pages on any paper.
   static const sint LINES;
   /// @brief The space each line takes, in points.
   static const sdouble LINE_HEIGHT;

   static sint linesPerPage(const PageSetup& page);
};
} // namespace com::example::ui::printing

#endif // COM_EXAMPLE_UI_PRINTING_REPORT_HPP
