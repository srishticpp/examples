// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Page: a tab page of the animation playground, held to one height so the controls below do not move between tabs.
#pragma once

#ifndef COM_EXAMPLE_UI_ANIMATION_PAGE_HPP
#define COM_EXAMPLE_UI_ANIMATION_PAGE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
/// @endcond

/**
 * @brief A tab page told its height, as LayoutsDemo's panels are: the tabs' notes differ in
 *        length, and a page as tall as its own content moved the buttons under it on every switch.
 */
class Page final : public Container {
public:
   /** @brief How tall every tab page is: the same for all, so the controls below do not move between tabs. */
   static constexpr sdouble PAGE_HEIGHT = 48.0_sd;   // two lines of note: every tab's note keeps to two

   /** @brief A page around @p content, which it adds at its first layout. */
   explicit Page(SafePointer<Component> content);

   /** @brief The null-state page. */
   Page(snull);

   ~Page() override = default;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   void attach();

   struct Data {
      SafePointer<Component> dContent{ null };
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::animation

#endif // COM_EXAMPLE_UI_ANIMATION_PAGE_HPP
