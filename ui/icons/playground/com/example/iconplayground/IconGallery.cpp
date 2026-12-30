// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/IconGallery.hpp"

#include "com/example/iconplayground/IconLibrary.hpp"
#include "com/example/iconplayground/IconTile.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/layout/WrapLayout.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::layout;

struct IconGallery::Data {
   SafePointer<Column>                    dColumn;
   /// Each section's heading and its tiles, in the order they are shown.
   DynamicArray<SafePointer<Label> >      dHeadings;
   DynamicArray<SafePointer<WrapLayout> > dWraps;
   /// Every tile, and which section it is in.
   DynamicArray<SafePointer<IconTile> >   dTiles;
   DynamicArray<sint>                     dSectionOf;
   SafePointer<Label>                     dNoMatch;
   Function<void(String)>                 dChosen;
   String                                 dSelected;
   String                                 dFilter = String::EMPTY;
   sdouble                                dSize   = 24.0_sd;
};

namespace {
/// The space between tiles, across and down.
const sdouble TILE_GAP = 12.0_sd;
} // namespace

IconGallery::IconGallery(sdouble size, Function<void(String)> chosen) : mData(SafePointer<Data>::create()) {
   chosen.requireNonNull("chosen");
   mData->dChosen  = chosen;
   mData->dSize    = size;
   mData->dColumn  = SafePointer<Column>::create(12.0_sd);
   mData->dNoMatch = SafePointer<Label>::create("No icon's name matches the filter"_s);
   mData->dNoMatch->setSecondary(true);
   build(mData);
}

IconGallery::IconGallery(snull) : Container(null), mData(null) {
}

IconGallery::~IconGallery() = default;

void IconGallery::select(const String& name) {
   mData->dSelected = name;
   for (sint i = 0_si; i < mData->dTiles.size(); ++i) {
      mData->dTiles[i]->setSelected(mData->dTiles[i]->iconName().equals(name));
   }
}

String IconGallery::selected() const {
   return(mData->dSelected);
}

void IconGallery::setIconSize(sdouble size) {
   mData->dSize = size;
   for (sint i = 0_si; i < mData->dTiles.size(); ++i) {
      mData->dTiles[i]->setIconSize(size);
   }
   invalidateMeasure();
}

void IconGallery::setFilter(const String& filter) {
   filter.requireNonNull("filter");
   mData->dFilter = filter.trim();
   applyFilter(mData);
   invalidateMeasure();
}

sint IconGallery::matchCount() const {
   sint count = 0_si;

   for (sint i = 0_si; i < mData->dTiles.size(); ++i) {
      count += mData->dTiles[i]->isVisible() ? 1_si : 0_si;
   }
   return(count);
}

sint IconGallery::iconCount() const {
   return(mData->dTiles.size());
}

void IconGallery::reload() {
   build(mData);
   invalidateMeasure();
}

sbool IconGallery::isNull() const {
   return(!mData || Container::isNull());
}

Size IconGallery::onMeasure(Constraints constraints) {
   attach();
   return(mData->dColumn->measure(constraints));
}

void IconGallery::onArrange(Rectangle localBounds) {
   attach();
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void IconGallery::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}

void IconGallery::build(SafePointer<Data> data) {
   data->dColumn->clearChildren();
   data->dHeadings.clear();
   data->dWraps.clear();
   data->dTiles.clear();
   data->dSectionOf.clear();
   addSection(data, "Registered by the application"_s, IconLibrary::applicationNames());
   addSection(data, "Built into the toolkit"_s, IconLibrary::builtInNames());
   data->dColumn->addChild(SafePointer<Component>(data->dNoMatch));
   applyFilter(data);
   for (sint i = 0_si; i < data->dTiles.size(); ++i) {
      data->dTiles[i]->setSelected(!data->dSelected.isNull() && data->dTiles[i]->iconName().equals(data->dSelected));
   }
}

void IconGallery::addSection(SafePointer<Data> data, const String& heading, const Array<String>& names) {
   const WeakPointer<Data> weak(data);
   const sint              section = data->dHeadings.size();
   SafePointer<Label>      title   = SafePointer<Label>::create(heading);
   SafePointer<WrapLayout> tiles   = SafePointer<WrapLayout>::create(TILE_GAP, TILE_GAP);

   title->setHeading(true);
   for (sint i = 0_si; i < names.length(); ++i) {
      const String name = names[i];
      // The tile tells the gallery's listener which icon it stands for.
      Function<void()> chosen([weak, name]() {
                              if (SafePointer<Data> held = weak.lock()) {
                                 held->dChosen.apply(name);
                              }
            });
      SafePointer<IconTile> tile = SafePointer<IconTile>::create(name, data->dSize, chosen);

      data->dTiles.add(tile);
      data->dSectionOf.add(section);
      tiles->addChild(SafePointer<Component>(tile));
   }
   data->dHeadings.add(title);
   data->dWraps.add(tiles);
   data->dColumn->addChild(SafePointer<Component>(title));
   data->dColumn->addChild(SafePointer<Component>(tiles));
}

void IconGallery::applyFilter(SafePointer<Data> data) {
   DynamicArray<sint> shown(data->dHeadings.size());

   for (sint i = 0_si; i < data->dHeadings.size(); ++i) {
      shown.add(0_si);
   }
   // Case aside, a tile shows when its name holds the filter; the registry is only read.
   for (sint i = 0_si; i < data->dTiles.size(); ++i) {
      const sbool match = data->dTiles[i]->iconName().containsIgnoreCase(data->dFilter);

      data->dTiles[i]->setVisible(match);
      if (match) {
         shown[data->dSectionOf[i]] = shown[data->dSectionOf[i]] + 1_si;
      }
   }
   sint total = 0_si;

   // A section none of whose icons match is not shown at all, heading included.
   for (sint i = 0_si; i < data->dHeadings.size(); ++i) {
      data->dHeadings[i]->setVisible(shown[i] > 0_si);
      data->dWraps[i]->setVisible(shown[i] > 0_si);
      total += shown[i];
   }
   data->dNoMatch->setVisible(total == 0_si);
}
} // namespace com::example::iconplayground
