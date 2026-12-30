// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/DatabaseSetup.hpp"

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/sdbc/Connection.hpp"
#include "com/srishticpp/sdbc/PooledDataSourceBuilder.hpp"
#include "com/srishticpp/sdbc/SqliteDriver.hpp"
#include "com/srishticpp/sdbc/Statement.hpp"
#include "com/srishticpp/sdbc/context/SdbcContext.hpp"

#include "com/example/httpserver/minimal/entity/UserEntity.hpp"
#include "com/example/httpserver/minimal/repository/UserRepository.hpp"
#include "com/example/httpserver/minimal/service/UserService.hpp"

namespace com::example::httpserver::minimal {

using com::example::httpserver::minimal::entity::UserEntity;
using com::example::httpserver::minimal::repository::UserRepository;
using com::example::httpserver::minimal::service::UserService;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::sdbc::context;
using namespace com::srishticpp::sdbc;

namespace {

// A file-backed SQLite database, because every pooled connection must see the
// same data (a plain :memory: database is private to each connection). The
// busy_timeout makes concurrent writers wait for the file lock instead of
// failing. The file lives in the working directory and is dropped and reseeded
// on every start so the demo stays deterministic.
constexpr const schar *DB_URL = "sdbc:sqlite:minimal-server.db?busy_timeout=5000";

// Schema setup uses one raw pooled connection: DDL is not part of the ORM.
void initializeSchema(PooledDataSource& dataSource) {
   SafePointer<Connection> connection = dataSource.getConnection();
   SafePointer<Statement>  statement  = connection->createStatement();

   // WAL lets readers proceed while a writer commits (a property of the file
   // database; ignored result on purpose -- the pragma returns one row).
   (void)statement->executeQuery("PRAGMA journal_mode=WAL"_s);
   statement->executeUpdate("DROP TABLE IF EXISTS user"_s);
   statement->executeUpdate("CREATE TABLE user ("
                            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                            "name TEXT NOT NULL, "
                            "role TEXT NOT NULL)"_s);
   connection->close();
}

UserEntity demoUser(const String& name, const String& role) {
   UserEntity entity;

   entity.setName(name);
   entity.setRole(role);
   return(entity);
}
}  // namespace

ApplicationContextBuilder& DatabaseSetup::configure(ApplicationContextBuilder& builder) {
   SqliteDriver::registerDriver();

   PooledDataSource dataSource =
      PooledDataSourceBuilder().url(String(DB_URL)).maxPoolSize(8_si).build();

   initializeSchema(dataSource);

   // Registers the pool, its shutdown lifecycle, DataSourceTransactionManager,
   // TransactionTemplate, and TransactionalEntityManager...
   SdbcContext::configure(builder, dataSource);

   // ...then the application beans; the container constructs them by
   // reflection and injects their dependencies.
   return(builder.registerSingleton<UserRepository>()
          .registerSingleton<UserService>());
}

void DatabaseSetup::seedDemoUsers(const ApplicationContext& context) {
   const UserService users = context.get<UserService>();

   // ONE outer transaction: the service's own transactional saves join it, so
   // all three rows commit (or roll back) together -- the nested-transaction
   // behavior of TransactionTemplate.
   context.get<TransactionTemplate>().execute([&]() {
         (void)users.save(demoUser("Maya"_s, "admin"_s));
         (void)users.save(demoUser("Ada"_s, "editor"_s));
         (void)users.save(demoUser("Grace"_s, "viewer"_s));
      });
}
}  // namespace com::example::httpserver::minimal
