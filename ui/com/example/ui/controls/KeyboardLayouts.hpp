// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * KeyboardLayouts.hpp
 * The on-screen keyboard's languages, each written as a VirtualKeyboardLayout definition: how an application
 * gives the keyboard whatever script and arrangement it needs.
 */
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_KEYBOARDLAYOUTS_HPP
#define COM_EXAMPLE_UI_CONTROLS_KEYBOARDLAYOUTS_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/VirtualKeyboardLayout.hpp"

namespace com::example::ui::controls {
/// @cond INTERNAL
using com::srishticpp::lang::Array;
using com::srishticpp::lang::String;
using com::srishticpp::ui::control::VirtualKeyboardLayout;
/// @endcond

/**
 * @brief Keyboard layouts laid out as a phone lays them out -- three rows of letters, the digits on the symbols page,
 *        accents on a held letter -- written in the definition format `VirtualKeyboardLayout::parse()` reads.
 *
 * @details Each definition is plain text an application could as well read from a file. Hindi and Telugu follow
 * InScript: the vowel signs and virama on the plain keys, the full vowels over them on Shift. Chinese is pinyin on the
 * English letters, turned into hanzi by the framework's `PinyinConverter`.
 */
class KeyboardLayouts final {
public:
   KeyboardLayouts() = delete;

   /** @brief English first, then German, French, Russian, Greek, Arabic, Hebrew, Hindi, Telugu and Chinese pinyin. */
   static Array<VirtualKeyboardLayout> languages();

   /** @brief The definition of the language named @p tag ("de-DE", "hi-IN", ...), as text. */
   static String definitionOf(const String& tag);

   /** @brief Simplified Chinese by pinyin: the English letters, composing, with the converter that turns them to hanzi. */
   static VirtualKeyboardLayout chinesePinyin();

private:
   /** @brief The row every page ends with: symbols, next layout, emoji, space, the caret keys and enter. */
   static String bottomRow();

   /** @brief The accents a phone's Latin keyboards offer on a held letter. */
   static String latinHolds();
   static String german();
   static String french();
   static String russian();
   static String greek();
   static String arabic();
   static String hebrew();
   static String hindi();
   static String telugu();

   /** @brief Telugu's digits and punctuation, as the iPhone has them: its marks and the dandas beside the common ones. */
   static String teluguSymbols();

   /**
    * @brief Arabic's digits and punctuation, as the iPhone has them: Arabic-Indic digits and the Arabic comma,
    * semicolon and question mark, with the Western ones on a held key.
    */
   static String arabicSymbols();

   /**
    * @brief Hindi's digits and punctuation, as the iPhone has them: Devanagari digits, its marks and the dandas,
    * with the Western digits on a held key.
    */
   static String hindiSymbols();
   static String pinyin();
};
} // namespace com::example::ui::controls
#endif
