// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/RenderPane.hpp"

#include "com/example/svgplayground/BoundsOverlay.hpp"
#include "com/example/svgplayground/Checkerboard.hpp"
#include "com/example/svgplayground/ZoomStage.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/layout/Stack.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::control::Label;
using com::srishticpp::ui::layout::Column;
using com::srishticpp::ui::layout::Stack;

struct RenderPane::Data {
   SafePointer<Column>        dColumn;
   SafePointer<Label>         dCaption;
   /// The picture between the ground and the outline: what moves between the two hosts.
   SafePointer<Stack>         dLayers;
   SafePointer<Checkerboard>  dGround;
   SafePointer<BoundsOverlay> dOverlay;
   /// Holds the layers directly, or the scroll view holding them on the stage.
   SafePointer<Stack>         dHost;
   SafePointer<ZoomStage>     dStage;
   SafePointer<ScrollView>    dScroll;
   Function<void(Sizing)>     dApplySizing;
   Sizing                     dSizing = Sizing::FIT;
};

namespace {
/// Lets @p component take whatever room its parent has left.
void growing(SafePointer<Component> component) {
   component->setLayoutParameters(component->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
}
} // namespace

RenderPane::RenderPane(String caption, SafePointer<Component> picture, Size content,
                       Function<void(Sizing)> applySizing) : mData(SafePointer<Data>::create()) {
   mData->dApplySizing = applySizing;
   mData->dCaption     = SafePointer<Label>::create(caption);
   mData->dOverlay     = SafePointer<BoundsOverlay>::create(content, Sizing::FIT);
   mData->dLayers      = SafePointer<Stack>::create();
   mData->dGround      = SafePointer<Checkerboard>::create(content, Sizing::FIT);
   mData->dLayers->addChild(SafePointer<Component>(mData->dGround));
   mData->dLayers->addChild(picture);
   mData->dLayers->addChild(SafePointer<Component>(mData->dOverlay));
   mData->dStage  = SafePointer<ZoomStage>::create(content, 1.0_sd);
   mData->dScroll = SafePointer<ScrollView>::create(SafePointer<Component>(mData->dStage));
   mData->dHost   = SafePointer<Stack>::create();
   mData->dHost->addChild(SafePointer<Component>(mData->dLayers));
   growing(SafePointer<Component>(mData->dHost));
   mData->dColumn = SafePointer<Column>::create(6.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(mData->dCaption));
   mData->dColumn->addChild(SafePointer<Component>(mData->dHost));
   mData->dApplySizing.apply(Sizing::FIT);
   setLayoutParameters(layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
}

RenderPane::RenderPane(snull) : Container(null), mData(null) {
}

RenderPane::~RenderPane() = default;

SafePointer<ScrollView> RenderPane::scrollView() const {
   return(mData->dScroll);
}

void RenderPane::setSizing(Sizing value) {
   const sbool wasZoomed = mData->dSizing == Sizing::ZOOM;
   const sbool zoomed    = value == Sizing::ZOOM;

   if (zoomed != wasZoomed) {
      // The layers have one parent at a time: off the one they leave first.
      mData->dHost->clearChildren();
      if (zoomed) {
         mData->dStage->setContent(SafePointer<Component>(mData->dLayers));
         mData->dHost->addChild(SafePointer<Component>(mData->dScroll));
      } else {
         mData->dStage->releaseContent();
         mData->dHost->addChild(SafePointer<Component>(mData->dLayers));
      }
   }
   mData->dSizing = value;
   mData->dApplySizing.apply(value);
   mData->dGround->setSizing(value);
   mData->dOverlay->setSizing(value);
}

void RenderPane::setZoom(sdouble value) {
   mData->dStage->setZoom(value);
}

void RenderPane::setContentSize(Size value) {
   mData->dStage->setContentSize(value);
   mData->dGround->setContentSize(value);
   mData->dOverlay->setContentSize(value);
}

void RenderPane::setCaption(String value) {
   mData->dCaption->setText(value);
}

void RenderPane::setShowBounds(sbool value) {
   mData->dOverlay->setShowing(value);
}

sbool RenderPane::isNull() const {
   return(!mData || Container::isNull());
}

Size RenderPane::onMeasure(Constraints constraints) {
   attach();
   const Size wanted = mData->dColumn->measure(constraints);

   // No width of its own: in a row it takes an equal share with its neighbour.
   return(constraints.constrain(Size(0.0_sd, wanted.height())));
}

void RenderPane::onArrange(Rectangle localBounds) {
   attach();
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void RenderPane::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}
} // namespace com::example::svgplayground
