// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * KeyboardLayouts.cpp
 * The on-screen keyboard's languages as VirtualKeyboardLayout definitions.
 */
#include "com/example/ui/controls/KeyboardLayouts.hpp"

#include "com/srishticpp/ui/control/PinyinConverter.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::PinyinConverter;

namespace com::example::ui::controls {
/* The row every page ends with: symbols, next layout, emoji, space, the caret keys and enter. */
String KeyboardLayouts::bottomRow() {
   return("row = [symbols:1.5] [next] [emoji] [space:4.5] [left] [right] [enter:1.5]\n"_s);
}

/* The accents a phone's Latin keyboards offer on a held letter. */
String KeyboardLayouts::latinHolds() {
   return(u8"hold = a à á â ä æ ã å ā\n"
          u8"hold = c ç ć č\n"
          u8"hold = e è é ê ë ē ė ę\n"
          u8"hold = i î ï í ī į ì\n"
          u8"hold = l ł\n"
          u8"hold = n ñ ń\n"
          u8"hold = o ô ö ò ó œ ø ō õ\n"
          u8"hold = s ß ś š\n"
          u8"hold = u û ü ù ú ū\n"
          u8"hold = y ÿ\n"
          u8"hold = z ž ź ż\n"_s);
}

String KeyboardLayouts::german() {
   return(u8"name = Deutsch\n"
          u8"language = de-DE\n"
          u8"row = q/Q w/W e/E r/R t/T z/Z u/U i/I o/O p/P ü/Ü\n"
          u8"row = a/A s/S d/D f/F g/G h/H j/J k/K l/L ö/Ö ä/Ä\n"
          u8"row = [shift:1.5] y/Y x/X c/C v/V b/B n/N m/M [backspace:1.5]\n"_s + bottomRow() + latinHolds());
}

String KeyboardLayouts::french() {
   return(u8"name = Français\n"
          u8"language = fr-FR\n"
          u8"row = a/A z/Z e/E r/R t/T y/Y u/U i/I o/O p/P\n"
          u8"row = q/Q s/S d/D f/F g/G h/H j/J k/K l/L m/M\n"
          u8"row = [shift:1.5] w/W x/X c/C v/V b/B n/N ' [backspace:1.5]\n"_s + bottomRow() + latinHolds());
}

String KeyboardLayouts::russian() {
   return(u8"name = Русский\n"
          u8"language = ru-RU\n"
          u8"row = й/Й ц/Ц у/У к/К е/Е н/Н г/Г ш/Ш щ/Щ з/З х/Х\n"
          u8"row = ф/Ф ы/Ы в/В а/А п/П р/Р о/О л/Л д/Д ж/Ж э/Э\n"
          u8"row = [shift:1.5] я/Я ч/Ч с/С м/М и/И т/Т ь/Ь б/Б ю/Ю [backspace:1.5]\n"_s + bottomRow() +
          u8"hold = е ё\n"
          u8"hold = ь ъ\n"_s);
}

String KeyboardLayouts::greek() {
   return(u8"name = Ελληνικά\n"
          u8"language = el-GR\n"
          u8"row = ε/Ε ρ/Ρ τ/Τ υ/Υ θ/Θ ι/Ι ο/Ο π/Π [dead:΄:U+0301]\n"
          u8"row = α/Α σ/Σ δ/Δ φ/Φ γ/Γ η/Η ξ/Ξ κ/Κ λ/Λ\n"
          u8"row = [shift:1.5] ζ/Ζ χ/Χ ψ/Ψ ω/Ω β/Β ν/Ν μ/Μ [backspace:1.5]\n"_s + bottomRow() +
          u8"hold = σ ς\n"
          u8"hold = α ά\n"
          u8"hold = ε έ\n"
          u8"hold = η ή\n"
          u8"hold = ι ί ϊ ΐ\n"
          u8"hold = ο ό\n"
          u8"hold = υ ύ ϋ ΰ\n"
          u8"hold = ω ώ\n"_s);
}

String KeyboardLayouts::arabic() {
   // The iPhone's keys: no shift, eleven letters to a row, and beside the space bar a key for the harakat -- the
   // tanween fatha, the others on a hold -- written as code points: combining marks with nothing to sit on.
   return(u8"name = العربية\n"
          u8"language = ar\n"
          u8"direction = rtl\n"
          u8"row = ض ص ث ق ف غ ع ه خ ح ج\n"
          u8"row = ش س ي ب ل ا ت ن م ك ة\n"
          u8"row = ء ظ ط ذ د ز ر و ى [backspace:1.5]\n"
          u8"row = [symbols:1.5] [next] [emoji] [space:3.5] U+064B [left] [right] [enter:1.5]\n"
          u8"hold = U+064B U+064C U+064D U+064E U+064F U+0650 U+0651 U+0652 ـ\n"
          u8"hold = ا أ إ آ ٱ\n"
          u8"hold = ي ئ ى\n"
          u8"hold = و ؤ\n"
          u8"hold = ه ة\n"_s);
}

String KeyboardLayouts::arabicSymbols() {
   // The iPhone's 123 page for Arabic, its #+= page on Shift column by column.
   return(u8"name = Arabic symbols\n"
          u8"language = ar\n"
          u8"row = ١/[ ٢/] ٣/{ ٤/} ٥/# ٦/% ٧/^ ٨/* ٩/+ ٠/=\n"
          u8"row = -/_ \\//\\\\ :/| ؛/~ (/< )/> $/€ &/£ @/¥ \"/•\n"
          u8"row = [shift:1.5] . ، ؟ ! ' [backspace:1.5]\n"_s + bottomRow() +
          u8"hold = ١ 1\nhold = ٢ 2\nhold = ٣ 3\nhold = ٤ 4\nhold = ٥ 5\n"
          u8"hold = ٦ 6\nhold = ٧ 7\nhold = ٨ 8\nhold = ٩ 9\nhold = ٠ 0\n"
          u8"hold = ، ,\nhold = ؛ ;\nhold = ؟ ?\n"_s);
}

String KeyboardLayouts::hebrew() {
   // No capitals, so no shift; delete ends the first row, as the iPhone has it.
   return(u8"name = עברית\n"
          u8"language = he\n"
          u8"direction = rtl\n"
          u8"row = ק ר א ט ו ן ם פ [backspace:1.5]\n"
          u8"row = ש ד ג כ ע י ח ל ך ף\n"
          u8"row = ז ס ב ה נ מ צ ת ץ\n"_s + bottomRow());
}

String KeyboardLayouts::hindi() {
   // The iPhone's Devanagari keys: eleven to a row, the vowel signs on the left, anusvara and candra o opening the
   // third row. Shifted, a key gives its InScript pair: a sign its full vowel, a consonant its aspirated, nukta or
   // retroflex form. What no key shows -- visarga, sha, ssa, ksha, jnya, vocalic r -- is on a held key.
   return(u8"name = हिन्दी\n"
          u8"language = hi-IN\n"
          u8"row = ौ/औ ै/ऐ ा/आ ी/ई ू/ऊ ब/भ ह/ङ ग/घ द/ध ज/झ ड/ढ\n"
          u8"row = ो/ओ े/ए ्/अ ि/इ ु/उ प/फ र/ऱ क/ख त/थ च/छ ट/ठ\n"
          u8"row = [shift:1.5] ं/ँ ॉ/ऑ म/ण न/ऩ व/ऴ ल/ळ स/ॐ य/य़ [backspace:1.5]\n"_s + bottomRow() +
          u8"hold = ं ँ ः\n"
          u8"hold = स श ष\n"
          u8"hold = क क्ष\n"
          u8"hold = ज ज्ञ\n"
          u8"hold = र ृ ऋ\n"
          u8"hold = न ञ\n"_s);
}

String KeyboardLayouts::hindiSymbols() {
   // The iPhone's 123 page for Hindi: Devanagari digits, the visarga, avagraha and abbreviation sign on the second
   // row, the danda and double danda on the third; its #+= page on Shift column by column.
   return(u8"name = Hindi symbols\n"
          u8"language = hi-IN\n"
          u8"row = १/[ २/] ३/{ ४/} ५/# ६/% ७/^ ८/* ९/+ ०/=\n"
          u8"row = -/_ \\//\\\\ U+0903/& U+093D/~ U+0970/< (/> )/€ $/£ @/¥ \"/•\n"
          u8"row = [shift:1.5] । ॥ . ,/: ?/; !/' [backspace:1.5]\n"_s + bottomRow() +
          u8"hold = १ 1\nhold = २ 2\nhold = ३ 3\nhold = ४ 4\nhold = ५ 5\n"
          u8"hold = ६ 6\nhold = ७ 7\nhold = ८ 8\nhold = ९ 9\nhold = ० 0\nhold = / |\n"_s);
}

String KeyboardLayouts::telugu() {
   // The iPhone's Telugu keys: eleven to a row, the vowel signs on the left and the short e and o on the last row.
   // Shifted, a sign gives its full vowel and a consonant its aspirated or retroflex pair; the marks no key shows
   // unshifted -- anusvara, visarga, candrabindu, sha and ssa -- are on Shift and on a held key.
   return(u8"name = తెలుగు\n"
          u8"language = te-IN\n"
          u8"row = ౌ/ఔ ై/ఐ ా/ఆ ీ/ఈ ూ/ఊ బ/భ హ/ఙ గ/ఘ ద/ధ జ/ఝ డ/ఢ\n"
          u8"row = ో/ఓ ే/ఏ ్/అ ి/ఇ ు/ఉ ప/ఫ ర/ఱ క/ఖ త/థ చ/ఛ ట/ఠ\n"
          u8"row = [shift] ొ/ఒ ె/ఎ మ/ణ న/ఞ వ/ం ల/ళ స/శ య/ష ృ/ః [backspace]\n"_s + bottomRow() +
          u8"hold = న ం ః ఁ\n"
          u8"hold = స శ ష\n"
          u8"hold = క క్ష\n"
          u8"hold = జ జ్ఞ\n"
          u8"hold = ృ ౄ ఋ\n"_s);
}

String KeyboardLayouts::teluguSymbols() {
   // The iPhone's 123 page, its #+= page on Shift column by column. The second row's third to fifth keys are the
   // visarga, avagraha and candrabindu; the third row carries the danda and double danda on both pages.
   return(u8"name = Telugu symbols\n"
          u8"language = te-IN\n"
          u8"row = 1/[ 2/] 3/{ 4/} 5/# 6/% 7/^ 8/* 9/+ 0/=\n"
          u8"row = -/_ \\//\\\\ U+0C03/& U+0C3D/~ U+0C01/< (/> )/€ $/£ @/¥ \"/•\n"
          u8"row = [shift:1.5] . । ॥ ,/: ?/; !/' [backspace:1.5]\n"_s + bottomRow());
}

String KeyboardLayouts::pinyin() {
   return(u8"name = 拼音\n"
          u8"language = zh-CN\n"
          u8"row = q w e r t y u i o p\n"
          u8"row = a s d f g h j k l\n"
          u8"row = [shift:1.5] z x c v b n m [backspace:1.5]\n"_s + bottomRow() +
          u8"hold = u ü\n"_s);
}

Array<VirtualKeyboardLayout> KeyboardLayouts::languages() {
   return(Array<VirtualKeyboardLayout>::of(
             VirtualKeyboardLayout::englishUs(), VirtualKeyboardLayout::parse(german()),
             VirtualKeyboardLayout::parse(french()), VirtualKeyboardLayout::parse(russian()),
             VirtualKeyboardLayout::parse(greek()),
             VirtualKeyboardLayout::parse(arabic()).withSymbols(VirtualKeyboardLayout::parse(arabicSymbols())),
             VirtualKeyboardLayout::parse(hebrew()),
             VirtualKeyboardLayout::parse(hindi()).withSymbols(VirtualKeyboardLayout::parse(hindiSymbols())),
             VirtualKeyboardLayout::parse(telugu()).withSymbols(VirtualKeyboardLayout::parse(teluguSymbols())),
             chinesePinyin()));
}

String KeyboardLayouts::definitionOf(const String& tag) {
   return(tag.equals("de-DE"_s) ? german() : tag.equals("fr-FR"_s) ? french() : tag.equals("ru-RU"_s) ? russian() :
          tag.equals("el-GR"_s) ? greek() : tag.equals("ar"_s) ? arabic() : tag.equals("he"_s) ? hebrew() :
          tag.equals("hi-IN"_s) ? hindi() : tag.equals("te-IN"_s) ? telugu() : tag.equals("zh-CN"_s) ? pinyin() :
          String::EMPTY);
}

VirtualKeyboardLayout KeyboardLayouts::chinesePinyin() {
   // The keys are the definition's; turning pinyin into hanzi is the framework's PinyinConverter.
   return(VirtualKeyboardLayout::parse(pinyin()).withConverter(PinyinConverter::converter()));
}
} // namespace com::example::ui::controls
