// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / sdbc: parameterised SQL with a PreparedStatement.
//
// PreparedStatement is the Srishti analogue of java.sql.PreparedStatement: a
// precompiled SQL template with "?" placeholders that you bind with typed
// setters (setString/setInt/...). This avoids string concatenation and SQL
// injection, exactly like JDBC.
//
// getGeneratedKeys() returns the auto-generated primary keys produced by an
// INSERT, mirroring java.sql.Statement.getGeneratedKeys().
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sdbc/Connection.hpp"
#include "com/srishticpp/sdbc/DriverManager.hpp"
#include "com/srishticpp/sdbc/PreparedStatement.hpp"
#include "com/srishticpp/sdbc/ResultSet.hpp"
#include "com/srishticpp/sdbc/SqliteDriver.hpp"
#include "com/srishticpp/sdbc/Statement.hpp"

using namespace com::srishticpp::sdbc;
using namespace com::srishticpp::lang;

namespace com::example::sdbc {

/// Inserts and queries rows through bound "?" parameters and reads the generated keys.
class PreparedStatementDemo {
public:
   static void main(sunused const Array<String>& args) {
      SqliteDriver::registerDriver();
      SafePointer<Connection> connection = DriverManager::getConnection("sdbc:sqlite::memory:"_s);

      SafePointer<Statement> setup = connection->createStatement();
      setup->executeUpdate("CREATE TABLE person(id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, age INTEGER)"_s);
      setup->close();

      // Prepare an INSERT template once, then bind and execute it repeatedly.
      SafePointer<PreparedStatement> insert =
         connection->prepareStatement("INSERT INTO person(name, age) VALUES(?, ?)"_s);

      // Parameter indices are 1-based. Bind typed values, then executeUpdate.
      insert->setString(1_si, "Ada"_s);
      insert->setInt(2_si, 36_si);
      insert->executeUpdate();

      // getGeneratedKeys exposes the new auto-increment row id.
      SafePointer<ResultSet> keys = insert->getGeneratedKeys();
      keys->next();
      System::out.println("inserted Ada with id = "_s + keys->getLong(1_si));
      keys->close();

      insert->setString(1_si, "Grace"_s);
      insert->setInt(2_si, 45_si);
      insert->executeUpdate();

      SafePointer<ResultSet> keys2 = insert->getGeneratedKeys();
      keys2->next();
      System::out.println("inserted Grace with id = "_s + keys2->getLong(1_si));
      keys2->close();

      insert->close();
      connection->close();
   }
};
} // namespace com::example::sdbc

SRISHTI_MAIN(com::example::sdbc::PreparedStatementDemo)
