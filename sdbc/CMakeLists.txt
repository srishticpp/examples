# com::srishticpp::sdbc -- the JDBC-shaped database access layer. Every example
# uses in-memory SQLite (sdbc:sqlite::memory:) so it runs with no server. The
# sources live in their package tree, com/example/sdbc/...; paths are relative
# to this directory, which srishti_example makes the include root.
srishti_example(SdbcConnectionDemo        com/example/sdbc/ConnectionDemo.cpp)
srishti_example(SdbcStatementDemo         com/example/sdbc/StatementDemo.cpp)
srishti_example(SdbcPreparedStatementDemo com/example/sdbc/PreparedStatementDemo.cpp)
srishti_example(SdbcResultSetDemo         com/example/sdbc/ResultSetDemo.cpp)
srishti_example(SdbcTransactionDemo       com/example/sdbc/TransactionDemo.cpp)
