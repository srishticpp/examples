/*
 * The selected icon on real buttons in every state: normal, hover, pressed, selected, disabled.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_STATESPANEL_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_STATESPANEL_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::iconplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
/// @endcond

/**
 * @brief The selected icon on real buttons in every state they draw: at
 *        rest, under the pointer, pressed, selected, disabled, and as the
 *        primary action -- each with its text, then each again icon-only.
 *
 * @details Nothing here simulates a state: hovering and pressing are the
 * reader's to do, on the buttons captioned for them, and what is drawn is the
 * button's own painting. A button draws its icon in the ink it draws its text
 * in, so one monochrome icon follows every state -- the hover fill, the
 * disabled grey, the primary button's text on the accent -- with no icon of
 * its own per state; a coloured icon keeps its colours throughout, which is
 * what this panel is for seeing. The icon-only buttons are named for a reader
 * by their accessible name and a tooltip, as `ToolBar::addCommand()` names
 * its buttons. It is a UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<StatesPanel> states = SafePointer<StatesPanel>::create("demo.save"_s);
 *   states->showIcon("demo.logo"_s);   // every button now shows the logo
 * @endcode
 *
 * @since SCPP1.0
 */
class StatesPanel final : public Container {
public:

   /**
    * @brief Creates the panel, every button showing @p name.
    * @param name The icon's registered or built-in name.
    * @par Usage
    * @code
    *   SafePointer<StatesPanel>::create("srishti.search"_s);
    * @endcode
    */
   explicit StatesPanel(String name);

   /**
    * @brief Creates the null-state panel.
    * @param value The null marker.
    */
   StatesPanel(snull value);

   /// Destroys the panel.
   ~StatesPanel() override;

   /**
    * @brief Shows @p name on every button.
    * @param name The icon's registered or built-in name.
    * @par Usage
    * @code
    *   states->showIcon("demo.open"_s);
    * @endcode
    */
   void showIcon(const String& name);

   /**
    * @brief Returns whether this is the null-state panel.
    * @return `true` for the panel made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the content in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::iconplayground

#endif
