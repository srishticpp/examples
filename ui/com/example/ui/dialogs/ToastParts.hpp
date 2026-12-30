// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The controls and the server list the toast example works on, shared by its
// listeners through copies of one ToastParts.
#pragma once

#ifndef COM_EXAMPLE_UI_DIALOGS_TOASTPARTS_HPP
#define COM_EXAMPLE_UI_DIALOGS_TOASTPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::dialogs {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief Everything the toast screen reads from or writes to.
 *
 * @details Copies share one state: the demo makes one and every listener captures
 * a copy, so the list, its model and the Undo state are one. Not synchronized;
 * touched only on the UI thread.
 */
class ToastParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no controls and no servers yet. */
   ToastParts();

   /** @brief Makes the null-state parts. */
   ToastParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~ToastParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The list that shows the servers. */
   SafePointer<ListView<String> > getList() const;

   /** @brief Sets the list that shows the servers. */
   void setList(SafePointer<ListView<String> > value);

   /** @brief The model the list shows, rebuilt on every change. */
   SafePointer<StringListModel> getModel() const;

   /** @brief Sets the model the list shows, rebuilt on every change. */
   void setModel(SafePointer<StringListModel> value);

   /** @brief The field giving how long a toast stands. */
   SafePointer<NumericField> getSeconds() const;

   /** @brief Sets the field giving how long a toast stands. */
   void setSeconds(SafePointer<NumericField> value);

   /** @brief The switch that keeps a toast until it is dismissed. */
   SafePointer<Switch> getStays() const;

   /** @brief Sets the switch that keeps a toast until it is dismissed. */
   void setStays(SafePointer<Switch> value);

   /** @brief The line that counts the servers. */
   SafePointer<Label> getSummary() const;

   /** @brief Sets the line that counts the servers. */
   void setSummary(SafePointer<Label> value);

   /** @brief The servers, in the order the list shows them. */
   DynamicArray<String> getServers() const;

   /** @brief Sets the servers, in the order the list shows them. */
   void setServers(const DynamicArray<String>& value);

   /** @brief The server last taken away, so Undo has something to put back. */
   String getRemoved() const;

   /** @brief Sets the server last taken away, so Undo has something to put back. */
   void setRemoved(const String& value);

   /** @brief Where the server last taken away stood; negative once it is put back. */
   sint getRemovedAt() const;

   /** @brief Sets where the server last taken away stood; negative once it is put back. */
   void setRemovedAt(sint value);

   /** @brief Adds @p name at the end of the server list. */
   void addServer(const String& name);

   /** @brief Takes the server at @p index out of the server list. */
   void removeServerAt(sint index);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::dialogs

#endif // COM_EXAMPLE_UI_DIALOGS_TOASTPARTS_HPP
