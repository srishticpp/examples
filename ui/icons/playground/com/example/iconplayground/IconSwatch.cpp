// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/iconplayground/IconSwatch.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/geometry/CornerRadius.hpp"
#include "com/srishticpp/ui/geometry/Insets.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/graphics/Paint.hpp"
#include "com/srishticpp/ui/graphics/Pen.hpp"
#include "com/srishticpp/ui/icon/Icon.hpp"
#include "com/srishticpp/ui/theme/ThemeColorToken.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::iconplayground {
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::icon;
using namespace com::srishticpp::ui::theme;

IconSwatch::IconSwatch(String name, sdouble size) : mData(SafePointer<Data>::create()) {
   name.requireNonNull("name");
   mData->dName = name;
   mData->dSize = size;
}

IconSwatch::IconSwatch(snull) : Component(null), mData(null) {
}

IconSwatch::~IconSwatch() = default;

void IconSwatch::setIconName(String name) {
   name.requireNonNull("name");
   mData->dName = name;
   invalidatePaint();
}

String IconSwatch::iconName() const {
   return(mData->dName);
}

void IconSwatch::setIconSize(sdouble size) {
   mData->dSize = size;
   invalidateMeasure();
   invalidatePaint();
}

sdouble IconSwatch::iconSize() const {
   return(mData->dSize);
}

void IconSwatch::setLeastRoom(sdouble side) {
   mData->dRoom = side;
   invalidateMeasure();
}

void IconSwatch::setFramed(sbool framed) {
   mData->dFramed = framed;
   invalidatePaint();
}

sbool IconSwatch::isNull() const {
   return(!mData || Component::isNull());
}

Size IconSwatch::onMeasure(Constraints constraints) {
   const sdouble side = Math::max(mData->dSize, mData->dRoom);

   return(constraints.constrain(Size(side, side)));
}

void IconSwatch::onPaint(Canvas& canvas) {
   const Rectangle area = bounds();
   const sdouble   side = mData->dSize;
   // Centred on whole pixels, so a 16-pixel icon lands on the pixel grid as a
   // control's would rather than smeared across two rows.
   const Rectangle box(Math::floor((area.width() - side) / 2.0_sd), Math::floor((area.height() - side) / 2.0_sd),
                       side, side);

   const auto& theme = ThemeManager::theme();

   if (mData->dFramed) {
      const Rectangle panel = Rectangle(0.0_sd, 0.0_sd, area.width(), area.height()).inset(Insets(0.5_sd));

      canvas.fillRoundedRectangle(panel, CornerRadius(10.0_sd),
                                  Paint(theme.color(ThemeColorToken::CONTROL_BACKGROUND)));
      canvas.strokeRoundedRectangle(panel, CornerRadius(10.0_sd), Pen(theme.color(ThemeColorToken::BORDER), 1.0_sd));
   }
   // The toolkit's own path: resolved through the registry at this paint.
   Icon::named(mData->dName).paint(canvas, box, theme.color(ThemeColorToken::TEXT));
}
} // namespace com::example::iconplayground
