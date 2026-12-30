// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / sdbc: transactions with commit and rollback.
//
// Connection transaction control is the Srishti analogue of JDBC's
// java.sql.Connection: setAutoCommit(false) starts manual transaction mode,
// commit() makes pending changes durable, and rollback() discards them. The
// transaction isolation level mirrors Connection.TRANSACTION_* constants.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sdbc/Connection.hpp"
#include "com/srishticpp/sdbc/DriverManager.hpp"
#include "com/srishticpp/sdbc/ResultSet.hpp"
#include "com/srishticpp/sdbc/SqliteDriver.hpp"
#include "com/srishticpp/sdbc/Statement.hpp"

using namespace com::srishticpp::sdbc;
using namespace com::srishticpp::lang;

namespace com::example::sdbc {

/// Commits one transaction and rolls back another, counting the rows after each.
class TransactionDemo {
public:
   static void main(sunused const Array<String>& args) {
      SqliteDriver::registerDriver();
      SafePointer<Connection> connection = DriverManager::getConnection("sdbc:sqlite::memory:"_s);

      SafePointer<Statement> stmt = connection->createStatement();
      stmt->executeUpdate("CREATE TABLE account(id INTEGER)"_s);

      // The isolation level is also exposed, like JDBC's TRANSACTION_* constants.
      System::out.println("default isolation == SERIALIZABLE? "_s +
                          (connection->getTransactionIsolation() == Connection::TRANSACTION_SERIALIZABLE));

      // --- A committed transaction makes changes durable. ---
      connection->setAutoCommit(false);
      stmt->executeUpdate("INSERT INTO account(id) VALUES(1)"_s);
      stmt->executeUpdate("INSERT INTO account(id) VALUES(2)"_s);
      connection->commit();
      System::out.println("after commit, rowCount = "_s + rowCount(connection));

      // --- A rolled-back transaction discards its changes. ---
      stmt->executeUpdate("INSERT INTO account(id) VALUES(3)"_s);
      stmt->executeUpdate("INSERT INTO account(id) VALUES(4)"_s);
      System::out.println("before rollback, rowCount = "_s + rowCount(connection));
      connection->rollback();
      System::out.println("after rollback, rowCount  = "_s + rowCount(connection));

      // Restore auto-commit mode before closing.
      connection->setAutoCommit(true);

      stmt->close();
      connection->close();
   }

private:
   /// Counts the rows in the account table through a fresh statement.
   static slong rowCount(SafePointer<Connection> connection) {
      SafePointer<Statement> stmt = connection->createStatement();
      SafePointer<ResultSet> rs   = stmt->executeQuery("SELECT COUNT(*) FROM account"_s);

      rs->next();
      slong count = rs->getLong(1_si);
      rs->close();
      stmt->close();
      return(count);
   }
};
} // namespace com::example::sdbc

SRISHTI_MAIN(com::example::sdbc::TransactionDemo)
