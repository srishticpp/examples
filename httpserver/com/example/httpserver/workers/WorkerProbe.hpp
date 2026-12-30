/*
 * Loopback probes the worker demos use to find a port and call their own fleet.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Loopback probes the worker demos use to find a port and call their own fleet.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WORKERS_WORKERPROBE_HPP
#define COM_EXAMPLE_HTTPSERVER_WORKERS_WORKERPROBE_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::httpserver::workers {
/// @cond INTERNAL
using com::srishticpp::lang::sint;
using com::srishticpp::lang::String;
/// @endcond

/// Loopback helpers shared by the worker demos. Every worker re-runs the
/// demo's main(), so all processes must bind one explicit port: the
/// supervisor probes a free one here and hands it to its workers through
/// workers(...).command() argv. The GET helpers speak minimal HTTP/1.1 over a
/// raw socket so a demo can watch requests land on live workers.
///
/// Stateless and static-only.
class WorkerProbe final {
public:
   /// Answers a TCP port that was free on 127.0.0.1 a moment ago.
   static sint probeFreePort();

   /// Sends GET {@code path} to 127.0.0.1:{@code port} with a two-second timeout.
   ///
   /// @return the last line of the response body, or a null String when the
   ///         connection fails or the status is not 200 (e.g. the worker died
   ///         mid-request)
   static String httpGet(sint port, const String& path);

   /// Sends GET {@code path} with the given connect and read timeout.
   ///
   /// @return as httpGet(sint, const String&)
   static String httpGet(sint port, const String& path, sint timeoutMillis);

   /// Repeats httpGet(sint, const String&) for up to 15 seconds until it answers.
   ///
   /// @return the first body received, or a null String when none came in time
   static String awaitHttpGet(sint port, const String& path);

   WorkerProbe() = delete;
};
} // namespace com::example::httpserver::workers

#endif // COM_EXAMPLE_HTTPSERVER_WORKERS_WORKERPROBE_HPP
