/*
 * The Model/View Playground's sample staff: names, teams, roles, progress and who is on site.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_SAMPLESTAFF_HPP
#define COM_EXAMPLE_MODELVIEW_SAMPLESTAFF_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/icon/Icon.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground's sample staff, and the icons every pane draws them with.
 *
 * @details A static-only utility. Each person is a row of five texts --
 * name, team, role, progress from 0 to 100, and "yes" or "no" for on site --
 * the columns the table shows; the list shows the names, and the tree the
 * teams with their people under them.
 *
 * @par Usage
 * @code
 *   SampleStaff::rows()[0_si][0_si];   // "Ada Lovelace"
 *   SampleStaff::teams();              // Design, Platform, Support
 * @endcode
 *
 * @since SCPP1.0
 */
class SampleStaff final {
public:

   /**
    * @brief Every person, as a row of name, team, role, progress and on site.
    * @return The rows, in the order the playground starts with.
    * @par Usage
    * @code
    *   SampleStaff::rows().length();   // 12
    * @endcode
    */
   static Array<Array<String> > rows();

   /**
    * @brief The teams, in the order the tree shows them.
    * @return The team names.
    * @par Usage
    * @code
    *   SampleStaff::teams()[0_si];   // "Design"
    * @endcode
    */
   static Array<String> teams();

   /**
    * @brief The team @p name belongs to, from the sample; empty for a name it does not hold.
    * @param name A person's name.
    * @return The team.
    * @par Usage
    * @code
    *   SampleStaff::teamOf("Ada Lovelace"_s);   // "Platform"
    * @endcode
    */
   static String teamOf(const String& name);

   /**
    * @brief The role @p name has, from the sample; empty for a name it does not hold.
    * @param name A person's name.
    * @return The role.
    * @par Usage
    * @code
    *   SampleStaff::roleOf("Ada Lovelace"_s);   // "Engineer"
    * @endcode
    */
   static String roleOf(const String& name);

   /**
    * @brief The icon a team is drawn with: a folder.
    * @return The icon, an SVG in the ink it is drawn in.
    * @par Usage
    * @code
    *   SampleStaff::teamIcon().paint(canvas, box, ink);
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon teamIcon();

   /**
    * @brief The icon a person of @p team is drawn with: a figure, with the team's mark beside it.
    * @param team The person's team.
    * @return The icon, an SVG in the ink it is drawn in.
    * @par Usage
    * @code
    *   SampleStaff::personIcon("Design"_s);
    * @endcode
    */
   static com::srishticpp::ui::icon::Icon personIcon(const String& team);

private:
   SampleStaff() = delete;
};
} // namespace com::example::modelview

#endif
