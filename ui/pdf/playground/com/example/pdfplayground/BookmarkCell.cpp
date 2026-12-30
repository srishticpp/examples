/*
 * A row of the PDF Playground's bookmark tree: a wrapped title and its own disclosure arrow.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/pdfplayground/BookmarkCell.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;

namespace uiGraphics = com::srishticpp::ui::graphics;

BookmarkCell::BookmarkCell() {
   setAccessibleRole(AccessibleRole::TREE_ITEM);
}

BookmarkCell::~BookmarkCell() = default;

richtext::RichTextLayout BookmarkCell::layout(const TreeItem<PdfOutlineItem>& row, sdouble width) {
   const sdouble indent = 8.0_sd + row.depth() * 16.0_sd;

   return(richtext::RichTextLayout(richtext::RichTextDocument::fromPlainText(row.item().title()),
                                   Math::max(1.0_sd, width - indent - 24.0_sd), theme::ThemeManager::theme()));
}

void BookmarkCell::onCellUpdated(Optional<TreeItem<PdfOutlineItem> > previous) {
   ViewportCell<TreeItem<PdfOutlineItem> >::onCellUpdated(previous);

   setAccessibleName(item().isPresent() ? item().get().item().title() : String::EMPTY);
   invalidatePaint();
}

void BookmarkCell::onPaint(uiGraphics::Canvas& canvas) {
   if (isEmpty()) {
      return;
   }
   const auto      row     = item().get();
   const auto      current = theme::ThemeManager::theme();
   const auto      ink     = current.color(theme::ThemeColorToken::TEXT);
   const Rectangle area(0.0_sd, 0.0_sd, bounds().width(), bounds().height());

   if (isSelected()) {
      canvas.fillRectangle(area, uiGraphics::Paint(current.color(theme::ThemeColorToken::TEXT_SELECTION)));
   }
   const sdouble indent = 8.0_sd + row.depth() * 16.0_sd;

   if (!row.isLeaf()) {
      icon::IconRegistry::builtIn(row.isExpanded() ? uiGraphics::StandardIcon::CHEVRON_DOWN :
                                  uiGraphics::StandardIcon::CHEVRON_RIGHT)
      .paint(canvas, Rectangle(indent, 5.0_sd, 14.0_sd, 14.0_sd), ink);
   }
   layout(row, area.width()).paint(canvas, Point(indent + 16.0_sd, 4.0_sd), richtext::RichTextCursor(), false);
   if (isLogicallyFocused()) {
      canvas.strokeRectangle(area, uiGraphics::Pen(current.color(theme::ThemeColorToken::FOCUS_BORDER)));
   }
}
} // namespace com::example::pdfplayground
