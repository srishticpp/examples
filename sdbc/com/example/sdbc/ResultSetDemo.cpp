// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / sdbc: iterating a ResultSet with typed getters.
//
// ResultSet is the Srishti analogue of java.sql.ResultSet -- a forward cursor
// over query rows. next() advances to the next row (returning false past the
// end), and typed getters (getLong/getInt/getString/...) read columns either
// by 1-based index or by column name, just like JDBC.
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

/// Walks a query's rows with next() and reads columns by index and by name.
class ResultSetDemo {
public:
   static void main(sunused const Array<String>& args) {
      SqliteDriver::registerDriver();
      SafePointer<Connection> connection = DriverManager::getConnection("sdbc:sqlite::memory:"_s);

      SafePointer<Statement> stmt = connection->createStatement();
      stmt->executeUpdate("CREATE TABLE person(id INTEGER PRIMARY KEY, name TEXT, age INTEGER)"_s);
      stmt->executeUpdate("INSERT INTO person VALUES(1, 'Ada', 36)"_s);
      stmt->executeUpdate("INSERT INTO person VALUES(2, 'Grace', 45)"_s);
      stmt->executeUpdate("INSERT INTO person VALUES(3, 'Linus', 33)"_s);

      SafePointer<ResultSet> rs = stmt->executeQuery("SELECT id, name, age FROM person ORDER BY id"_s);

      // Iterate every row. Read some columns by 1-based index, others by name.
      while (rs->next()) {
         slong  id   = rs->getLong(1_si);            // column 1, by index
         String name = rs->getString("name"_s); // by column name
         sint   age  = rs->getInt("age"_s);     // by column name
         System::out.formatln("id={} name={} age={}"_s, id, name, age);
      }

      // A second pass showing index-only access.
      SafePointer<ResultSet> names = stmt->executeQuery("SELECT name FROM person ORDER BY name"_s);
      System::out.println("names (alphabetical):"_s);
      while (names->next()) {
         System::out.println("  - "_s + names->getString(1_si));
      }

      names->close();
      rs->close();
      stmt->close();
      connection->close();
   }
};
} // namespace com::example::sdbc

SRISHTI_MAIN(com::example::sdbc::ResultSetDemo)
