// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti logging: writing records to a file with FileHandler.
//
// A LogHandler is a "sink" -- the destination a log record is written to, much
// like a Java java.util.logging.Handler. FileHandler appends formatted records
// to a file. Here we attach one to the root via LogManager (the process-wide
// logging configuration), log a few records through a Logger, then read the file
// back so the run shows what was persisted.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/log/FileHandler.hpp"
#include "com/srishticpp/log/LogLevel.hpp"
#include "com/srishticpp/log/LogManager.hpp"
#include "com/srishticpp/log/Logger.hpp"
#include "com/srishticpp/log/LoggerFactory.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::log;

namespace com::example::log {

/**
 * @brief Attaches a FileHandler to the root logger and reads back what it wrote.
 */
class FileHandlerDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Written in the current working directory so the artifact stays local.
      File logFile("LoggerFileHandlerDemo.log"_s);

      // Start from a clean file so the demo is deterministic (FileHandler appends).
      if (Files::exists(logFile)) {
         Files::deleteIfExists(logFile);
      }

      // Build a FileHandler over the target file and make it the only root sink so
      // every record flows to the file (and not the default console).
      SafePointer<FileHandler> handler = SafePointer<FileHandler>::create(logFile);

      LogManager::clearHandlers();
      LogManager::setRootLevel(LogLevel::INFO);
      LogManager::addHandler(handler);

      Logger logger = LoggerFactory::getLogger("com.example.FileApp"_s);
      logger.info("first record"_s);
      logger.warn("second record"_s);
      logger.error("third record"_s);

      // Flush and close so the bytes are on disk before we read them back.
      handler->flush();
      handler->close();

      System::out.println("---- contents of "_s + logFile.getPath() + " ----"_s);
      System::out.print(Files::readString(logFile));
      System::out.println("---- end of file ----"_s);
   }
};
} // namespace com::example::log

SRISHTI_MAIN(com::example::log::FileHandlerDemo)
