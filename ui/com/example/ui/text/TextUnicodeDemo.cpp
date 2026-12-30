// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: render multilingual text correctly.
//
// Scripts that shape, combine, or run right-to-left are laid out by the
// toolkit; the application supplies text, not glyph positions.
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;

namespace com::example::ui::text {

/** @brief One window of multilingual text the toolkit shapes and orders by itself. */
class TextUnicodeDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<Column> content = SafePointer<Column>::create(8.0_sd);

      content->addChild(SafePointer<Label>::create(u8"తెలుగు — हिन्दी — العربية"_s));
      content->addChild(SafePointer<Label>::create(u8"中文 — e\u0301 — 👩🏽‍💻 🌍"_s));
      content->addChild(SafePointer<TextArea>::create(
                           u8"Move the caret by grapheme: తెలుగు हिन्दी العربية 中文 e\u0301 👩🏽‍💻"_s));
      Window::builder().title("Unicode text and IME"_s).bounds(
         Rectangle(160.0_sd, 160.0_sd, 700.0_sd, 360.0_sd)).content(content).build().show();
   }
};
} // namespace com::example::ui::text

SRISHTI_UI_MAIN(com::example::ui::text::TextUnicodeDemo)
