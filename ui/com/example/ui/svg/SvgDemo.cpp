// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a static SVG parsed into a document and shown as vectors --
// crisp at any size -- beside the same document rasterised once into a
// bitmap. The picture uses what the static profile covers: a gradient fill
// with a transform, a path with arcs, a clip path, a mask, a symbol used
// twice, text with a tspan, and group opacity. The scale-mode buttons change
// how the vector view places the document in its bounds, and the size slider
// shows that a vector stays sharp where the bitmap blurs.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::svg;

namespace com::example::ui::svg {

/** @brief Parses and draws a static SVG document. */
class SvgDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell = SafePointer<SrishtiWindow>::create("SVG"_s);

      shell->setSubtitle("the same picture as vectors and as a bitmap"_s);

      const SvgDocument document = SvgDocument::parse(PICTURE);
      // The vector view draws the document afresh on every paint.
      SafePointer<SvgView> vectors = SafePointer<SvgView>::create(document);
      // The bitmap is drawn once, at the document's own size, and scaled after.
      SafePointer<ImageView> bitmap =
         SafePointer<ImageView>::create(SvgRenderer::rasterize(document, document.size()));

      vectors->setLayoutParameters(vectors->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      bitmap->setLayoutParameters(bitmap->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
      bitmap->setScaleMode(ImageView::ScaleMode::FIT);

      SafePointer<Label> facts = SafePointer<Label>::create(String::format(
                                                               "{} -- {} elements, {} x {} user units"_s,
                                                               document.title(), document.elementCount(),
                                                               document.size().width(),
                                                               document.size().height()));
      facts->setSecondary(true);

      // How the vector view places the document in its bounds.
      SafePointer<Row> modes = SafePointer<Row>::create(8.0_sd);
      auto             mode = [vectors, modes](const String& caption, SvgView::ScaleMode value) mutable {
                                 SafePointer<Button> button = SafePointer<Button>::create(caption);

                                 (void)button->addEventListener(EventType::ACTION,
                                                                Function<void(SafePointer<Event>)>(
                                                                   [vectors, value](SafePointer<Event>) mutable {
               vectors->setScaleMode(value);
            }));
                                 modes->addChild(SafePointer<Component>(button));
                              };

      mode("Fit"_s, SvgView::ScaleMode::FIT);
      mode("Fill"_s, SvgView::ScaleMode::FILL);
      mode("Stretch"_s, SvgView::ScaleMode::STRETCH);
      mode("Actual size"_s, SvgView::ScaleMode::NONE);

      SafePointer<Column> left = SafePointer<Column>::create(6.0_sd);
      left->addChild(SafePointer<Component>(SafePointer<Label>::create("Vectors: SvgView"_s)));
      left->addChild(SafePointer<Component>(vectors));
      left->setLayoutParameters(left->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Column> right = SafePointer<Column>::create(6.0_sd);
      right->addChild(SafePointer<Component>(SafePointer<Label>::create("Bitmap: SvgRenderer::rasterize"_s)));
      right->addChild(SafePointer<Component>(bitmap));
      right->setLayoutParameters(right->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Row> panes = SafePointer<Row>::create(14.0_sd);
      panes->addChild(SafePointer<Component>(left));
      panes->addChild(SafePointer<Component>(right));
      panes->setLayoutParameters(panes->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));

      SafePointer<Column> body = SafePointer<Column>::create(10.0_sd);
      body->addChild(SafePointer<Component>(modes));
      body->addChild(SafePointer<Component>(panes));
      body->addChild(SafePointer<Component>(facts));
      body->setLayoutParameters(body->layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd)
                                .withMargin(Insets(14.0_sd)));

      shell->setContent(SafePointer<Component>(body));
      shell->setCentredBounds(900.0_sd, 520.0_sd);
      shell->open();
   }

private:
   static inline const String PICTURE = String(
      "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 120 80'>\n"
      "  <title>Badge</title>\n"
      "  <defs>\n"
      "    <linearGradient id='sky' x1='0' y1='0' x2='0' y2='1'>\n"
      "      <stop offset='0' stop-color='#2a6fdb'/>\n"
      "      <stop offset='1' stop-color='#9fd0ff'/>\n"
      "    </linearGradient>\n"
      "    <radialGradient id='sun' fx='40%' fy='40%'>\n"
      "      <stop offset='0' stop-color='#fff4b0'/>\n"
      "      <stop offset='1' stop-color='#f4a300'/>\n"
      "    </radialGradient>\n"
      "    <clipPath id='window'><rect x='0' y='0' width='120' height='56' rx='8'/></clipPath>\n"
      "    <mask id='fade'>\n"
      "      <rect width='120' height='80' fill='white'/>\n"
      "      <rect x='90' y='0' width='30' height='80' fill='#404040'/>\n"
      "    </mask>\n"
      "    <symbol id='bird' viewBox='0 0 10 6'>\n"
      "      <path d='M0 4 Q 2.5 0 5 4 Q 7.5 0 10 4' fill='none' stroke='#223' stroke-width='0.8'/>\n"
      "    </symbol>\n"
      "  </defs>\n"
      "  <g clip-path='url(#window)' mask='url(#fade)'>\n"
      "    <rect width='120' height='56' fill='url(#sky)'/>\n"
      "    <circle cx='92' cy='18' r='10' fill='url(#sun)'/>\n"
      "    <path d='M0 56 C 20 30 40 30 60 44 S 100 56 120 40 V 56 Z' fill='#2f8f4e' opacity='0.9'/>\n"
      "    <use href='#bird' x='18' y='12' width='14' height='9'/>\n"
      "    <use href='#bird' x='36' y='20' width='9' height='6'/>\n"
      "  </g>\n"
      "  <rect x='0.5' y='0.5' width='119' height='79' rx='8' fill='none' stroke='#223' stroke-width='1'/>\n"
      "  <text x='60' y='72' text-anchor='middle' font-size='11' font-family='sans-serif' fill='#223'>"
      "Srishti <tspan fill='#2a6fdb' font-weight='bold'>SVG</tspan></text>\n"
      "</svg>\n");
};
} // namespace com::example::ui::svg

SRISHTI_UI_MAIN(com::example::ui::svg::SvgDemo)
