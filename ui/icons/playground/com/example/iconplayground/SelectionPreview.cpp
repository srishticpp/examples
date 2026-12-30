// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/SelectionPreview.hpp"

#include "com/example/iconplayground/IconLibrary.hpp"
#include "com/example/iconplayground/IconSizes.hpp"
#include "com/example/iconplayground/IconSwatch.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/control/Label.hpp"
#include "com/srishticpp/ui/icon/Icon.hpp"
#include "com/srishticpp/ui/icon/IconRegistry.hpp"
#include "com/srishticpp/ui/layout/Column.hpp"
#include "com/srishticpp/ui/layout/LayoutParameters.hpp"
#include "com/srishticpp/ui/layout/Row.hpp"
#include "com/srishticpp/ui/layout/WrapLayout.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::theme;
using Alignment = com::srishticpp::ui::layout::LayoutParameters::Alignment;

struct SelectionPreview::Data {
   SafePointer<Column>                    dColumn;
   SafePointer<IconSwatch>                dLarge;
   SafePointer<Label>                     dName;
   SafePointer<Label>                     dSize;
   SafePointer<Label>                     dRegistered;
   SafePointer<Label>                     dResolved;
   DynamicArray<SafePointer<IconSwatch> > dLadder;
   DynamicArray<SafePointer<Label> >      dLadderSizes;
};

namespace {
/// The preview's own size: large enough to see a glyph's construction,
/// whatever size the gallery draws at.
const sdouble PREVIEW_SIZE = 64.0_sd;
/// The framed panel the preview sits on.
const sdouble PREVIEW_ROOM = 104.0_sd;
/// Each step of the ladder is this tall, so the icons share one row of centres.
const sdouble LADDER_ROOM = 64.0_sd;

SafePointer<Label> secondary(const String& text) {
   SafePointer<Label> label = SafePointer<Label>::create(text);

   label->setSecondary(true);
   return(label);
}

/// What the registry draws for @p name now, under the theme in force.
String resolved(const String& name) {
   const Icon   icon  = IconRegistry::resolve(name);
   const String theme = ThemeManager::theme().name();

   if (icon.isSvg()) {
      return(String::format("Now an SVG document ({} theme)"_s, theme));
   }
   if (icon.isStandard()) {
      return(String::format("Now a standard glyph ({} theme)"_s, theme));
   }
   if (icon.isImage()) {
      return(String::format("Now an image ({} theme)"_s, theme));
   }
   return("Now nothing: drawn as an empty box"_s);
}
} // namespace

SelectionPreview::SelectionPreview() : mData(SafePointer<Data>::create()) {
   mData->dLarge      = SafePointer<IconSwatch>::create("srishti.add"_s, PREVIEW_SIZE);
   mData->dName       = SafePointer<Label>::create(String::EMPTY);
   mData->dSize       = secondary(String::EMPTY);
   mData->dRegistered = secondary(String::EMPTY);
   mData->dResolved   = secondary(String::EMPTY);
   mData->dName->setHeading(true);
   mData->dLarge->setLeastRoom(PREVIEW_ROOM);
   mData->dLarge->setFramed(true);

   SafePointer<Column> facts = SafePointer<Column>::create(4.0_sd);

   facts->addChild(SafePointer<Component>(mData->dName));
   facts->addChild(SafePointer<Component>(mData->dSize));
   facts->addChild(SafePointer<Component>(mData->dRegistered));
   facts->addChild(SafePointer<Component>(mData->dResolved));
   facts->setLayoutParameters(facts->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
   SafePointer<Row> top = SafePointer<Row>::create(20.0_sd);

   top->addChild(SafePointer<Component>(mData->dLarge));
   top->addChild(SafePointer<Component>(facts));

   // The same icon at every size, each over its size in pixels.
   // Wrapped, so a narrow window takes the larger sizes onto a second row.
   SafePointer<WrapLayout> ladder = SafePointer<WrapLayout>::create(22.0_sd, 12.0_sd);
   const Array<sdouble>    sizes  = IconSizes::all();
   const Array<String>     labels = IconSizes::labels();

   for (sint i = 0_si; i < sizes.length(); ++i) {
      SafePointer<IconSwatch> swatch = SafePointer<IconSwatch>::create("srishti.add"_s, sizes[i]);
      SafePointer<Column>     step   = SafePointer<Column>::create(6.0_sd);

      // Each on a 64-pixel band, so the icons share one baseline of centres.
      swatch->setLeastRoom(LADDER_ROOM);
      step->addChild(SafePointer<Component>(swatch));
      SafePointer<Label> size = secondary(labels[i]);

      // Under the icon's centre, as the swatch centres the icon in its room.
      size->setLayoutParameters(size->layoutParameters().withAlignment(Alignment::CENTER, Alignment::START));
      step->addChild(SafePointer<Component>(size));
      mData->dLadderSizes.add(size);
      ladder->addChild(SafePointer<Component>(step));
      mData->dLadder.add(swatch);
   }
   mData->dColumn = SafePointer<Column>::create(16.0_sd);
   mData->dColumn->addChild(SafePointer<Component>(top));
   mData->dColumn->addChild(SafePointer<Component>(secondary("At every size"_s)));
   mData->dColumn->addChild(SafePointer<Component>(ladder));
}

SelectionPreview::SelectionPreview(snull) : Container(null), mData(null) {
}

SelectionPreview::~SelectionPreview() = default;

void SelectionPreview::show(const String& name, sdouble size) {
   mData->dLarge->setIconName(name);
   mData->dName->setText(name);
   mData->dSize->setText(String::format("{:.0f} px here, {:.0f} px in the gallery"_s, PREVIEW_SIZE, size));
   // Resolved first: the preview draws the icon, which reads a resource not
   // read yet, so the registration is described as it stands once drawn.
   mData->dResolved->setText(resolved(name));
   mData->dRegistered->setText(IconLibrary::registration(name));
   const Array<sdouble> sizes = IconSizes::all();

   for (sint i = 0_si; i < mData->dLadder.size(); ++i) {
      mData->dLadder[i]->setIconName(name);
      // The gallery's size stands out among the others.
      mData->dLadderSizes[i]->setSecondary(sizes[i] != size);
   }
   invalidateMeasure();
}

sbool SelectionPreview::isNull() const {
   return(!mData || Container::isNull());
}

Size SelectionPreview::onMeasure(Constraints constraints) {
   attach();
   return(mData->dColumn->measure(constraints));
}

void SelectionPreview::onArrange(Rectangle localBounds) {
   attach();
   mData->dColumn->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void SelectionPreview::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(SafePointer<Component>(mData->dColumn));
   }
}
} // namespace com::example::iconplayground
