// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti config: load configuration from an in-memory Properties source.
//
// Where JsonConfigDemo feeds the settings desk a JSON blob, this demo uses the
// classic key=value Properties model: populate a `Properties` bag, wrap it in a
// `PropertiesConfigSource`, register it with the `ConfigBuilder`, then read the
// same dotted-path typed getters. Flat property keys like "server.port" become
// nested config paths automatically.
//
// This demo builds the Properties in memory so it stays deterministic; a real
// application usually reads them from a .properties configuration file on disk
// (Properties::load(Reader)) and wires that same source into the ConfigBuilder.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/config/Config.hpp"
#include "com/srishticpp/config/ConfigBuilder.hpp"
#include "com/srishticpp/config/PropertiesConfigSource.hpp"
#include "com/srishticpp/lang/Properties.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::config;
using namespace com::srishticpp::lang;

namespace com::example::config {

/**
 * @brief Loads configuration from an in-memory Properties source and reads typed values.
 */
class PropertiesDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A key=value bag; dotted keys are interpreted as nested config paths.
      Properties properties;

      properties.setProperty("server.host"_s, "localhost"_s);
      properties.setProperty("server.port"_s, "7070"_s);

      const Config config =
         Config::builder().source(PropertiesConfigSource(properties)).load();

      const String host = config.getString("server.host"_s);
      const auto   port = config.getInt("server.port"_s);

      System::out.println("host = "_s + host);
      System::out.println("port = "_s + String::valueOf(port));
   }
};
} // namespace com::example::config

SRISHTI_MAIN(com::example::config::PropertiesDemo)
