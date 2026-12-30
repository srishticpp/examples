// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti PostgreSQL driver: end-to-end quick start.
//
// The com::srishticpp::sdbc::postgres package plugs a PostgreSQL client
// (backed by the official libpq) into the driver-neutral sdbc API. This demo
// connects to a real server, creates a temporary table, inserts rows with a
// parameterized statement (including an INSERT ... RETURNING generated key),
// queries them back, and demonstrates a transaction rollback.
//
// It needs a live server: set SRISHTI_POSTGRES_TEST_URL, e.g.
//   export SRISHTI_POSTGRES_TEST_URL='sdbc:postgresql://localhost:5432/postgres?user=me&password=secret'
// The demo exits gracefully when the variable is unset.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sdbc/Connection.hpp"
#include "com/srishticpp/sdbc/DriverManager.hpp"
#include "com/srishticpp/sdbc/PreparedStatement.hpp"
#include "com/srishticpp/sdbc/ResultSet.hpp"
#include "com/srishticpp/sdbc/Statement.hpp"
#include "com/srishticpp/sdbc/postgres/PostgresDriver.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::sdbc;
using namespace com::srishticpp::sdbc::postgres;

namespace com::example::postgres {

/// Connects to the server in SRISHTI_POSTGRES_TEST_URL and runs inserts, a query and a rollback.
class QuickStartDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String url = System::getEnv("SRISHTI_POSTGRES_TEST_URL"_s);

      if (url.isNull() || url.isEmpty()) {
         System::out.println(
            "Set SRISHTI_POSTGRES_TEST_URL=sdbc:postgresql://host:5432/db?user=...&password=..."_s);
         System::out.println("to point this demo at a PostgreSQL server. Exiting."_s);
         return;
      }

      // Register the PostgreSQL driver (idempotent) and connect.
      PostgresDriver::registerDriver();
      SafePointer<Connection> connection = DriverManager::getConnection(url);
      System::out.println("connected, autoCommit? "_s + connection->getAutoCommit());

      // A TEMP table is session-scoped: nothing is left behind.
      SafePointer<Statement> ddl = connection->createStatement();
      ddl->executeUpdate(
         "CREATE TEMP TABLE quickstart(id bigint GENERATED ALWAYS AS IDENTITY, name text)"_s);

      // Parameterized insert with a generated key via RETURNING.
      SafePointer<PreparedStatement> insert = connection->prepareStatement(
         "INSERT INTO quickstart(name) VALUES (?) RETURNING id"_s);
      insert->setString(1, "alice"_s);
      insert->executeUpdate();
      SafePointer<ResultSet> keys = insert->getGeneratedKeys();
      if (keys->next()) {
         System::out.println("generated id: "_s + keys->getLong("id"_s));
      }
      keys->close();

      insert->setString(1, "bob"_s);
      insert->executeUpdate();

      // Query the rows back.
      SafePointer<ResultSet> rows =
         ddl->executeQuery("SELECT id, name FROM quickstart ORDER BY id"_s);
      while (rows->next()) {
         System::out.formatln("row: id={} name={}"_s, rows->getLong("id"_s), rows->getString("name"_s));
      }
      rows->close();

      // Transactions: disable auto-commit, insert, roll back.
      connection->setAutoCommit(false);
      ddl->executeUpdate("INSERT INTO quickstart(name) VALUES ('rolled-back')"_s);
      connection->rollback();
      connection->setAutoCommit(true);

      SafePointer<ResultSet> count = ddl->executeQuery("SELECT count(*) FROM quickstart"_s);
      count->next();
      System::out.println("rows after rollback: "_s + count->getLong(1));
      count->close();

      ddl->close();
      connection->close();
      System::out.println("done."_s);
   }
};
} // namespace com::example::postgres

SRISHTI_MAIN(com::example::postgres::QuickStartDemo)
