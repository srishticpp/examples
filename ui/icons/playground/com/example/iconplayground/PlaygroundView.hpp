/*
 * The Icon Playground's content: a size and a theme to see icons under, the gallery, and the selected icon.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_PLAYGROUNDVIEW_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_PLAYGROUNDVIEW_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/Window.hpp"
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
 * @brief The Icon Playground's content: a title, a size chooser and a theme
 *        switch along the top; the gallery of every icon, filtered by name, in
 *        a tab with the selected icon below it; and tabs for the icon's states,
 *        the controls that carry it, the registry, an inspector of what the
 *        registry holds, and diagnostics.
 *
 * @details A size change redraws every tile and the preview at that size; a
 * theme change redraws every icon in the new theme's ink -- the monochrome
 * ones follow it, and the logo's dark art replaces its light art -- and the
 * preview says again what the selected name now resolves to. Every icon is
 * drawn through `Icon::named()`, the path every control's icon takes. It is a
 * UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   IconLibrary::install();
 *   SafePointer<PlaygroundView> view = SafePointer<PlaygroundView>::create();
 *   shell->setContent(SafePointer<Component>(view));
 *   view->select("demo.logo"_s);
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundView final : public Container {
public:

   /**
    * @brief Creates the view, every icon at 24 pixels and the first application icon selected.
    * @details Reads the registry as it stands: install the icons first.
    * @par Usage
    * @code
    *   SafePointer<PlaygroundView>::create();
    * @endcode
    */
   PlaygroundView();

   /**
    * @brief Creates the null-state view.
    * @param value The null marker.
    */
   PlaygroundView(snull value);

   /// Destroys the view.
   ~PlaygroundView() override;

   /**
    * @brief Sets the window the playground's file dialog opens over; null-state as it closes.
    * @param owner The playground's window.
    * @par Usage
    * @code
    *   view->setOwner(shell->window());
    * @endcode
    */
   void setOwner(com::srishticpp::ui::Window owner);

   /**
    * @brief Selects @p name: outlines its tile and shows it in the preview.
    * @param name The icon's registered or built-in name.
    * @par Usage
    * @code
    *   view->select("srishti.search"_s);
    * @endcode
    */
   void select(const String& name);

   /**
    * @brief Returns whether this is the null-state view.
    * @return `true` for the view made with `null`.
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

   /// Shows @p data's selection in the gallery and the preview at its size.
   static void refresh(SafePointer<Data> data);

   /// Builds the gallery again after a name was registered or taken back, and says so everywhere.
   static void changed(SafePointer<Data> data);

   /// Says how many icons the filter shows.
   static void count(SafePointer<Data> data);
};
} // namespace com::example::iconplayground

#endif
