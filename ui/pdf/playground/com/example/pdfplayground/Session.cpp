/*
 * What the PDF Playground's window keeps beyond its controls: the file, and which open is current.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/pdfplayground/Session.hpp"

namespace com::example::pdfplayground {
struct Session::Data {
   File dFile{ null };
   sint dOpenGeneration = 0_si;
};

Session::Session() : mData(SafePointer<Data>::create()) {
}

Session::~Session() = default;

File Session::file() const {
   return(mData->dFile);
}

void Session::setFile(const File& file) {
   mData->dFile = file;
}

sint Session::openGeneration() const {
   return(mData->dOpenGeneration);
}

sint Session::beginOpen() {
   return(++mData->dOpenGeneration);
}
} // namespace com::example::pdfplayground
