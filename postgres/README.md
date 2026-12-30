# postgres examples

## Module purpose

PostgreSQL database driver for SDBC

## Required installation feature

Install the SDK with the `postgres` feature selected; these examples are then staged under `<version>/examples/postgres/`.

## Primary namespace

`com::srishticpp::sdbc::postgres`

## Start here

[`com/example/postgres/QuickStartDemo.cpp`](com/example/postgres/QuickStartDemo.cpp) — end-to-end quick start.

## Examples by capability

### postgres

Everything this module does; it is small enough to keep flat.

- [`com/example/postgres/QuickStartDemo.cpp`](com/example/postgres/QuickStartDemo.cpp) — end-to-end quick start. _(needs a reachable server; needs credentials)_

## APIs demonstrated

`Connection`, `DriverManager`, `PostgresDriver`, `PreparedStatement`, `ResultSet`, `Statement`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`context`](../context/), [`io`](../io/), [`lang`](../lang/), [`sdbc`](../sdbc/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/postgres/QuickStartDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_POSTGRES_TEST_URL`.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target PostgresQuickStartDemo
../build/postgres/PostgresQuickStartDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/postgres/PostgresQuickStartDemo` becomes `../build/postgres/Release/PostgresQuickStartDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/postgres/QuickStartDemo.cpp -o PostgresQuickStartDemo && ./PostgresQuickStartDemo
```
