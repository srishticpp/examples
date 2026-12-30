// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Portable Srishti code: reads text files from a directory it is handed. It
// neither knows nor cares that the directory is inside an app bundle.
#pragma once

#ifndef COM_EXAMPLE_BUNDLE_LESSONSHELF_HPP
#define COM_EXAMPLE_BUNDLE_LESSONSHELF_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::bundle {

class LessonShelf final {
public:
  // `welcome` (one greeting per line) and every .txt in `lessonsDir` as screen
  // rows: each "<kind>\t<label>\t<value>", the format SRSResultsView draws.
  static com::srishticpp::lang::Array<com::srishticpp::lang::String> rows(
    const com::srishticpp::io::File& welcome, const com::srishticpp::io::File& lessonsDir);

private:
  LessonShelf() = delete;
};

} // namespace com::example::bundle

#endif // COM_EXAMPLE_BUNDLE_LESSONSHELF_HPP
