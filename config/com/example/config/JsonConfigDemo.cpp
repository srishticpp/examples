// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti config: load application configuration from an in-memory JSON source
// and read typed values by dotted path.
//
// The `config` module is a settings desk: you register one or more sources
// (here, a JSON blob) with a `ConfigBuilder`, `load()` them into an immutable
// `Config`, then look up values by dotted path -- with typed getters and
// defaults so missing keys never crash the program.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/config/Config.hpp"
#include "com/srishticpp/config/ConfigBuilder.hpp"
#include "com/srishticpp/config/JsonConfigSource.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::config;
using namespace com::srishticpp::lang;

namespace com::example::config {

/**
 * @brief Loads configuration from an in-memory JSON source and reads typed values by dotted path.
 */
class JsonConfigDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String json(R"({"server":{"host":"localhost","port":8080}})");

      const Config config =
         Config::builder().source(JsonConfigSource(json)).load();

      const String host = config.getString("server.host"_s);
      const auto   port = config.getIntOrDefault("server.port"_s, 80);

      System::out.println("host = "_s + host);
      System::out.println("port = "_s + String::valueOf(port));
   }
};
} // namespace com::example::config

SRISHTI_MAIN(com::example::config::JsonConfigDemo)
