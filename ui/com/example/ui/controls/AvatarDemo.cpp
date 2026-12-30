// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: avatars -- a person's picture, or their initials on a colour of their own, or a silhouette.
//
// Each name keeps its colour wherever its avatar appears. The row shows the three shapes and three sizes, a
// picture drawn a pixel at a time (so the example needs no file), and an avatar with no name at all.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::controls {

/** @brief Avatars -- a person's picture, or their initials on a colour of their own, or a silhouette. */
class AvatarDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Column> content = SafePointer<Column>::create(14.0_sd);
      SafePointer<Row>    names   = SafePointer<Row>::create(10.0_sd);
      const Array<String> people  = Array<String>::of("Ada Lovelace"_s, "Grace Hopper"_s, "Alan Turing"_s,
                                                      "Katherine Johnson"_s, "Edsger Dijkstra"_s);

      for (sint i = 0_si; i < people.length(); ++i) {
         names->addChild(SafePointer<Avatar>::create(people[i]));
      }
      content->addChild(SafePointer<Label>::create("Initials, each name on its own colour:"_s));
      content->addChild(names);

      SafePointer<Row>    shapes  = SafePointer<Row>::create(10.0_sd);
      SafePointer<Avatar> round   = SafePointer<Avatar>::create("Mary Somerville"_s);
      SafePointer<Avatar> rounded = SafePointer<Avatar>::create("Mary Somerville"_s);
      SafePointer<Avatar> square  = SafePointer<Avatar>::create("Mary Somerville"_s);
      SafePointer<Avatar> photo   = SafePointer<Avatar>::create("Emmy Noether"_s);
      SafePointer<Avatar> nobody  = SafePointer<Avatar>::create();

      rounded->setShape(Avatar::Shape::ROUNDED);
      square->setShape(Avatar::Shape::SQUARE);
      photo->setImage(portrait());
      photo->setSize(56.0_sd);
      nobody->setSize(24.0_sd);
      shapes->addChild(round);
      shapes->addChild(rounded);
      shapes->addChild(square);
      shapes->addChild(photo);
      shapes->addChild(nobody);
      content->addChild(SafePointer<Label>::create("Shapes, a picture, and no name at all:"_s));
      content->addChild(shapes);
      content->setLayoutParameters(LayoutParameters().withMargin(Insets(16.0_sd)));
      // The window fills itself with its content edge to edge: a column around it honours the margin.
      SafePointer<Column> page = SafePointer<Column>::create();

      page->addChild(content);
      Window::builder().title("Avatars"_s).bounds(Rectangle(100.0_sd, 100.0_sd, 420.0_sd, 240.0_sd))
      .content(page).build().show();
   }

private:
   /** @brief A small picture: a warm gradient, standing in for a photograph. */
   static Image portrait() {
      const sint           side = 64_si;
      DynamicArray<subyte> pixels(side * side * 4_si);

      for (sint y = 0_si; y < side; ++y) {
         for (sint x = 0_si; x < side; ++x) {
            pixels.add(static_cast<subyte>(200_si + x / 2_si));
            pixels.add(static_cast<subyte>(120_si + y));
            pixels.add(static_cast<subyte>(80_si));
            pixels.add(255_sub);
         }
      }
      return(Image(Bitmap(side, side, Bitmap::PixelFormat::RGBA8, pixels.releaseAsArray())));
   }
};
} // namespace com::example::ui::controls

SRISHTI_UI_MAIN(com::example::ui::controls::AvatarDemo)
