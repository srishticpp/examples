// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/ui/controls/AdaptiveRow.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/geometry/Insets.hpp"

using com::srishticpp::ui::Component;
using com::srishticpp::ui::geometry::Insets;

namespace com::example::ui::controls {
AdaptiveRow::AdaptiveRow(sdouble narrowest, sdouble spacing) : mData(SafePointer<Data>::create()) {
   mData->dNarrowest = narrowest;
   mData->dSpacing   = spacing;
}

AdaptiveRow::AdaptiveRow(snull) : Container(null), mData(null) {
}

AdaptiveRow::~AdaptiveRow() = default;

sbool AdaptiveRow::isNull() const {
   return(!mData);
}

sbool AdaptiveRow::stacksAt(sdouble width) const {
   return(width < mData->dNarrowest);
}

Size AdaptiveRow::onMeasure(Constraints constraints) {
   const sdouble width   = constraints.hasBoundedWidth() ? constraints.maximumWidth() : mData->dNarrowest;
   const sbool   stacked = stacksAt(width);
   sdouble       across  = 0.0_sd;
   sdouble       down    = 0.0_sd;
   sdouble       left    = width;

   for (sint i = 0_si; i < childCount(); ++i) {
      SafePointer<Component> child  = childAt(i);
      const Insets           margin = child->layoutParameters().margin();
      const sbool            last   = i == childCount() - 1_si;
      // Stacked, or the last side by side: the whole width that is left. Otherwise: as wide as it likes.
      const sdouble room = stacked || last ? Math::max(0.0_sd, left - margin.horizontal()) : width;
      const Size    size = child->measure(Constraints(0.0_sd, room, 0.0_sd, constraints.maximumHeight()));
      const sdouble gap  = i == 0_si ? 0.0_sd : mData->dSpacing;

      if (stacked) {
         across = Math::max(across, size.width() + margin.horizontal());
         down  += gap + size.height() + margin.vertical();
      } else {
         across += gap + size.width() + margin.horizontal();
         down    = Math::max(down, size.height() + margin.vertical());
         left    = Math::max(0.0_sd, left - gap - size.width() - margin.horizontal());
      }
   }
   return(constraints.constrain(Size(across, down)));
}

void AdaptiveRow::onArrange(Rectangle localBounds) {
   const sbool stacked = stacksAt(localBounds.width());
   sdouble     x       = 0.0_sd;
   sdouble     y       = 0.0_sd;
   // Side by side, what the children leave of the width goes to those that grow, by their grow; with none growing,
   // to the last.
   sdouble taken = 0.0_sd;
   sdouble grows = 0.0_sd;

   // A child that grows takes its share alone: a column of sliders wants the whole width, and counting that first left
   // nothing to share.
   for (sint i = 0_si; i < childCount(); ++i) {
      SafePointer<Component> child = childAt(i);
      const sdouble          grow  = child->layoutParameters().grow();

      taken += (i == 0_si ? 0.0_sd : mData->dSpacing) + child->layoutParameters().margin().horizontal() +
               (grow > 0.0_sd ? 0.0_sd : child->desiredSize().width());
      grows += grow;
   }
   const sdouble spare = Math::max(0.0_sd, localBounds.width() - taken);

   for (sint i = 0_si; i < childCount(); ++i) {
      SafePointer<Component> child  = childAt(i);
      const Insets           margin = child->layoutParameters().margin();
      const sdouble          grow   = child->layoutParameters().grow();
      const sbool            last   = i == childCount() - 1_si;
      const Size             wanted = child->desiredSize();
      const sdouble          gap    = i == 0_si ? 0.0_sd : mData->dSpacing;

      if (stacked) {
         y += gap;
         // The last child, if it grows, takes what is left of the height as well: a scroll view of controls under
         // a 3D view fills the rest of the page and scrolls there, rather than running past its bottom edge.
         const sdouble left   = Math::max(0.0_sd, localBounds.height() - y - margin.vertical());
         const sdouble height = last && grow > 0.0_sd ? left : wanted.height();

         child->arrange(Rectangle(margin.left(), y + margin.top(),
                                  Math::max(0.0_sd, localBounds.width() - margin.horizontal()), height));
         y += height + margin.vertical();
      } else {
         x += gap;
         const sdouble share = grows > 0.0_sd ? spare * grow / grows : last ? spare : 0.0_sd;
         const sdouble basis = grow > 0.0_sd ? 0.0_sd : wanted.width();
         const sdouble width = Math::min(basis + share,
                                         Math::max(0.0_sd, localBounds.width() - x - margin.horizontal()));
         const sdouble room = Math::max(0.0_sd, localBounds.height() - margin.vertical());
         // A child that grows takes the whole height as well, as a 3D view fills its pane; the rest stand at their own.
         const sdouble height = grow > 0.0_sd ? room : Math::min(wanted.height(), room);

         child->arrange(Rectangle(x + margin.left(), margin.top(), width, height));
         x += width + margin.horizontal();
      }
   }
}
} // namespace com::example::ui::controls
