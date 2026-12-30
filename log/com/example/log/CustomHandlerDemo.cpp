// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti logging: writing your own sink by subclassing LogHandler.
//
// LogHandler is the abstract sink contract: override publish() to consume a
// record, flush() to drain buffers, and close() to release the destination --
// exactly like extending java.util.logging.Handler. This demo builds an
// in-memory handler that captures every record's message into a list, wires it
// in as the only root sink, logs a few records, then prints what it captured.
#include "com/example/log/CapturingHandler.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/log/LogLevel.hpp"
#include "com/srishticpp/log/LogManager.hpp"
#include "com/srishticpp/log/Logger.hpp"
#include "com/srishticpp/log/LoggerFactory.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::log;

namespace com::example::log {

/**
 * @brief Installs a CapturingHandler as the only root sink and prints what it captured.
 */
class CustomHandlerDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<CapturingHandler> handler = SafePointer<CapturingHandler>::create();

      LogManager::clearHandlers();
      LogManager::setRootLevel(LogLevel::TRACE);
      LogManager::addHandler(handler);

      Logger logger = LoggerFactory::getLogger("com.example.CaptureApp"_s);
      logger.info("captured info"_s);
      logger.warn("captured warning"_s);
      logger.error("captured error"_s);

      handler->flush();
      handler->close();

      DynamicArray<String> lines = handler->records();
      System::out.println("captured "_s + lines.size() + " record(s):"_s);
      for (sint i = 0; i < lines.size(); ++i) {
         System::out.println("  "_s + lines[i]);
      }
      System::out.println("flushed = "_s + handler->flushed());
      System::out.println("closed  = "_s + handler->closed());
   }
};
} // namespace com::example::log

SRISHTI_MAIN(com::example::log::CustomHandlerDemo)
