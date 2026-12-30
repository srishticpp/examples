// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// DragChip: driving a DragSession from the chip's own pointer press, moves and release.
#include "com/example/ui/windows/DragChip.hpp"

#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::windows {

DragChip::DragChip(SafePointer<SrishtiWindow> shell) : mData(SafePointer<Data>::create()) {
   mData->dShell = shell;
}

Size DragChip::onMeasure(Constraints constraints) {
   return(constraints.constrain(Size(120.0_sd, 36.0_sd)));
}

void DragChip::onEvent(SafePointer<Event> event) {
   switch (event->type()) {
   case EventType::POINTER_DOWN: pressed(event);
      break;

   case EventType::POINTER_MOVE: moved(event);
      break;

   case EventType::POINTER_UP: released(event);
      break;

   default: Component::onEvent(event);
      break;
   }
}

void DragChip::onPaint(Canvas& canvas) {
   const theme::Theme current = theme::ThemeManager::theme();

   canvas.fillRoundedRectangle(Rectangle(0.0_sd, 0.0_sd, bounds().width(), bounds().height()), CornerRadius(18.0_sd),
                               Paint(current.color(theme::ThemeColorToken::ACCENT)));
}

Image DragChip::picture() {
   const sint           width  = 120_si;
   const sint           height = 36_si;
   const sdouble        radius = 18.0_sd;
   const Color          accent = theme::ThemeManager::theme().color(theme::ThemeColorToken::ACCENT);
   DynamicArray<subyte> pixels(width * height * 4_si);

   for (sint y = 0_si; y < height; ++y) {
      for (sint x = 0_si; x < width; ++x) {
         // How far the pixel's centre lies outside the rounded plate, edge softened over one pixel.
         const sdouble cx      = Math::max(radius, Math::min(width - radius, x + 0.5_sd));
         const sdouble cy      = Math::max(radius, Math::min(height - radius, y + 0.5_sd));
         const sdouble outside = Math::sqrt((x + 0.5_sd - cx) * (x + 0.5_sd - cx) +
                                            (y + 0.5_sd - cy) * (y + 0.5_sd - cy)) - radius;
         const sdouble coverage = Math::max(0.0_sd, Math::min(1.0_sd, 0.5_sd - outside));

         // Straight alpha: the colour stays the accent and the corners fade through alpha alone.
         pixels.add(static_cast<subyte>(Math::round(accent.blue() * 255.0_sd)));
         pixels.add(static_cast<subyte>(Math::round(accent.green() * 255.0_sd)));
         pixels.add(static_cast<subyte>(Math::round(accent.red() * 255.0_sd)));
         pixels.add(static_cast<subyte>(Math::round(coverage * 255.0_sd)));
      }
   }
   return(Image(Bitmap(width, height, Bitmap::PixelFormat::BGRA8, pixels.releaseAsArray())));
}

SafePointer<Component> DragChip::under(Point windowPoint) const {
   SafePointer<SrishtiWindow> shell = mData->dShell.lock();
   SafePointer<Component>     root  = shell ? shell->window().content() : SafePointer<Component>(null);

   return(root ? root->hitTest(root->windowToLocal(windowPoint)) : SafePointer<Component>(null));
}

void DragChip::pressed(SafePointer<Event> event) {
   PointerEvent *press = Class::tryCast<PointerEvent>(event.getPointer());

   if (press == null) {
      return;
   }
   capturePointer(press->pointerId());
   mData->dSession = DragSource::start(SafePointer<Component>::tryFromSharedObject(*this),
                                       ClipboardContent().withText("a chip"_s),
                                       Array<TransferMode>::of(TransferMode::COPY), picture(),
                                       press->position());
}

void DragChip::moved(SafePointer<Event> event) {
   PointerEvent *move = Class::tryCast<PointerEvent>(event.getPointer());

   if (move == null || mData->dSession.isNull() || !mData->dSession.isActive()) {
      return;
   }
   const Point at = localToWindow(move->position());

   (void)mData->dSession.update(under(at), at, move->screenPosition());
}

void DragChip::released(SafePointer<Event> event) {
   PointerEvent *release = Class::tryCast<PointerEvent>(event.getPointer());

   if (release == null || mData->dSession.isNull() || !mData->dSession.isActive()) {
      return;
   }
   releasePointer(release->pointerId());
   const Point                at     = localToWindow(release->position());
   const TransferMode         result = mData->dSession.drop(at, release->screenPosition());
   SafePointer<SrishtiWindow> shell  = mData->dShell.lock();

   if (shell) {
      shell->setStatusText(result == TransferMode::NONE ? "dropped nowhere"_s : "dropped: the box took a copy"_s);
   }
}
} // namespace com::example::ui::windows
