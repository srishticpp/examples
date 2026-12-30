/*
 * The Model/View Playground's tab icons, drawn from SVG: a list, a table and a tree.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_PANEICONS_HPP
#define COM_EXAMPLE_MODELVIEW_PANEICONS_HPP

#include "com/srishticpp/ui/icon/Icon.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The icons on the playground's tabs, one for each kind of view.
 *
 * @details A static-only utility. Each icon is a small SVG parsed once per
 * call into an `Icon`, drawn in colours of its own -- as an editor marks its
 * tabs by kind of file -- so they read on the light and the dark theme alike
 * and do not take the tab's ink.
 *
 * @par Usage
 * @code
 *   tabs->addTab(Tab("list"_s, "List"_s, pane).withIcon(PaneIcons::list()));
 * @endcode
 *
 * @since SCPP1.0
 */
class PaneIcons final {
public:
   PaneIcons() = delete;

   /**
    * @brief Rows of items: three bullets and their lines, in blue.
    * @return The list tab's icon.
    * @par Usage
    * @code
    *   PaneIcons::list().isEmpty();   // false: drawn from its SVG
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon list();

   /**
    * @brief A grid of cells under a header row, in green.
    * @return The table tab's icon.
    * @par Usage
    * @code
    *   PaneIcons::table().isEmpty();   // false
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon table();

   /**
    * @brief A root with two branches and their leaves, in amber.
    * @return The tree tab's icon.
    * @par Usage
    * @code
    *   PaneIcons::tree().isEmpty();   // false
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon tree();

   /**
    * @brief A branch beside two columns of values, in violet.
    * @return The columns tab's icon.
    * @par Usage
    * @code
    *   PaneIcons::columns().isEmpty();   // false
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon columns();

   /**
    * @brief Two labelled fields, one under the other, in rose.
    * @return The form tab's icon.
    * @par Usage
    * @code
    *   PaneIcons::form().isEmpty();   // false
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon form();

   /**
    * @brief One sheet behind another with an arrow between, in teal.
    * @return The proxies tab's icon.
    * @par Usage
    * @code
    *   PaneIcons::proxies().isEmpty();   // false
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon proxies();
};
} // namespace com::example::modelview

#endif
