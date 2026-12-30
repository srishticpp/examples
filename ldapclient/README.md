# ldapclient examples

## Module purpose

LDAPv3 directory searches, binds and updates

## Required installation feature

Install the SDK with the `ldapclient` feature selected; these examples are then staged under `<version>/examples/ldapclient/`.

## Primary namespace

`com::srishticpp::ldap`

## Start here

[`com/example/ldapclient/DirectoryQueryDemo.cpp`](com/example/ldapclient/DirectoryQueryDemo.cpp) — build a directory query safely, without contacting a server.

## Examples by capability

### ldapclient

Everything this module does; it is small enough to keep flat.

- [`com/example/ldapclient/DirectoryQueryDemo.cpp`](com/example/ldapclient/DirectoryQueryDemo.cpp) — build a directory query safely, without contacting a server.

## APIs demonstrated

`DistinguishedName`, `LdapClient`, `LdapFilter`, `LdapSearchRequest`, `LdapSearchScope`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`io`](../io/), [`lang`](../lang/), [`net`](../net/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

Building a client description, a DN, a filter and a search request contacts nothing, so this example is deterministic and offline.

LdapFilter's factory methods escape their arguments, which is what stops an injected wildcard from changing the query.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target LdapDirectoryQueryDemo
../build/ldapclient/LdapDirectoryQueryDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/ldapclient/LdapDirectoryQueryDemo` becomes `../build/ldapclient/Release/LdapDirectoryQueryDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/ldapclient/DirectoryQueryDemo.cpp -o LdapDirectoryQueryDemo && ./LdapDirectoryQueryDemo
```
