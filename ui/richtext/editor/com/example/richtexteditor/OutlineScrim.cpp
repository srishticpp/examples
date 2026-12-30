/*
 * The document dimmed under the Rich Text Editor's open outline drawer.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/richtexteditor/OutlineScrim.hpp"

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::geometry;

struct OutlineScrim::Data {
   Function<void()> dClose;
};

OutlineScrim::OutlineScrim(Function<void()> close) : Component(), mData(SafePointer<Data>::create()) {
   mData->dClose = close;
}

OutlineScrim::~OutlineScrim() = default;

void OutlineScrim::onPaint(Canvas& canvas) {
   canvas.fillRectangle(Rectangle(0.0_sd, 0.0_sd, bounds().width(), bounds().height()),
                        Paint(Color::black().withAlpha(0.32_sd)));
}

void OutlineScrim::onEvent(SafePointer<Event> event) {
   // Pressed and let go on the document: nothing under the drawer takes the touch.
   if (event->type() == EventType::POINTER_DOWN || event->type() == EventType::POINTER_UP) {
      if (event->type() == EventType::POINTER_UP) {
         mData->dClose.apply();
      }
      event->consume();
      return;
   }
   Component::onEvent(event);
}
} // namespace com::example::richtexteditor
