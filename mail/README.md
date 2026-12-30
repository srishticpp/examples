# mail examples

## Module purpose

Email messages, addresses, MIME and templated mail

## Required installation feature

Install the SDK with the `mail` feature selected; these examples are then staged under `<version>/examples/mail/`.

## Primary namespace

`com::srishticpp::mail`

## Start here

[`com/example/mail/EmailMessageDemo.cpp`](com/example/mail/EmailMessageDemo.cpp) — build an email message without choosing a transport.

## Examples by capability

### mail

Everything this module does; it is small enough to keep flat.

- [`com/example/mail/EmailMessageDemo.cpp`](com/example/mail/EmailMessageDemo.cpp) — build an email message without choosing a transport.

## APIs demonstrated

`EmailAddress`, `EmailAddressList`, `EmailHtmlBody`, `EmailMessage`, `EmailTextBody`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`templates`](../templates/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

The email model only. smtpclient sends and imapclient reads; both speak these types.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target MailEmailMessageDemo
../build/mail/MailEmailMessageDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/mail/MailEmailMessageDemo` becomes `../build/mail/Release/MailEmailMessageDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/mail/EmailMessageDemo.cpp -o MailEmailMessageDemo && ./MailEmailMessageDemo
```
