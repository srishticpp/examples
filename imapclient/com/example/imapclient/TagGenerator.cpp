/*
 * Monotonic IMAP command tag generator for the IMAP client examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/imapclient/TagGenerator.hpp"

#include "com/srishticpp/lang/Integer.hpp"

namespace com::example::imapclient {

struct TagGenerator::Data {
   sint dCounter { 0_si };
};

TagGenerator::TagGenerator()
   : mData(SafePointer<Data>::create()) {
}

TagGenerator::~TagGenerator() = default;

String TagGenerator::next() {
   ++mData->dCounter;
   return("D"_s + Integer::toString(mData->dCounter));
}
} // namespace com::example::imapclient
