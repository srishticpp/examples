/*
 * Holds a pane at a height of its own at least, so a short window scrolls it rather than clips it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_ATLEAST_HPP
#define COM_EXAMPLE_MODELVIEW_ATLEAST_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief One component, given at least a set height, inside a scroll view that scrolls it when the room is less.
 *
 * @details A pane of the playground fills its tab on a desktop window and is never squeezed below the height its
 * controls need: on a phone held sideways the tab is a strip a quarter of the window tall, and a pane laid out in
 * it clipped its buttons to nothing. `of()` answers the scroll view to put in the tab; inside it, an `AtLeast`
 * asks for its minimum height and lays its one child out over whatever height it is given, so a taller tab
 * stretches the child and a shorter one scrolls it.
 *
 * Like every component, it is used on the UI thread only.
 *
 * @par Usage
 * @code
 *   tabs->addTab(Tab("form"_s, "Form"_s, AtLeast::of(FormPane::make(log), 460.0_sd)));
 * @endcode
 *
 * @since SCPP1.0
 */
class AtLeast final : public com::srishticpp::ui::Container {
public:

   /**
    * @brief A vertical scroll view holding @p content, laid out at least @p minimumHeight tall.
    * @param content The pane; must be non-null.
    * @param minimumHeight The height below which the pane scrolls rather than shrinks.
    * @return The scroll view to show in the pane's place.
    * @throws NullPointerException if @p content is null.
    * @par Usage
    * @code
    *   SafePointer<Component> shown = AtLeast::of(pane, 420.0_sd);   // a ScrollView
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> of(SafePointer<com::srishticpp::ui::Component> content,
                                                         sdouble minimumHeight);

   /**
    * @brief An `AtLeast` for @p content, which `of()` then adds as its child; `of()` is the one callers want.
    * @param content The child laid out over this container's bounds, once added.
    * @param minimumHeight The height this container asks for.
    * @par Usage
    * @code
    *   SafePointer<AtLeast> held = SafePointer<AtLeast>::create(pane, 420.0_sd);
    *   held->addChild(pane);   // as of() does: a container takes children once a handle holds it
    * @endcode
    */
   AtLeast(SafePointer<com::srishticpp::ui::Component> content, sdouble minimumHeight);

   /** @brief Releases the container; its child goes with it unless held elsewhere. */
   ~AtLeast() override;

protected:
   /// As wide as offered, and the minimum height tall.
   com::srishticpp::ui::geometry::Size onMeasure(com::srishticpp::ui::geometry::Constraints constraints) override;

   /// The child over the whole of what this container was given.
   void onArrange(com::srishticpp::ui::geometry::Rectangle localBounds) override;

private:
   /// The child and the height asked for.
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::modelview

#endif
