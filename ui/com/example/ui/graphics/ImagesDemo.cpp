// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: images, and the four ways one fits the room it is given.
//
// An Image is pixels; an ImageView is where they go. The scale mode is the
// whole of the difference between a photograph that is letterboxed, one that
// is cropped, and one that is squashed -- so all four are here side by side,
// over the same picture, at a size that shows what each one did.
//
// The picture itself is built in code rather than loaded from a file, so the
// example runs anywhere: Image::decode() is what an application uses for the
// PNG or JPEG it actually has.
#include "com/example/ui/graphics/Painted.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::graphics {

/** @brief Shows one picture in each ImageView scale mode, and drawn straight onto a canvas. */
class ImagesDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Images"_s);

      shell->setSubtitle("One picture, and the four ways it fits a box"_s);

      const Image         image = picture();
      SafePointer<Column> body  = SafePointer<Column>::create(12.0_sd);

      body->setLayoutParameters(body->layoutParameters().withMargin(Insets(16.0_sd)));
      body->addChild(SafePointer<Component>(note(
                                               "The picture is 160 by 90; every box below is taller and narrower than "
                                               "that, which is where the modes differ."_s)));

      SafePointer<Row> row = SafePointer<Row>::create(12.0_sd);

      row->setLayoutParameters(row->layoutParameters().withGrow(1.0_sd));
      row->addChild(mode("NONE"_s, image, ImageView::ScaleMode::NONE,
                         "Its own size, centred"_s));
      row->addChild(mode("FIT"_s, image, ImageView::ScaleMode::FIT,
                         "All of it, letterboxed"_s));
      row->addChild(mode("FILL"_s, image, ImageView::ScaleMode::FILL,
                         "All of the box, cropped"_s));
      row->addChild(mode("STRETCH"_s, image, ImageView::ScaleMode::STRETCH,
                         "All of both, squashed"_s));
      body->addChild(SafePointer<Component>(row));
      body->addChild(SafePointer<Component>(note(
                                               "Drawn straight onto a canvas, at a third, two thirds and full "
                                               "opacity:"_s)));
      body->addChild(SafePointer<Component>(SafePointer<Painted>::create(image)));
      shell->setContent(SafePointer<Component>(body));
      shell->setStatusText("Image::decode() is what loads the PNG or JPEG an "
                           "application actually has"_s);
      shell->setCentredBounds(900.0_sd, 620.0_sd);
      shell->open();
   }

private:
   /** @brief A wide picture: rings over a gradient, so cropping is visible. */
   static Image picture() {
      const sint           width  = 160_si;
      const sint           height = 90_si;
      DynamicArray<subyte> pixelsBuffer(width * height * 4_si);

      for (sint y = 0_si; y < height; ++y) {
         for (sint x = 0_si; x < width; ++x) {
            const sdouble across = static_cast<sdouble>(x) / static_cast<sdouble>(width);
            const sdouble down   = static_cast<sdouble>(y) / static_cast<sdouble>(height);
            const sdouble dx     = static_cast<sdouble>(x) - static_cast<sdouble>(width) / 2.0_sd;
            const sdouble dy     = static_cast<sdouble>(y) - static_cast<sdouble>(height) / 2.0_sd;
            const sdouble ring   = Math::sqrt(dx * dx + dy * dy) / 8.0_sd;
            const sdouble band   = ring - Math::floor(ring) < 0.5_sd ? 1.0_sd : 0.72_sd;

            pixelsBuffer.add(static_cast<subyte>(255.0_sd * across * band));
            pixelsBuffer.add(static_cast<subyte>(255.0_sd * (0.35_sd + 0.4_sd * down) * band));
            pixelsBuffer.add(static_cast<subyte>(255.0_sd * (1.0_sd - across) * band));
            pixelsBuffer.add(255_sub);
         }
      }
      return(Image(Bitmap(width, height, Bitmap::PixelFormat::RGBA8, pixelsBuffer.releaseAsArray())));
   }

   static SafePointer<Label> note(const String& text) {
      SafePointer<Label> label = SafePointer<Label>::create(text);

      label->setSecondary(true);
      return(label);
   }

   /** @brief One captioned view of the picture in one mode, in a tall narrow box. */
   static SafePointer<Component> mode(const String& caption, Image image, ImageView::ScaleMode scale,
                                      const String& says) {
      SafePointer<Column>    column = SafePointer<Column>::create(6.0_sd);
      SafePointer<ImageView> view   = SafePointer<ImageView>::create(image);
      SafePointer<Label>     title  = SafePointer<Label>::create(caption);

      title->setHeading(true);
      view->setScaleMode(scale);
      // A box that is neither the picture's shape nor square: what each mode does
      // only shows where the room and the picture disagree.
      view->setLayoutParameters(view->layoutParameters().withGrow(1.0_sd));
      column->addChild(SafePointer<Component>(title));
      column->addChild(SafePointer<Component>(view));
      column->addChild(SafePointer<Component>(note(says)));
      column->setLayoutParameters(column->layoutParameters().withGrow(1.0_sd));
      return(SafePointer<Component>(column));
   }
};
} // namespace com::example::ui::graphics

SRISHTI_UI_MAIN(com::example::ui::graphics::ImagesDemo)
