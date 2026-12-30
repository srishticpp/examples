// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / sdbc: opening and closing a database Connection.
//
// The com::srishticpp::sdbc package is the Srishti analogue of JDBC
// (java.sql). DriverManager + Connection mirror java.sql.DriverManager and
// java.sql.Connection: you register a driver, ask the manager for a
// Connection from a URL, use it, and close it.
//
// This demo uses an in-memory SQLite database ("sdbc:sqlite::memory:") so it
// is fully self-contained and leaves nothing on disk.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sdbc/Connection.hpp"
#include "com/srishticpp/sdbc/DriverManager.hpp"
#include "com/srishticpp/sdbc/SqliteDriver.hpp"

using namespace com::srishticpp::sdbc;
using namespace com::srishticpp::lang;

namespace com::example::sdbc {

/// Opens an in-memory SQLite connection through DriverManager and closes it, twice.
class ConnectionDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Register the SQLite driver (idempotent, like Class.forName-ing a JDBC
      // driver in older Java).
      SqliteDriver::registerDriver();

      // DriverManager hands back a Connection as a SafePointer (use -> to call).
      SafePointer<Connection> connection = DriverManager::getConnection("sdbc:sqlite::memory:"_s);

      System::out.println("opened, isClosed? "_s + connection->isClosed());
      System::out.println("autoCommit (default)? "_s + connection->getAutoCommit());

      // Close releases the underlying database handle.
      connection->close();
      System::out.println("after close, isClosed? "_s + connection->isClosed());

      // close() is idempotent -- calling it again is safe.
      connection->close();
      System::out.println("double close is safe, isClosed? "_s + connection->isClosed());
   }
};
} // namespace com::example::sdbc

SRISHTI_MAIN(com::example::sdbc::ConnectionDemo)
