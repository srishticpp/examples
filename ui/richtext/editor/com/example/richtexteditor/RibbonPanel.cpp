// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/richtexteditor/RibbonPanel.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/geometry/CornerRadius.hpp"
#include "com/srishticpp/ui/geometry/Insets.hpp"
#include "com/srishticpp/ui/graphics/Paint.hpp"
#include "com/srishticpp/ui/graphics/Pen.hpp"
#include "com/srishticpp/ui/theme/ThemeColorToken.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"
#include "com/srishticpp/ui/theme/ThemeMetricToken.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::ui::theme;
using com::srishticpp::ui::control::ScrollBarPolicy;
using com::srishticpp::ui::control::ScrollView;

struct RibbonPanel::Data {
   SafePointer<Component>                  dContent;
   /// The content, scrolling inside the panel when the panel is held shorter than it.
   SafePointer<ScrollView>                 dScroll;
   DynamicArray<WeakPointer<RibbonPanel> > dPeers;
   /// The height of the view the panel sits in, negative while unknown: the panel keeps to a share of it.
   sdouble                                 dViewHeight = -1.0_sd;
   /// The height this panel needs for its own content, as last measured.
   sdouble                                 dOwnHeight = 0.0_sd;
};

namespace {
/// The gap between the tab strip and the panel, and the panel's padding.
const sdouble GAP       = 4.0_sd;
const sdouble PADDING_X = 10.0_sd;
const sdouble PADDING_Y = 6.0_sd;

/// The most of the height it is given a panel takes, so the document keeps the rest -- a phone's
/// screen with its keyboard up -- with its controls scrolling inside it.
const sdouble MOST_OF_HEIGHT = 0.3_sd;

/// The least a held-short panel keeps: one row of its controls.
const sdouble LEAST_HEIGHT = 64.0_sd;
} // namespace

RibbonPanel::RibbonPanel(SafePointer<Component> content) : mData(SafePointer<Data>::create()) {
   content.requireNonNull("content");
   mData->dContent = content;
   mData->dScroll  = SafePointer<ScrollView>::create(content);
   mData->dScroll->setHorizontalPolicy(ScrollBarPolicy::NEVER);
}

RibbonPanel::RibbonPanel(snull) : Container(null), mData(null) {
}

RibbonPanel::~RibbonPanel() = default;

void RibbonPanel::matchHeightOf(SafePointer<RibbonPanel> peer) {
   peer.requireNonNull("peer");
   mData->dPeers.add(WeakPointer<RibbonPanel>(peer));
}

void RibbonPanel::fitWithin(sdouble height) {
   if (mData->dViewHeight != height) {
      mData->dViewHeight = height;
      invalidateMeasure();
   }
}

sbool RibbonPanel::isNull() const {
   return(!mData || Container::isNull());
}

Size RibbonPanel::onMeasure(Constraints constraints) {
   attach();
   const sdouble width  = constraints.hasBoundedWidth() ? constraints.maximumWidth() : 10000.0_sd;
   const sdouble inner  = Math::max(0.0_sd, width - PADDING_X * 2.0_sd);
   const Size    asked  = mData->dContent->measure(Constraints(0.0_sd, inner, 0.0_sd, constraints.maximumHeight()));
   sdouble       height = GAP + PADDING_Y * 2.0_sd + asked.height();

   mData->dOwnHeight = height;
   // Each peer's content measured now, at this width, whether or not its tab was ever shown: matched only to
   // heights already seen, a panel grew the first time a taller tab was visited and stayed so.
   for (sint i = 0_si; i < mData->dPeers.size(); ++i) {
      if (SafePointer<RibbonPanel> peer = mData->dPeers[i].lock()) {
         peer->attach();
         const Size theirs = peer->mData->dContent->measure(Constraints(0.0_sd, inner, 0.0_sd,
                                                                        constraints.maximumHeight()));

         height = Math::max(height, GAP + PADDING_Y * 2.0_sd + theirs.height());
      }
   }
   // Where the view is short -- a phone, its keyboard up -- the panel keeps
   // to a share of it and its rows scroll, rather than leaving the document a
   // few lines. A desktop's window is tall enough never to be held short. The
   // view's height, not the constraint: the column above measures the panel
   // with no bound on its height.
   if (mData->dViewHeight >= 0.0_sd) {
      height = Math::min(height, Math::max(LEAST_HEIGHT, mData->dViewHeight * MOST_OF_HEIGHT));
   }
   return(constraints.constrain(Size(asked.width() + PADDING_X * 2.0_sd, height)));
}

void RibbonPanel::onArrange(Rectangle localBounds) {
   attach();
   // At the top, at the height it asked for: a panel made taller to match
   // its peers keeps its controls where a reader's eye finds the others.
   const sdouble room = Math::max(0.0_sd, localBounds.height() - GAP - PADDING_Y * 2.0_sd);

   const sdouble inner = Math::max(0.0_sd, localBounds.width() - PADDING_X * 2.0_sd);
   // As tall as the content where it fits -- a scroll view stretches what it
   // holds to its own height -- and the room, scrolling, where it does not.
   const sdouble shown = Math::min(room, mData->dContent->desiredSize().height());

   (void)mData->dScroll->measure(Constraints::tight(Size(inner, shown)));
   mData->dScroll->arrange(Rectangle(PADDING_X, GAP + PADDING_Y, inner, shown));
}

void RibbonPanel::onPaint(Canvas& canvas) {
   const Theme&    theme = ThemeManager::theme();
   const Rectangle area  = bounds();
   const Rectangle panel = Rectangle(0.0_sd, GAP, area.width(), Math::max(0.0_sd, area.height() - GAP))
                           .inset(Insets(0.5_sd));
   const CornerRadius radius(theme.metric(ThemeMetricToken::CORNER_RADIUS));

   canvas.fillRoundedRectangle(panel, radius, Paint(theme.color(ThemeColorToken::RAISED_SURFACE)));
   canvas.strokeRoundedRectangle(panel, radius, Pen(theme.color(ThemeColorToken::BORDER), 1.0_sd));
   Container::onPaint(canvas);
}

void RibbonPanel::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dScroll));
   }
}
} // namespace com::example::richtexteditor
