// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/GalleryTile.hpp"

#include "com/example/svgplayground/Checkerboard.hpp"
#include "com/srishticpp/ui/control/Card.hpp"
#include "com/srishticpp/ui/event/Event.hpp"
#include "com/srishticpp/ui/event/EventType.hpp"
#include "com/srishticpp/ui/layout/Stack.hpp"
#include "com/srishticpp/ui/svg/SvgView.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::Component;
using com::srishticpp::ui::control::Card;
using com::srishticpp::ui::event::Event;
using com::srishticpp::ui::event::EventType;
using com::srishticpp::ui::layout::Stack;
using com::srishticpp::ui::svg::SvgView;

struct GalleryTile::Data {
   SafePointer<Card> dCard;
   Function<void()>  dChosen;
   sbool             dListening = false;
};

namespace {
/// Every tile is this size, so the gallery lines them up in even rows.
const sdouble TILE_WIDTH  = 236.0_sd;
const sdouble TILE_HEIGHT = 200.0_sd;
} // namespace

GalleryTile::GalleryTile(Sample sample, SvgDocument document, Function<void()> chosen)
   : mData(SafePointer<Data>::create()) {
   chosen.requireNonNull("chosen");
   mData->dChosen = chosen;
   mData->dCard   = SafePointer<Card>::create(sample.name());

   SafePointer<Stack> picture = SafePointer<Stack>::create();

   picture->addChild(SafePointer<Component>(SafePointer<Checkerboard>::create(document.size(), Sizing::FIT)));
   picture->addChild(SafePointer<Component>(SafePointer<SvgView>::create(document)));
   picture->setLayoutParameters(picture->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

   // The name is the card's title; what it exercises is the panel's to say.
   mData->dCard->body()->addChild(SafePointer<Component>(picture));
}

GalleryTile::GalleryTile(snull) : Container(null), mData(null) {
}

GalleryTile::~GalleryTile() = default;

sbool GalleryTile::isNull() const {
   return(!mData || Container::isNull());
}

Size GalleryTile::onMeasure(Constraints constraints) {
   attach();
   (void)mData->dCard->measure(Constraints(TILE_WIDTH, TILE_WIDTH, TILE_HEIGHT, TILE_HEIGHT));
   return(constraints.constrain(Size(TILE_WIDTH, TILE_HEIGHT)));
}

void GalleryTile::onArrange(Rectangle localBounds) {
   attach();
   mData->dCard->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void GalleryTile::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children, and listens, once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dCard));
   }
   if (!mData->dListening) {
      mData->dListening = true;
      Function<void()> chosen = mData->dChosen;

      // A click anywhere on the card -- picture, name or summary -- reaches here.
      (void)addEventListener(EventType::POINTER_CLICK, Function<void(SafePointer<Event>)>(
                                [chosen](SafePointer<Event>) mutable {
            chosen.apply();
         }));
   }
}
} // namespace com::example::svgplayground
