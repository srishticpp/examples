// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/completeness/SideOrBelow.hpp"

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::completeness {
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

struct SideOrBelow::Data {
   SafePointer<SplitLayout> dSplit;
   sdouble                  dNarrowerThan = 0.0_sd;
};

SafePointer<SideOrBelow> SideOrBelow::of(SafePointer<SplitLayout> split, sdouble narrowerThan) {
   SafePointer<SideOrBelow> held = SafePointer<SideOrBelow>::create(split, narrowerThan);

   held->addChild(SafePointer<Component>(split));   // once a handle holds it: a container takes children only then
   return(held);
}

SideOrBelow::SideOrBelow(SafePointer<SplitLayout> split, sdouble narrowerThan) : mData(SafePointer<Data>::create()) {
   split.requireNonNull("split");
   mData->dSplit        = split;
   mData->dNarrowerThan = narrowerThan;
}

SideOrBelow::~SideOrBelow() = default;

Size SideOrBelow::onMeasure(Constraints constraints) {
   return(mData->dSplit->measure(constraints));
}

void SideOrBelow::onArrange(Rectangle localBounds) {
   // Stacked only where it is narrow and not much wider than tall: a phone held sideways is short, and stacking
   // there would leave each pane a strip, so its panes stay side by side however narrow the window.
   const sbool stacked = localBounds.width() < mData->dNarrowerThan &&
                         localBounds.width() < localBounds.height() * 1.25_sd;
   const Orientation wanted = stacked ? Orientation::VERTICAL : Orientation::HORIZONTAL;

   if (mData->dSplit->orientation() != wanted) {
      mData->dSplit->setOrientation(wanted);   // turned before it is laid out, so this pass is already the new way
   }
   (void)mData->dSplit->measure(Constraints::tight(Size(localBounds.width(), localBounds.height())));
   mData->dSplit->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}
} // namespace com::example::completeness
