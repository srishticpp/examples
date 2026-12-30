/*
 * The small pieces every panel of the playground is built from: headings, notes and captions.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_PANELPARTS_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_PANELPARTS_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/control/Label.hpp"

namespace com::example::iconplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief The pieces every panel of the playground is built from, so the tabs
 *        share one look: a section heading, a quieter note, and a control
 *        captioned under it.
 *
 * @details A static-only utility; each call makes new components.
 *
 * @par Usage
 * @code
 *   column->addChild(SafePointer<Component>(PanelParts::heading("Icon only"_s)));
 *   column->addChild(SafePointer<Component>(PanelParts::note("Drawn in the text's ink"_s)));
 *   row->addChild(PanelParts::captioned(SafePointer<Component>(button), "Disabled"_s));
 * @endcode
 *
 * @since SCPP1.0
 */
class PanelParts final {
public:

   /**
    * @brief Makes a section heading.
    * @param text The heading.
    * @return A label in the heading style.
    * @par Usage
    * @code
    *   PanelParts::heading("Theme variants"_s);
    * @endcode
    */
   static SafePointer<Label> heading(const String& text);

   /**
    * @brief Makes a note: text that explains rather than names.
    * @param text The note.
    * @return A label in the secondary style.
    * @par Usage
    * @code
    *   PanelParts::note("Point at it"_s);
    * @endcode
    */
   static SafePointer<Label> note(const String& text);

   /**
    * @brief Makes a note of several lines, one label to a line.
    * @details A label does not wrap its text, so a note longer than a narrow
    *          window is written as the lines it is read in.
    * @param lines The note's lines, in order.
    * @return The lines, stacked, as one component.
    * @par Usage
    * @code
    *   PanelParts::lines(Array<String>::of("Real buttons."_s, "Point at them."_s));
    * @endcode
    */
   static SafePointer<Component> lines(const Array<String>& lines);

   /**
    * @brief Keeps @p component at its own width rather than stretched across its column.
    * @param component The component, a button say.
    * @return @p component.
    * @par Usage
    * @code
    *   column->addChild(PanelParts::natural(SafePointer<Component>(button)));
    * @endcode
    */
   static SafePointer<Component> natural(SafePointer<Component> component);

   /**
    * @brief Stacks @p component over a note captioning it, both centred.
    * @param component The control captioned.
    * @param caption What the caption says.
    * @return The pair, as one component.
    * @par Usage
    * @code
    *   PanelParts::captioned(SafePointer<Component>(button), "Pressed"_s);
    * @endcode
    */
   static SafePointer<Component> captioned(SafePointer<Component> component, const String& caption);

   /**
    * @brief Stacks @p component over @p caption, both centred: for a caption
    *        its caller rewrites as the control changes.
    * @param component The control captioned.
    * @param caption The caption's label, kept by the caller.
    * @return The pair, as one component.
    * @par Usage
    * @code
    *   SafePointer<Label> state = PanelParts::note("Selected: on"_s);
    *   PanelParts::captioned(SafePointer<Component>(toggle), state);
    * @endcode
    */
   static SafePointer<Component> captioned(SafePointer<Component> component, SafePointer<Label> caption);

private:
   PanelParts() = delete;
};
} // namespace com::example::iconplayground

#endif
