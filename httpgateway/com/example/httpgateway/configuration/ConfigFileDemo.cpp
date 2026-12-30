/*
 * Running a gateway from a JSON file, and reloading it without dropping a request.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/http/gateway/GatewayConfigurationException.hpp"
#include "com/srishticpp/http/gateway/HttpGateway.hpp"
#include "com/srishticpp/http/gateway/config/GatewayConfigLoader.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::http::gateway;
using namespace com::srishticpp::http::gateway::config;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::io;

namespace com::example::httpgateway::configuration {

/// Runnable example: Running a gateway from a JSON file, and reloading it without dropping a request.
class ConfigFileDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: HttpGatewayConfigFileDemo <gateway.json>"_s);
         System::exit(2_si);
      }
      const File  configFile(args[0_si]);
      HttpGateway gateway(null);

      try {
         // The loader produces a builder, so anything a file cannot express -- a
         // TLS certificate, a route to a handler written in C++ -- is still added
         // here before build().
         gateway = GatewayConfigLoader::load(configFile).build();
      } catch (const GatewayConfigurationException& failure) {
         // The message names the exact key it came from, down to the array index.
         System::err.println(configFile.getPath() + ": "_s + failure.getMessage());
         System::exit(1_si);
      }
      gateway.start();
      System::out.println("listening on port "_s + String::valueOf(gateway.port()));
      System::out.println("Edit "_s + configFile.getPath() + " and it reloads every 10 seconds."_s);

      // A reload validates the new configuration in full and only then makes it
      // current. Requests already in flight finish under the configuration they
      // started with, so nothing is dropped and nothing has to drain first.
      while (gateway.isRunning()) {
         Thread::sleep(10000_sl);
         try {
            gateway.reload(GatewayConfigLoader::load(configFile));
            System::out.println("reloaded"_s);
         } catch (const GatewayConfigurationException& failure) {
            // The gateway keeps serving what it was serving: a configuration that
            // does not validate never reaches the request path.
            System::err.println("reload refused: "_s + failure.getMessage());
         }
      }
   }
};
} // namespace com::example::httpgateway::configuration

SRISHTI_MAIN(com::example::httpgateway::configuration::ConfigFileDemo)
