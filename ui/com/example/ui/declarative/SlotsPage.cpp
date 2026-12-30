// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: SlotsPage.cpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The declarative playground's slots and images page: document, resources, registrations, window.
 */

#include "com/example/ui/declarative/SlotsPage.hpp"
#include "com/example/ui/declarative/DocumentsPage.hpp"
#include "com/example/ui/declarative/SlotsController.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageFormat.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/PixelFormat.hpp"
#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/control/SrishtiWindow.hpp"

namespace com::example::ui::declarative {
using com::srishticpp::image::Image;
using com::srishticpp::image::ImageFormat;
using com::srishticpp::image::ImageIO;
using com::srishticpp::image::PixelFormat;
using com::srishticpp::io::ByteArrayInputStream;
using com::srishticpp::ui::Application;
using com::srishticpp::ui::control::SrishtiWindow;

namespace {
/// The page's pictures, drawn pixel by pixel and encoded as PNG. A static-only class.
class Pictures final {
public:
   Pictures() = delete;

   /// A 96 by 64 badge: a blue-to-teal ground with a white disc, wider than tall so the scale modes differ.
   static Array<subyte> badge() {
      const sint           width  = 96_si;
      const sint           height = 64_si;
      DynamicArray<subyte> pixels(width * height * 4_si);

      for (sint y = 0_si; y < height; ++y) {
         for (sint x = 0_si; x < width; ++x) {
            const sdouble dx   = static_cast<sdouble>(x) - 48.0_sd;
            const sdouble dy   = static_cast<sdouble>(y) - 32.0_sd;
            const sbool   disc = dx * dx + dy * dy < 18.0_sd * 18.0_sd;

            pixels.add(disc ? 255_sub : static_cast<subyte>(30_si + x));
            pixels.add(disc ? 255_sub : static_cast<subyte>(110_si + y));
            pixels.add(disc ? 255_sub : 200_sub);
            pixels.add(255_sub);
         }
      }
      return(ImageIO::encode(Image::of(width, height, PixelFormat::RGBA8, pixels.releaseAsArray()), ImageFormat::Png));
   }

   /// A 16 by 16 cursor: a dark cross on a clear ground, its hot spot at the centre.
   static Array<subyte> pointer() {
      DynamicArray<subyte> pixels(16_si * 16_si * 4_si);

      for (sint y = 0_si; y < 16_si; ++y) {
         for (sint x = 0_si; x < 16_si; ++x) {
            const sbool ink = x == 7_si || x == 8_si || y == 7_si || y == 8_si;

            pixels.add(20_sub);
            pixels.add(20_sub);
            pixels.add(20_sub);
            pixels.add(ink ? 255_sub : 0_sub);
         }
      }
      return(ImageIO::encode(Image::of(16_si, 16_si, PixelFormat::RGBA8, pixels.releaseAsArray()), ImageFormat::Png));
   }
};
} // namespace

void SlotsPage::prepareApplication() {
   static const sbool registered = []() {
                                      Application::setId("com.example.declarativeplayground"_s);
                                      return(true);
                                   }();

   (void)registered;
}

Size SlotsPage::openingSize() {
   return(Size(1280.0_sd, 700.0_sd));
}

void SlotsPage::open(const LoadedUi& loaded) {
   SafePointer<SrishtiWindow> shell = loaded.root<SafePointer<SrishtiWindow> >();
   const Size opening = openingSize();

   shell->setCentredBounds(opening.width(), opening.height());
   loaded.show();
}

Array<subyte> SlotsPage::resource(const String& name) {
   if (name.equals("art/badge.png"_s)) {
      return(Pictures::badge());
   }
   if (name.equals("art/pointer.png"_s)) {
      return(Pictures::pointer());
   }
   if (name.equals("docs/sample.pdf"_s)) {
      return(DocumentsPage::resource(name));
   }
   return(Array<subyte>(null));
}

MarkupLoadOptions SlotsPage::options() {
   return(MarkupLoadOptions().withOpener(MarkupLoadOptions::Opener([](String name) {
         const Array<subyte> bytes = resource(name);

         if (bytes.isNull()) {
            return (SafePointer<InputStream>(null));
         }
         return (SafePointer<InputStream>(SafePointer<ByteArrayInputStream>::create(bytes)));
      })));
}

String SlotsPage::document() {
   return(
      "<SrishtiWindow xmlns=\"https://srishticpp.com/ui/markup/1\"\n"
      "               xmlns:s=\"https://srishticpp.com/ui/markup/1/directive\"\n"
      "               xmlns:app=\"cpp:com::example::ui::declarative\" s:controller=\"app:SlotsController\"\n"
      "               title=\"Declarative playground\" subtitle=\"Slots, images and the PDF editor\"\n"
      "               onWindowCloseRequest=\"#closing\">\n"
      "   <Column>\n"
      "   <Column spacing=\"8\" Column.margin=\"12 16\" Column.grow=\"1\">\n"
      "      <Row spacing=\"8\">\n"
      "         <Button text=\"Right to left\" onAction=\"#toggleDirection\"/>\n"
      "         <Button text=\"Next theme\" onAction=\"#nextTheme\"/>\n"
      "         <Button text=\"Style sheet\" onAction=\"#toggleStyleSheet\"/>\n"
      "         <Button text=\"Disable matrix\" onAction=\"#toggleEnabled\"/>\n"
      "         <Button text=\"Reduced motion\" onAction=\"#toggleReducedMotion\"/>\n"
      "         <Button text=\"Reset\" primary=\"true\" onAction=\"#reset\"/>\n"
      "      </Row>\n"
      "      <Column s:id=\"matrix\" Column.grow=\"1\">\n"
      "      <Row spacing=\"12\" Column.grow=\"1\">\n"
      "      <Column spacing=\"8\" Row.grow=\"3\">\n"
      "         <Label text=\"ImageView: @image/art/badge.png in each scale mode\" heading=\"true\"/>\n"
      "         <Row spacing=\"8\">\n"
      "            <ImageView s:id=\"fit\" image=\"@image/art/badge.png\" scaleMode=\"FIT\" accessibleName=\"Fit\"\n"
      "                       onPointerClick=\"#imageClicked\" Row.grow=\"1\"/>\n"
      "            <ImageView s:id=\"fill\" image=\"@image/art/badge.png\" scaleMode=\"FILL\" accessibleName=\"Fill\"\n"
      "                       Row.grow=\"1\"/>\n"
      "            <ImageView s:id=\"none\" image=\"@image/art/badge.png\" scaleMode=\"NONE\" accessibleName=\"None\"\n"
      "                       Row.grow=\"1\"/>\n"
      "            <ImageView s:id=\"faded\" image=\"@image/art/badge.png\" scaleMode=\"STRETCH\" opacity=\"0.4\"\n"
      "                       accessibleName=\"Stretched, faded\" Row.grow=\"1\"/>\n"
      "            <ImageView s:id=\"off\" image=\"@image/art/badge.png\" scaleMode=\"FIT\" enabled=\"false\"\n"
      "                       accessibleName=\"Disabled\" Row.grow=\"1\"/>\n"
      "         </Row>\n"
      "         <Label text=\"Effect: every factory, in a button's effect slot\" heading=\"true\"/>\n"
      "         <Row spacing=\"10\">\n"
      "            <Button s:id=\"shadow\" text=\"Drop shadow\"><Button.effect><Effect s:factory=\"ofDropShadow\"\n"
      "               offsetX=\"0\" offsetY=\"3\" blurRadius=\"6\" color=\"#0000005a\"/></Button.effect></Button>\n"
      "            <Button text=\"Blur\"><Button.effect><Effect s:factory=\"ofBlur\" radius=\"1.5\"/></Button.effect>"
      "</Button>\n"
      "            <Button text=\"Opacity\"><Button.effect><Effect s:factory=\"ofOpacity\" opacity=\"0.5\"/>"
      "</Button.effect></Button>\n"
      "            <Button text=\"Adjusted\"><Button.effect><Effect s:factory=\"ofColorAdjustment\""
      " brightness=\"0.1\"\n"
      "               contrast=\"0.2\" saturation=\"-0.5\"/></Button.effect></Button>\n"
      "            <Button text=\"Colorized\"><Button.effect><Effect s:factory=\"ofColorization\" color=\"#8e5ad6\"\n"
      "               amount=\"0.6\"/></Button.effect></Button>\n"
      "            <Button text=\"Glow\"><Button.effect><Effect s:factory=\"ofGlow\" blurRadius=\"6\" spread=\"0.3\"\n"
      "               color=\"#1e88e5\"/></Button.effect></Button>\n"
      "            <Button text=\"Inner shadow\"><Button.effect><Effect s:factory=\"ofInnerShadow\" offsetX=\"0\"\n"
      "               offsetY=\"2\" blurRadius=\"4\" spread=\"0\" color=\"#00000060\"/></Button.effect></Button>\n"
      "         </Row>\n"
      "         <Label text=\"ToggleButton: as made, selected, disabled, disabled on, styled\" heading=\"true\"/>\n"
      "         <Row spacing=\"10\">\n"
      "            <ToggleButton s:id=\"toggle\" text=\"Bold\" onAction=\"#acted\"/>\n"
      "            <ToggleButton s:id=\"toggleOn\" text=\"Italic\" selected=\"true\" onAction=\"#acted\"/>\n"
      "            <ToggleButton text=\"Bold\" enabled=\"false\"/>\n"
      "            <ToggleButton text=\"Italic\" selected=\"true\" enabled=\"false\"/>\n"
      "            <ToggleButton s:id=\"toggleStyled\" text=\"Underline\" styleClass=\"demo\" onAction=\"#acted\"/>\n"
      "         </Row>\n"
      "         <Label text=\"Tooltip and CustomCursor: hover the buttons\" heading=\"true\"/>\n"
      "         <Row spacing=\"10\">\n"
      "            <Button s:id=\"plainTip\" text=\"One line\"><Button.richTooltip><Tooltip s:factory=\"of\"\n"
      "               text=\"A tooltip of one line\"/></Button.richTooltip></Button>\n"
      "            <Button s:id=\"titledTip\" text=\"Titled\"><Button.richTooltip><Tooltip s:factory=\"titled\"\n"
      "               title=\"Save\" text=\"Writes the document to disk.\"/></Button.richTooltip></Button>\n"
      "            <Button s:id=\"cross\" text=\"Cross cursor\"><Button.customCursor><CustomCursor s:factory=\"of\"\n"
      "               image=\"@image/art/pointer.png\" hotSpot=\"8 8\"/></Button.customCursor></Button>\n"
      "         </Row>\n"
      "      </Column>\n"
      "      <Column spacing=\"4\" Row.grow=\"2\">\n"
      "         <Label text=\"PdfEditor: @data/docs/sample.pdf\" heading=\"true\"/>\n"
      "         <PdfEditor s:id=\"editor\" document=\"@data/docs/sample.pdf\" navigationVisible=\"false\"\n"
      "                    Column.grow=\"1\"/>\n"
      "      </Column>\n"
      "      </Row>\n"
      "      </Column>\n"
      "      <Label text=\"Event log\" heading=\"true\"/>\n"
      "      <Column s:id=\"log\" spacing=\"2\"/>\n"
      "   </Column>\n"
      "   </Column>\n"
      "</SrishtiWindow>\n"_s);
}

String SlotsPage::styleSheet() {
   return(
      "PdfEditor { border-color: #1e88e5; border-width: 2px; }\n"
      "ToggleButton.demo { border-radius: 12px; color: #1a73e8; }\n"
      "ToggleButton.demo:checked { background-color: #1a73e8; color: #ffffff; }\n"_s);
}
} // namespace com::example::ui::declarative
