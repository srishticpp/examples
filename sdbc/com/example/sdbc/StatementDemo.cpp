// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / sdbc: executing SQL with a Statement.
//
// Statement is the Srishti analogue of java.sql.Statement -- it runs static
// SQL. executeUpdate(...) runs DDL/DML (CREATE/INSERT/UPDATE) and returns the
// affected row count; executeQuery(...) runs a SELECT and returns a ResultSet
// you iterate with next().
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

/// Runs DDL, DML and a SELECT through a plain Statement.
class StatementDemo {
public:
   static void main(sunused const Array<String>& args) {
      SqliteDriver::registerDriver();
      SafePointer<Connection> connection = DriverManager::getConnection("sdbc:sqlite::memory:"_s);

      SafePointer<Statement> stmt = connection->createStatement();

      // DDL + DML via executeUpdate. executeUpdate returns the affected row count.
      stmt->executeUpdate("CREATE TABLE person(id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT)"_s);
      slong inserted = stmt->executeUpdate("INSERT INTO person(name) VALUES('Ada')"_s);
      inserted += stmt->executeUpdate("INSERT INTO person(name) VALUES('Grace')"_s);
      System::out.println("rows inserted = "_s + inserted);

      // executeQuery returns a ResultSet; iterate with next() (rows are 1-based).
      SafePointer<ResultSet> rs = stmt->executeQuery("SELECT id, name FROM person ORDER BY id"_s);
      System::out.println("rows:"_s);
      while (rs->next()) {
         System::out.formatln("  {} -> {}"_s, rs->getLong(1_si), rs->getString(2_si));
      }

      rs->close();
      stmt->close();
      connection->close();
   }
};
} // namespace com::example::sdbc

SRISHTI_MAIN(com::example::sdbc::StatementDemo)
