/*
 * What a file the Rich Text Editor opens or saves is, by its extension.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_KIND_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_KIND_HPP

namespace com::example::richtexteditor {
/**
 * @brief What a file is, by its extension: which format `DocumentFiles` reads and writes it through.
 *
 * @par Usage
 * @code
 *   if (kind == Kind::HTML) {
 *      // written, never read
 *   }
 * @endcode
 *
 * @since SCPP1.0
 */
enum class Kind {
   SRISHTI,    ///< .sdoc: the document whole, the default
   MARKDOWN,   ///< .md, .markdown: words and their simplest formatting
   TEXT,       ///< .txt: the words alone
   HTML        ///< .html, .htm: the HTML a copy carries; written, never read here
};
} // namespace com::example::richtexteditor

#endif // COM_EXAMPLE_RICHTEXTEDITOR_KIND_HPP
