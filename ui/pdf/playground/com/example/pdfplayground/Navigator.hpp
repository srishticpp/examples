/*
 * The column beside the page: the document's pages as a list and its bookmarks as a tree.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_NAVIGATOR_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_NAVIGATOR_HPP

#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/pdf/PdfDocument.hpp"
#include "com/srishticpp/pdf/navigation/outline/PdfOutlineItem.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::pdf::PdfDocument;
using com::srishticpp::pdf::navigation::outline::PdfOutlineItem;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
/// @endcond

/**
 * @brief The pages and the bookmarks of the open document, to choose from.
 *
 * @details A `ListView` names each page with its number and its media box,
 * and a `TreeView` holds the outline `PdfOutline::read()` gives, under a
 * root named for the document, with the items the file marks open expanded.
 * Choosing a page or a bookmark calls the handler set for it; the playground
 * then shows that page. `selectPage()` moves the list's selection without
 * calling the handler, so the view can follow a page chosen another way. A
 * UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<Navigator> navigator = SafePointer<Navigator>::create();
 *   navigator->setDocument(document, "guide.pdf"_s);
 *   navigator->setPageChosen(Function<void(sint)>([](sint index) { ... }));
 * @endcode
 *
 * @since SCPP1.0
 */
class Navigator final : public Container {
public:

   /**
    * @brief Creates the navigator, showing no document.
    * @par Usage
    * @code
    *   SafePointer<Navigator> navigator = SafePointer<Navigator>::create();
    * @endcode
    */
   Navigator();

   /**
    * @brief Creates the null-state navigator.
    * @param value The null marker.
    */
   Navigator(snull value);

   /// Destroys the navigator.
   ~Navigator() override;

   /**
    * @brief Lists the pages and bookmarks of @p document.
    * @param document The document; null-state empties both.
    * @param title What to call the bookmarks' root: the document's title, or its file's name.
    * @par Usage
    * @code
    *   navigator->setDocument(document, document.info().title().orElse("guide.pdf"_s));
    * @endcode
    */
   void setDocument(const PdfDocument& document, const String& title);

   /**
    * @brief Selects page @p index in the list without calling the page handler.
    * @param index The page, from 0; one outside the list clears the selection.
    * @par Usage
    * @code
    *   navigator->selectPage(2_si);
    * @endcode
    */
   void selectPage(sint index);

   /**
    * @brief How many bookmarks the document has, over the whole tree.
    * @return The count; 0 with no document or no outline.
    * @par Usage
    * @code
    *   navigator->bookmarkCount();   // 4 for the sample
    * @endcode
    */
   sint bookmarkCount() const;

   /**
    * @brief Sets what happens when a page is chosen in the list.
    * @param handler Called with the page's index.
    * @par Usage
    * @code
    *   navigator->setPageChosen(Function<void(sint)>([weak](sint index) { ... }));
    * @endcode
    */
   void setPageChosen(Function<void(sint)> handler);

   /**
    * @brief Sets what happens when a bookmark is chosen in the tree.
    * @param handler Called with the bookmark; never with the root.
    * @par Usage
    * @code
    *   navigator->setBookmarkChosen(Function<void(PdfOutlineItem)>([weak](PdfOutlineItem item) { ... }));
    * @endcode
    */
   void setBookmarkChosen(Function<void(PdfOutlineItem)> handler);

   /**
    * @brief Returns whether this is the null-state navigator.
    * @return `true` for the navigator made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the column in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::pdfplayground

#endif
