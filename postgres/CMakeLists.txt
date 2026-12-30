# PostgreSQL driver example programs (com::srishticpp::sdbc::postgres).
# Each demo needs a live server via SRISHTI_POSTGRES_TEST_URL and exits
# gracefully when it is unset. Sources live in their package tree,
# com/example/postgres/..., relative to this directory (the include root).

srishti_example(PostgresQuickStartDemo com/example/postgres/QuickStartDemo.cpp)
