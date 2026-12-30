/*
 * Two panes split side by side in a wide window and one above the other in a narrow one.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_SIDEORBELOW_HPP
#define COM_EXAMPLE_COMPLETENESS_SIDEORBELOW_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/layout/SplitLayout.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Holds a split whose panes stand side by side while there is width for both and one above the other
 *        when there is not.
 *
 * @details The playground's views and its event log share the window: on a desktop the log is a column beside
 * the views, and on a phone held upright a column a third of its width left both too narrow to read. Each
 * layout pass decides by the width it is given, so turning the phone or narrowing the window moves the log
 * below the views and back. A window that is narrow but short -- a phone held sideways -- keeps them side by
 * side: stacked there, each would be a strip.
 *
 * Like every component, it is used on the UI thread only.
 *
 * @par Usage
 * @code
 *   shell->setContent(SafePointer<Component>(SideOrBelow::of(panes, 760.0_sd)));
 * @endcode
 *
 * @since SCPP1.0
 */
class SideOrBelow final : public com::srishticpp::ui::Container {
public:

   /**
    * @brief A `SideOrBelow` holding @p split, turned to stand its panes one above the other when narrower than
    *        @p narrowerThan and not much wider than it is tall.
    * @param split The split; must be non-null. Its orientation is this container's from now on.
    * @param narrowerThan The width below which the panes are stacked.
    * @return The container, with @p split as its child.
    * @throws NullPointerException if @p split is null.
    * @par Usage
    * @code
    *   SideOrBelow::of(panes, 760.0_sd)->childCount();   // 1
    * @endcode
    */
   static SafePointer<SideOrBelow> of(SafePointer<com::srishticpp::ui::layout::SplitLayout> split,
                                      sdouble narrowerThan);

   /**
    * @brief The container for @p split, which `of()` then adds as its child; `of()` is the one callers want.
    * @param split The split; its orientation is this container's from now on.
    * @param narrowerThan The width below which the panes are stacked.
    * @throws NullPointerException if @p split is null.
    * @par Usage
    * @code
    *   SafePointer<SideOrBelow> held = SafePointer<SideOrBelow>::create(panes, 760.0_sd);
    *   held->addChild(SafePointer<Component>(panes));   // as of() does
    * @endcode
    */
   SideOrBelow(SafePointer<com::srishticpp::ui::layout::SplitLayout> split, sdouble narrowerThan);

   /** @brief Releases the container; its split goes with it unless held elsewhere. */
   ~SideOrBelow() override;

protected:
   /// What the split measures.
   com::srishticpp::ui::geometry::Size onMeasure(com::srishticpp::ui::geometry::Constraints constraints) override;

   /// The split turned for the width given, then laid out over it.
   void onArrange(com::srishticpp::ui::geometry::Rectangle localBounds) override;

private:
   /// The split and the width it turns at.
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::completeness

#endif
