/*
 * What every tab builds with: event listeners and buttons from actions, growing and padded components, and a small project tree.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_PANESUPPORT_HPP
#define COM_EXAMPLE_COMPLETENESS_PANESUPPORT_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Window.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/Button.hpp"
#include "com/srishticpp/ui/control/DefaultTreeModel.hpp"
#include "com/srishticpp/ui/event/Event.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief What every tab builds with: event listeners and buttons from actions, growing and padded components, and a small project tree.
 * @since SCPP1.0
 */
class PaneSupport final {
public:

   /**
    * @brief An event listener that runs an action.
    * @param action What to run, whatever the event.
    * @return The listener.
    * @par Usage
    * @code
    *   (void)button->addEventListener(EventType::ACTION, PaneSupport::onEvent(action));
    * @endcode
    */
   static Function<void(SafePointer<com::srishticpp::ui::event::Event>)> onEvent(Function<void()> action);

   /**
    * @brief A button that runs an action.
    * @param text What the button says.
    * @param action What a press runs.
    * @return The button.
    * @par Usage
    * @code
    *   row->addChild(SafePointer<Component>(PaneSupport::button("Tile"_s, tile)));
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::control::Button> button(const String& text, Function<void()> action);

   /**
    * @brief A component set to grow and shrink with its row or column.
    * @param component The component.
    * @return The same component.
    * @par Usage
    * @code
    *   column->addChild(PaneSupport::grown(SafePointer<Component>(list)));
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> grown(SafePointer<com::srishticpp::ui::Component> component);

   /**
    * @brief A component in a column that leaves a margin around it, as a small window's content wants.
    * @param component The component; it grows to fill the column.
    * @return The column holding it.
    * @par Usage
    * @code
    *   builder.content(PaneSupport::padded(SafePointer<Component>(label)));
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> padded(SafePointer<com::srishticpp::ui::Component> component);

   /**
    * @brief A small project tree: src, docs and a README.
    * @return The tree.
    * @par Usage
    * @code
    *   SafePointer<DefaultTreeModel<String> > files = PaneSupport::project();
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::control::DefaultTreeModel<String> > project();

   /**
    * @brief The window holding a component.
    * @param inside A component in a shown window.
    * @return Its window.
    * @par Usage
    * @code
    *   Window main = PaneSupport::ownerOf(SafePointer<Component>(row));
    * @endcode
    */
   static com::srishticpp::ui::Window ownerOf(const SafePointer<com::srishticpp::ui::Component>& inside);

   PaneSupport() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_PANESUPPORT_HPP
