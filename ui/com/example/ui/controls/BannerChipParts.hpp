// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the widgets BannerChipDemo's listeners share -- the banner, the chip row and the chips it holds.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_BANNERCHIPPARTS_HPP
#define COM_EXAMPLE_UI_CONTROLS_BANNERCHIPPARTS_HPP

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
 * @brief Everything the banner and chip screen reads from or writes to.
 *
 * @details Copies share one state: the demo makes one and every listener captures a copy, so a control set
 * through one copy is seen through all of them. Not synchronized; touched only on the UI thread.
 */
class BannerChipParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no controls and no chips yet. */
   BannerChipParts();

   /** @brief Makes the null-state parts. */
   BannerChipParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~BannerChipParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The banner the setters and Renew change. */
   SafePointer<Banner> getNotice() const;

   /** @brief Sets the banner the setters and Renew change. */
   void setNotice(SafePointer<Banner> value);

   /** @brief The row the chips sit in. */
   SafePointer<Row> getChipRow() const;

   /** @brief Sets the row the chips sit in. */
   void setChipRow(SafePointer<Row> value);

   /** @brief The field that adds a chip. */
   SafePointer<SearchField> getAdd() const;

   /** @brief Sets the field that adds a chip. */
   void setAdd(SafePointer<SearchField> value);

   /** @brief The line that says which filters are on. */
   SafePointer<Label> getSummary() const;

   /** @brief Sets the line that says which filters are on. */
   void setSummary(SafePointer<Label> value);

   /** @brief The chips, in the order they were added. */
   DynamicArray<SafePointer<Chip> > getChips() const;

   /** @brief Sets the chips, in the order they were added. */
   void setChips(DynamicArray<SafePointer<Chip> > value);

   /** @brief Adds @p chip after the others. */
   void addChip(SafePointer<Chip> chip);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_BANNERCHIPPARTS_HPP
