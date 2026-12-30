// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Portable Srishti networking code; the same class works unchanged on iOS and
// desktop. What IS Android-specific is around it: the INTERNET permission,
// the worker thread, and where HTTPS trust comes from (see PageProbe.cpp).
#pragma once

#ifndef COM_EXAMPLE_NETWORKING_PAGEPROBE_HPP
#define COM_EXAMPLE_NETWORKING_PAGEPROBE_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::networking {

class PageProbe final {
public:
  // GETs `url` and describes the response as screen rows -- status, protocol,
  // size and the page's <title> -- each "<kind>\t<label>\t<value>", the format
  // ResultsScreen.java draws. Blocks until done; throws the client's exception
  // on failure (a timeout, DNS, TLS or connection error).
  static com::srishticpp::lang::Array<com::srishticpp::lang::String> fetch(
    const com::srishticpp::lang::String& url);

private:
  PageProbe() = delete;
};

} // namespace com::example::networking

#endif // COM_EXAMPLE_NETWORKING_PAGEPROBE_HPP
