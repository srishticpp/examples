// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti logging: the named-logger basics.
//
// The `log` module is Srishti's logging facade, the C++ analogue of Java's
// SLF4J/JUL: you ask a factory for a logger named after your class or package
// and emit severity-tagged messages. By default the framework routes records to
// a console handler, so INFO lands on stdout and WARN/ERROR on stderr.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/log/Logger.hpp"
#include "com/srishticpp/log/LoggerFactory.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::log;

namespace com::example::log {

/**
 * @brief Logs at several levels through a named logger routed to the console.
 */
class ConsoleDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Loggers are named with a dotted hierarchy (like package names). The name is
      // printed with each record so you can see where a message came from.
      Logger logger = LoggerFactory::getLogger("com.example.App"_s);

      logger.info("application starting"_s);
      logger.warn("low on disk space"_s);
      logger.error("failed to reach upstream service"_s);
   }
};
} // namespace com::example::log

SRISHTI_MAIN(com::example::log::ConsoleDemo)
