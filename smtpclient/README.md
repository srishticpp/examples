# smtpclient examples

## Module purpose

SMTP client for sending email

## Required installation feature

Install the SDK with the `smtpclient` feature selected; these examples are then staged under `<version>/examples/smtpclient/`.

## Primary namespace

`com::srishticpp::mail::smtp`

## Start here

[`com/example/smtpclient/quickstart/LoopbackDemo.cpp`](com/example/smtpclient/quickstart/LoopbackDemo.cpp) — fully self-contained send against an in-process.

## Examples by capability

### content

Build the message body: HTML, alternatives, attachments, UTF-8.

- [`com/example/smtpclient/content/AttachmentDemo.cpp`](com/example/smtpclient/content/AttachmentDemo.cpp) — rich message with alternative bodies and attachments. _(needs a reachable server; needs credentials)_
- [`com/example/smtpclient/content/HtmlEmailDemo.cpp`](com/example/smtpclient/content/HtmlEmailDemo.cpp) — HTML email with a plain-text alternative. _(needs a reachable server; needs credentials)_
- [`com/example/smtpclient/content/Utf8EmailDemo.cpp`](com/example/smtpclient/content/Utf8EmailDemo.cpp) — fully internationalized (UTF-8) email. _(needs a reachable server; needs credentials)_

### quickstart

Get something working, then read the rest.

- [`com/example/smtpclient/quickstart/LoopbackDemo.cpp`](com/example/smtpclient/quickstart/LoopbackDemo.cpp) — fully self-contained send against an in-process.
- [`com/example/smtpclient/quickstart/QuickStartDemo.cpp`](com/example/smtpclient/quickstart/QuickStartDemo.cpp) — send a transactional email through a real server. _(needs a reachable server; needs credentials)_

### security

The controls that decide who gets in and how much they may do.

- [`com/example/smtpclient/security/ImplicitTlsAuthDemo.cpp`](com/example/smtpclient/security/ImplicitTlsAuthDemo.cpp) — implicit TLS (SMTPS) with authentication. _(needs a reachable server; needs credentials)_

## APIs demonstrated

`Certificate`, `Charset`, `Duration`, `EmailAddress`, `EmailAttachment`, `EmailMessage`, `File`, `FileInputStream`, `FileOutputStream`, `InetAddress`, `InetSocketAddress`, `Integer`, `Reader`, `SSLParameters`, `ServerSocket`, `SmtpAuthenticationException`, `SmtpClient`, `SmtpException`, `SmtpTlsException`, `Socket`, `StringBuilder`, `Thread`, `Writer`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`mail`](../mail/), [`net`](../net/), [`templates`](../templates/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/smtpclient/content/AttachmentDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SMTP_DEMO_FROM`, `SRISHTI_SMTP_DEMO_HOST`, `SRISHTI_SMTP_DEMO_PASS`, `SRISHTI_SMTP_DEMO_PORT`, `SRISHTI_SMTP_DEMO_TO`, `SRISHTI_SMTP_DEMO_USER`.
- `com/example/smtpclient/content/HtmlEmailDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SMTP_DEMO_FROM`, `SRISHTI_SMTP_DEMO_HOST`, `SRISHTI_SMTP_DEMO_PASS`, `SRISHTI_SMTP_DEMO_PORT`, `SRISHTI_SMTP_DEMO_TO`, `SRISHTI_SMTP_DEMO_USER`.
- `com/example/smtpclient/content/Utf8EmailDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SMTP_DEMO_FROM`, `SRISHTI_SMTP_DEMO_HOST`, `SRISHTI_SMTP_DEMO_PASS`, `SRISHTI_SMTP_DEMO_PORT`, `SRISHTI_SMTP_DEMO_TO`, `SRISHTI_SMTP_DEMO_USER`.
- `com/example/smtpclient/quickstart/QuickStartDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SMTP_DEMO_FROM`, `SRISHTI_SMTP_DEMO_HOST`, `SRISHTI_SMTP_DEMO_PASS`, `SRISHTI_SMTP_DEMO_PORT`, `SRISHTI_SMTP_DEMO_TO`, `SRISHTI_SMTP_DEMO_USER`.
- `com/example/smtpclient/security/ImplicitTlsAuthDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SMTP_DEMO_CA_PEM`, `SRISHTI_SMTP_DEMO_FROM`, `SRISHTI_SMTP_DEMO_HOST`, `SRISHTI_SMTP_DEMO_PASS`, `SRISHTI_SMTP_DEMO_PORT`, `SRISHTI_SMTP_DEMO_TO`, `SRISHTI_SMTP_DEMO_USER`.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target SmtpLoopbackDemo
../build/smtpclient/SmtpLoopbackDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/smtpclient/SmtpLoopbackDemo` becomes `../build/smtpclient/Release/SmtpLoopbackDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/smtpclient/quickstart/LoopbackDemo.cpp -o SmtpLoopbackDemo && ./SmtpLoopbackDemo
```
