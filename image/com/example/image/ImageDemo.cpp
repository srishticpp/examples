// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti image: decode an image, inspect it, transform it, and encode it back.
//
// The pixel format is part of the image's type, so a conversion is
// explicit rather than an implicit reinterpretation of the buffer.
#include "com/srishticpp/image/Color.hpp"
#include "com/srishticpp/image/Image.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/ImageInfo.hpp"
#include "com/srishticpp/image/ImageProcessor.hpp"
#include "com/srishticpp/image/PixelFormat.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::image;
using namespace com::srishticpp::lang;

namespace com::example::image {

class ImageDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Build a 64x48 RGBA gradient.
      const sint           w = 64_si;
      const sint           h = 48_si;
      DynamicArray<subyte> pxBuffer(w * h * 4_si);

      for (sint y = 0_si; y < h; ++y) {
         for (sint x = 0_si; x < w; ++x) {
            pxBuffer.add(static_cast<subyte>((x * 4_si) & 0xFF_si));
            pxBuffer.add(static_cast<subyte>((y * 5_si) & 0xFF_si));
            pxBuffer.add(128_sub);
            pxBuffer.add(255_sub);
         }
      }
      Array<subyte> px       = pxBuffer.releaseAsArray();
      Image         original = Image::of(w, h, PixelFormat::RGBA8, px);
      System::out.formatln(
         "original:   {} x {}, {} bytes"_s,
         original.width(), original.height(), original.pixels().length());

      // Encode to PNG, then decode back and confirm it round-trips.
      Array<subyte> encoded = ImageIO::encode(original, ImageFormat::Png);
      Image         decoded = ImageIO::read(encoded);
      System::out.formatln(
         "png encode: {} bytes; decode round-trips: {}"_s,
         encoded.length(), (original.equals(decoded) ? "yes"_s : "NO"_s));

      // Fluent pipeline: resize -> grayscale -> sharpen.
      Image        processed = decoded.resize(32_si, 24_si).grayscale().sharpen(1.0_sf);
      ImageInfo    info      = processed.info();
      const String format    = info.pixelFormat().isPresent() &&
                               info.pixelFormat().get() == PixelFormat::Gray8 ? "Gray8"_s : "other"_s;
      System::out.formatln("processed:  {} x {}, format={}"_s, info.width(), info.height(), format);

      // Encode the processed image and inspect it without decoding.
      Array<subyte> out       = ImageIO::encode(processed, ImageFormat::Png);
      ImageInfo     inspected = ImageIO::inspect(out);
      const String  mimeType  = inspected.mimeType().orElse("?"_s);
      System::out.formatln(
         "inspect:    {} x {}, mime={}"_s,
         inspected.width(), inspected.height(), mimeType);
      System::out.println("OK"_s);
   }
};
} // namespace com::example::image

SRISHTI_MAIN(com::example::image::ImageDemo)
