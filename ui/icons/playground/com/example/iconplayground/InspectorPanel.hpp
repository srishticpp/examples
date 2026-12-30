/*
 * What the registry holds for the selected icon and for every name, read without loading anything.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_ICONPLAYGROUND_INSPECTORPANEL_HPP
#define COM_EXAMPLE_ICONPLAYGROUND_INSPECTORPANEL_HPP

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
 * @brief What the registry holds: for the selected icon, every fact
 *        `IconRegistry::describe()` answers, and for every registered name a
 *        row saying where it comes from, whether its resource has been read,
 *        and which themes have art of their own.
 *
 * @details Everything here is read with `describe()`, which opens nothing, so
 * the inspector costs no file access and changes nothing a later draw does. A
 * resource no one has drawn is listed as not read yet, and its row draws an
 * empty frame rather than the icon: drawing it would read it, and the row
 * would no longer be true. The list is read again by `refresh()` -- after the
 * registry changes, or when the tab is shown. It is a UI-thread object, as
 * every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<InspectorPanel> inspector = SafePointer<InspectorPanel>::create();
 *   inspector->show("demo.save"_s);
 *   inspector->refresh();
 * @endcode
 *
 * @since SCPP1.0
 */
class InspectorPanel final : public Container {
public:

   /**
    * @brief Creates the inspector, describing nothing until `show()`.
    * @par Usage
    * @code
    *   SafePointer<InspectorPanel>::create();
    * @endcode
    */
   InspectorPanel();

   /**
    * @brief Creates the null-state inspector.
    * @param value The null marker.
    */
   InspectorPanel(snull value);

   /// Destroys the inspector.
   ~InspectorPanel() override;

   /**
    * @brief Describes @p name as the selected icon, and reads the list again.
    * @param name The icon's registered or built-in name.
    * @par Usage
    * @code
    *   inspector->show("srishti.close"_s);
    * @endcode
    */
   void show(const String& name);

   /**
    * @brief Reads the selected icon's facts and the list again, from the registry as it stands.
    * @par Usage
    * @code
    *   inspector->refresh();
    * @endcode
    */
   void refresh();

   /**
    * @brief Returns whether this is the null-state inspector.
    * @return `true` for the inspector made with `null`.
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
