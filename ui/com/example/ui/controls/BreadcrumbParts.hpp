// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the widgets and trail BreadcrumbDemo's listeners share.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_BREADCRUMBPARTS_HPP
#define COM_EXAMPLE_UI_CONTROLS_BREADCRUMBPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
/// @endcond

/**
 * @brief Everything the breadcrumb screen reads from or writes to.
 *
 * @details Copies share one state: the demo makes one and every listener captures a copy, so a control set
 * through one copy is seen through all of them. Not synchronized; touched only on the UI thread.
 */
class BreadcrumbParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no controls and an empty path. */
   BreadcrumbParts();

   /** @brief Makes the null-state parts. */
   BreadcrumbParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~BreadcrumbParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The trail of places above the one shown. */
   SafePointer<Breadcrumb> getTrail() const;

   /** @brief Sets the trail of places above the one shown. */
   void setTrail(SafePointer<Breadcrumb> value);

   /** @brief The list of what the current place holds. */
   SafePointer<ListView<String> > getChildren() const;

   /** @brief Sets the list of what the current place holds. */
   void setChildren(SafePointer<ListView<String> > value);

   /** @brief The column the list is rebuilt into. */
   SafePointer<Column> getHost() const;

   /** @brief Sets the column the list is rebuilt into. */
   void setHost(SafePointer<Column> value);

   /** @brief The line that says where the reader is. */
   SafePointer<Label> getSummary() const;

   /** @brief Sets the line that says where the reader is. */
   void setSummary(SafePointer<Label> value);

   /** @brief The names from the root to the place shown. */
   DynamicArray<String> getPath() const;

   /** @brief Sets the names from the root to the place shown. */
   void setPath(DynamicArray<String> value);

   /** @brief Goes one place deeper, into @p name. */
   void addToPath(const String& name);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_BREADCRUMBPARTS_HPP
