// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/IconTile.hpp"

#include "com/example/iconplayground/IconLibrary.hpp"
#include "com/example/iconplayground/IconSwatch.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/event/Event.hpp"
#include "com/srishticpp/ui/event/EventType.hpp"
#include "com/srishticpp/ui/geometry/CornerRadius.hpp"
#include "com/srishticpp/ui/geometry/Insets.hpp"
#include "com/srishticpp/ui/graphics/Paint.hpp"
#include "com/srishticpp/ui/graphics/StandardIcon.hpp"
#include "com/srishticpp/ui/icon/IconRegistration.hpp"
#include "com/srishticpp/ui/icon/IconRegistry.hpp"
#include "com/srishticpp/ui/graphics/Pen.hpp"
#include "com/srishticpp/ui/theme/ThemeColorToken.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::theme;

struct IconTile::Data {
   String                  dName;
   SafePointer<IconSwatch> dSwatch;
   SafePointer<Label>      dLabel;
   Function<void()>        dChosen;
   sbool                   dSelected  = false;
   sbool                   dHovered   = false;
   sbool                   dListening = false;
};

namespace {
/// Room above the icon, between it and its name, and below the name.
const sdouble TOP_GAP     = 14.0_sd;
const sdouble NAME_GAP    = 8.0_sd;
const sdouble BOTTOM_GAP  = 12.0_sd;
const sdouble LEAST_WIDTH = 112.0_sd;
/// Room either side of the icon, so a large one is not pressed to the edges.
const sdouble SIDE_ROOM = 56.0_sd;
/// Room either side of the name.
const sdouble NAME_ROOM = 20.0_sd;
} // namespace

void IconTile::hover(WeakPointer<Data> weak, SafePointer<Event> event, sbool hovered) {
   SafePointer<Data> data = weak.lock();

   if (data && data->dHovered != hovered) {
      data->dHovered = hovered;
      event->currentTarget()->invalidatePaint();
   }
}

IconTile::IconTile(String name, sdouble size, Function<void()> chosen) : mData(SafePointer<Data>::create()) {
   name.requireNonNull("name");
   chosen.requireNonNull("chosen");
   mData->dName   = name;
   mData->dChosen = chosen;
   mData->dSwatch = SafePointer<IconSwatch>::create(name, size);
   mData->dLabel  = SafePointer<Label>::create(IconLibrary::shortName(name));
   mData->dLabel->setSecondary(true);
}

IconTile::IconTile(snull) : Container(null), mData(null) {
}

IconTile::~IconTile() = default;

String IconTile::iconName() const {
   return(mData->dName);
}

void IconTile::setSelected(sbool selected) {
   if (mData->dSelected != selected) {
      mData->dSelected = selected;
      invalidatePaint();
   }
}

sbool IconTile::isSelected() const {
   return(mData->dSelected);
}

void IconTile::setIconSize(sdouble size) {
   mData->dSwatch->setIconSize(size);
   invalidateMeasure();
}

sbool IconTile::isNull() const {
   return(!mData || Container::isNull());
}

Size IconTile::onMeasure(Constraints constraints) {
   attach();
   const sdouble side  = mData->dSwatch->iconSize();
   const Size    label = mData->dLabel->measure(Constraints::unconstrained());

   (void)mData->dSwatch->measure(Constraints(side, side, side, side));
   // Wide enough for the icon with room around it, and for its name: a long
   // name widens its tile rather than running past its edge.
   const sdouble width = Math::max(Math::max(LEAST_WIDTH, side + SIDE_ROOM), label.width() + NAME_ROOM);

   return(constraints.constrain(Size(width, TOP_GAP + side + NAME_GAP + label.height() + BOTTOM_GAP)));
}

void IconTile::onArrange(Rectangle localBounds) {
   attach();
   const sdouble side  = mData->dSwatch->iconSize();
   const Size    label = mData->dLabel->measure(Constraints::unconstrained());
   const sdouble width = localBounds.width();

   mData->dSwatch->arrange(Rectangle(0.0_sd, TOP_GAP, width, side));
   mData->dLabel->arrange(Rectangle(Math::floor((width - label.width()) / 2.0_sd), TOP_GAP + side + NAME_GAP,
                                    Math::min(width, label.width()), label.height()));
}

void IconTile::onPaint(Canvas& canvas) {
   const Rectangle       area   = bounds();
   const Rectangle       box    = Rectangle(0.0_sd, 0.0_sd, area.width(), area.height()).inset(Insets(0.5_sd));
   const auto&           theme  = ThemeManager::theme();
   const ThemeColorToken ground = mData->dSelected ? ThemeColorToken::LIST_SELECTED_BACKGROUND :
                                  mData->dHovered ? ThemeColorToken::CONTROL_HOVER_BACKGROUND :
                                  ThemeColorToken::RAISED_SURFACE;

   canvas.fillRoundedRectangle(box, CornerRadius(8.0_sd), Paint(theme.color(ground)));
   canvas.strokeRoundedRectangle(box, CornerRadius(8.0_sd),
                                 mData->dSelected ? Pen(theme.color(ThemeColorToken::ACCENT), 2.0_sd) :
                                 Pen(theme.color(ThemeColorToken::BORDER), 1.0_sd));
   // The icon and its name, over the tile.
   Container::onPaint(canvas);
   // A resource the registry could not read draws nothing: the tile says why
   // with the toolkit's warning glyph in its corner. Read from the registry's
   // description, which loads nothing.
   if (IconRegistry::describe(mData->dName).hasFailed()) {
      IconRegistry::builtIn(StandardIcon::WARNING).paint(canvas, Rectangle(area.width() - 22.0_sd, 6.0_sd, 16.0_sd,
                                                                           16.0_sd),
                                                         theme.color(ThemeColorToken::WARNING));
   }
}

void IconTile::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children, and listens, once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dSwatch));
      addChild(SafePointer<Component>(mData->dLabel));
   }
   if (mData->dListening) {
      return;
   }
   mData->dListening = true;
   const WeakPointer<Data> weak(mData);
   Function<void()>        chosen = mData->dChosen;

   // A click anywhere on the tile -- the icon or its name -- reaches here.
   (void)addEventListener(EventType::POINTER_CLICK, Function<void(SafePointer<Event>)>(
                             [chosen](SafePointer<Event>) mutable {
         chosen.apply();
      }));
   // The tile lights under the pointer; the event names the tile to repaint.
   (void)addEventListener(EventType::POINTER_ENTER, Function<void(SafePointer<Event>)>(
                             [weak](SafePointer<Event> event) {
         hover(weak, event, true);
      }));
   (void)addEventListener(EventType::POINTER_EXIT, Function<void(SafePointer<Event>)>(
                             [weak](SafePointer<Event> event) {
         hover(weak, event, false);
      }));
}
} // namespace com::example::iconplayground
