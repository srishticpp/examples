# sdbc examples

## Module purpose

Database access, SQLite, transactions and ORM

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/sdbc/`.

## Primary namespace

`com::srishticpp::sdbc`

## Start here

[`com/example/sdbc/ConnectionDemo.cpp`](com/example/sdbc/ConnectionDemo.cpp) — opening and closing a database Connection.

## Examples by capability

### sdbc

Everything this module does; it is small enough to keep flat.

- [`com/example/sdbc/ConnectionDemo.cpp`](com/example/sdbc/ConnectionDemo.cpp) — opening and closing a database Connection.
- [`com/example/sdbc/PreparedStatementDemo.cpp`](com/example/sdbc/PreparedStatementDemo.cpp) — parameterised SQL with a PreparedStatement.
- [`com/example/sdbc/ResultSetDemo.cpp`](com/example/sdbc/ResultSetDemo.cpp) — iterating a ResultSet with typed getters.
- [`com/example/sdbc/StatementDemo.cpp`](com/example/sdbc/StatementDemo.cpp) — executing SQL with a Statement.
- [`com/example/sdbc/TransactionDemo.cpp`](com/example/sdbc/TransactionDemo.cpp) — transactions with commit and rollback.

## APIs demonstrated

`Connection`, `DriverManager`, `PreparedStatement`, `ResultSet`, `SqliteDriver`, `Statement`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`context`](../context/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target SdbcConnectionDemo
../build/sdbc/SdbcConnectionDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/sdbc/SdbcConnectionDemo` becomes `../build/sdbc/Release/SdbcConnectionDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/sdbc/ConnectionDemo.cpp -o SdbcConnectionDemo && ./SdbcConnectionDemo
```
