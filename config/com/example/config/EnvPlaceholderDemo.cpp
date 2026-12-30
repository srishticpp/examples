// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti config: resolve ${...} placeholders against environment variables.
//
// Config values may embed placeholders that the builder substitutes at load
// time when `environment()` is enabled: `${NAME}` pulls in an environment
// variable, and `${NAME:fallback}` supplies a default when the variable is
// absent. Think of it as mail-merge for settings -- the template stays the
// same while each deployment fills in its own host, port, or secret.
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
 * @brief Resolves ${NAME} and ${NAME:fallback} placeholders against the environment.
 */
class EnvPlaceholderDemo {
public:
   static void main(sunused const Array<String>& args) {
      // PATH exists in every process, so "${PATH:...}" resolves from the
      // environment; SRISHTI_DEMO_PORT is never set, so "${SRISHTI_DEMO_PORT:9090}"
      // falls back to its default. (System exposes the environment read-only via
      // System::getEnv, so the demo reads existing variables rather than setting
      // them, keeping the output deterministic.)
      const String json(
         R"({"app":{"path":"${PATH:unset}",)"
         R"("port":"${SRISHTI_DEMO_PORT:9090}"}})");

      const Config config =
         Config::builder().source(JsonConfigSource(json)).environment().load();

      const String resolvedPath = config.getString("app.path"_s);
      const String port         = config.getString("app.port"_s);

      // Compare the substituted value against System::getEnv rather than printing
      // PATH itself, so the output does not vary by machine.
      const String pathEnv = System::getEnv("PATH"_s);

      System::out.println("path resolved from env = "_s
                          + (!pathEnv.isNull() && resolvedPath == pathEnv));
      System::out.println("port (default fallback) = "_s + port); // 9090
   }
};
} // namespace com::example::config

SRISHTI_MAIN(com::example::config::EnvPlaceholderDemo)
