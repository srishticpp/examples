/*
 * The document dimmed under the Rich Text Editor's open outline drawer.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_OUTLINESCRIM_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_OUTLINESCRIM_HPP

#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/event/Event.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::event::Event;
using com::srishticpp::ui::graphics::Canvas;
/// @endcond

/**
 * @brief The document dimmed under the editor's open outline drawer.
 *
 * @details A tap on it closes the drawer, as a drawer's scrim does on a phone; nothing under it takes the touch.
 *
 * @par Usage
 * @code
 *   SafePointer<OutlineScrim> scrim = SafePointer<OutlineScrim>::create(Function<void()>([]() {
 *      // close the drawer
 *   }));
 * @endcode
 *
 * @since SCPP1.0
 */
class OutlineScrim final : public Component {
public:

   /**
    * @brief A scrim that runs @p close when tapped.
    * @param close What closes the drawer.
    */
   explicit OutlineScrim(Function<void()> close);

   ~OutlineScrim() override;

protected:
   /// The document under it, dimmed.
   void onPaint(Canvas& canvas) override;

   /// A press and release closes the drawer; both are consumed.
   void onEvent(SafePointer<Event> event) override;

private:
   /// What closes the drawer.
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::richtexteditor

#endif // COM_EXAMPLE_RICHTEXTEDITOR_OUTLINESCRIM_HPP
