// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti image barcodes: write a QR code, a Code 128 and an EAN-13 to PNG files, then find and read each back.
#include "com/srishticpp/image/ImageFormat.hpp"
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/image/ImageRotation.hpp"
#include "com/srishticpp/image/barcode/BarcodeEncoder.hpp"
#include "com/srishticpp/image/barcode/BarcodeReader.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::image;
using namespace com::srishticpp::image::barcode;
using com::srishticpp::io::File;

namespace com::example::image::barcode {

/// Encodes three kinds of barcode, saves them, and reads them back -- one turned upside down, as a camera might see it.
class BarcodeDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A QR code takes any text; HIGH correction survives a third of the symbol damaged.
      const BarcodeMatrix qr     = BarcodeEncoder::qrCode(u8"https://example.com/తెలుగు"_s, QrErrorCorrection::HIGH);
      const BarcodeMatrix ticket = BarcodeEncoder::code128("TKT-000193"_s);
      // Twelve digits: the thirteenth, the check digit, is added.
      const BarcodeMatrix product = BarcodeEncoder::ean13("400638133393"_s);

      System::out.println(String::format("QR code: {} x {} modules"_s, qr.width(), qr.height()));
      roundTrip(qr.toImage(6_si), true);
      roundTrip(ticket.toImage(3_si), false);
      roundTrip(product.toImage(3_si), false);
   }

private:
   /** Writes @p image to a PNG file, reads the file back -- upside down when @p turn -- and reads its barcode. */
   static void roundTrip(const Image& image, sbool turn) {
      const File file = File::createTempFile("srishti-barcode"_s, ".png"_s);

      ImageIO::write(image, file, ImageFormat::Png);
      const Image read = ImageIO::read(file);

      (void)file.deleteFile();
      const Optional<BarcodeResult> found = BarcodeReader::read(turn ? read.rotate(ImageRotation::Clockwise180) : read);

      if (!found.isPresent()) {
         System::out.println("No barcode found."_s);
         return;
      }
      const BarcodeResult code = found.get();

      System::out.println(String::format("Read \"{}\" with its first corner at ({}, {})"_s, code.text(),
                                         code.pointX(0_si), code.pointY(0_si)));
   }
};
} // namespace com::example::image::barcode

SRISHTI_MAIN(com::example::image::barcode::BarcodeDemo)
