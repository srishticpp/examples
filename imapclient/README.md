# imapclient examples

## Module purpose

IMAP client for reading and managing mailboxes

## Required installation feature

Install the SDK with the `imapclient` feature selected; these examples are then staged under `<version>/examples/imapclient/`.

## Primary namespace

`com::srishticpp::mail::imap`

## Start here

[`com/example/imapclient/ReadOnlyAgentDemo.cpp`](com/example/imapclient/ReadOnlyAgentDemo.cpp) — read-only access for autonomous agents.

## Examples by capability

### imapclient

Everything this module does; it is small enough to keep flat.

- [`com/example/imapclient/ConnectOAuthDemo.cpp`](com/example/imapclient/ConnectOAuthDemo.cpp) — connect with TLS and authenticate with OAuth. _(needs a reachable server; needs credentials)_
- [`com/example/imapclient/ConnectTlsDemo.cpp`](com/example/imapclient/ConnectTlsDemo.cpp) — connect with implicit TLS and authenticate. _(needs a reachable server; needs credentials)_
- [`com/example/imapclient/DiagnosticCliDemo.cpp`](com/example/imapclient/DiagnosticCliDemo.cpp) — a small diagnostic CLI ("simap") for live servers. _(needs a reachable server; needs credentials)_
- [`com/example/imapclient/ImapClientTourDemo.cpp`](com/example/imapclient/ImapClientTourDemo.cpp) — a self-contained tour of the common operations.
- [`com/example/imapclient/ReadOnlyAgentDemo.cpp`](com/example/imapclient/ReadOnlyAgentDemo.cpp) — read-only access for autonomous agents.

## APIs demonstrated

`Base64`, `Duration`, `ImapAccessToken`, `ImapAccessTokenProvider`, `ImapClient`, `ImapCredentials`, `InetAddress`, `InetSocketAddress`, `Integer`, `MailAccessPolicy`, `MailOperationContext`, `MailPermission`, `MailboxId`, `Reader`, `SSLParameters`, `SSLSocket`, `SSLSocketFactory`, `ServerSocket`, `Socket`, `StringBuilder`, `Thread`, `Writer`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`mail`](../mail/), [`net`](../net/), [`templates`](../templates/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/imapclient/ConnectOAuthDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_IMAP_DEMO_HOST`, `SRISHTI_IMAP_DEMO_PORT`, `SRISHTI_IMAP_DEMO_TOKEN`, `SRISHTI_IMAP_DEMO_USER`.
- `com/example/imapclient/ConnectTlsDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_IMAP_DEMO_HOST`, `SRISHTI_IMAP_DEMO_PASS`, `SRISHTI_IMAP_DEMO_PORT`, `SRISHTI_IMAP_DEMO_USER`.
- `com/example/imapclient/DiagnosticCliDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_IMAP_CLI_HOST`, `SRISHTI_IMAP_CLI_PASS`, `SRISHTI_IMAP_CLI_PORT`, `SRISHTI_IMAP_CLI_SECURITY`, `SRISHTI_IMAP_CLI_USER`.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ImapReadOnlyAgentDemo
../build/imapclient/ImapReadOnlyAgentDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/imapclient/ImapReadOnlyAgentDemo` becomes `../build/imapclient/Release/ImapReadOnlyAgentDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/imapclient/ReadOnlyAgentDemo.cpp -o ImapReadOnlyAgentDemo && ./ImapReadOnlyAgentDemo
```
