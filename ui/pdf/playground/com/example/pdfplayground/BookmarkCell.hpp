/*
 * A row of the PDF Playground's bookmark tree: a wrapped title and its own disclosure arrow.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_BOOKMARKCELL_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_BOOKMARKCELL_HPP

#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutlineItem.hpp"
#include "com/srishticpp/ui/control/TreeItem.hpp"
#include "com/srishticpp/ui/control/ViewportCell.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"
#include "com/srishticpp/ui/richtext/RichTextLayout.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::pdf::navigation::outline::PdfOutlineItem;
using com::srishticpp::ui::control::TreeItem;
using com::srishticpp::ui::control::ViewportCell;
/// @endcond

/**
 * @brief A wrapped outline entry with an independently clickable disclosure arrow.
 *
 * @details The title wraps to the cell's width, so a long bookmark reads in full; `layout()` is the one layout
 * both this cell's paint and the tree's row heights are measured from, so the two always agree. The cell holds
 * no state of its own beyond what the tree binds to it.
 *
 * @par Usage
 * @code
 *   const Function<SafePointer<ViewportCell<TreeItem<PdfOutlineItem> > >()> cells([]() {
 *      return(SafePointer<ViewportCell<TreeItem<PdfOutlineItem> > >(SafePointer<BookmarkCell>::create()));
 *   });
 * @endcode
 *
 * @since SCPP1.0
 */
class BookmarkCell final : public ViewportCell<TreeItem<PdfOutlineItem> > {
public:

   /// A cell the tree binds to a bookmark, read by assistive technology as a tree item.
   BookmarkCell();

   ~BookmarkCell() override;

   /**
    * @brief The wrapped layout of @p row's title in a cell @p width wide.
    * @param row The bookmark row, whose depth sets the indent.
    * @param width The cell's width.
    * @return The layout, painted by the cell and measured for the row's height.
    */
   static com::srishticpp::ui::richtext::RichTextLayout layout(const TreeItem<PdfOutlineItem>& row, sdouble width);

protected:
   /// Names the cell for assistive technology after the bookmark it now shows, and repaints.
   void onCellUpdated(Optional<TreeItem<PdfOutlineItem> > previous) override;

   /// The selection, the disclosure arrow, the wrapped title and the focus ring.
   void onPaint(com::srishticpp::ui::graphics::Canvas& canvas) override;
};
} // namespace com::example::pdfplayground

#endif // COM_EXAMPLE_PDFPLAYGROUND_BOOKMARKCELL_HPP
