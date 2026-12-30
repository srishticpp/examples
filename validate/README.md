# validate examples

## Module purpose

Stateless value and syntax validation

## Required installation feature

Install the SDK with the `validate` feature selected; these examples are then staged under `<version>/examples/validate/`.

## Primary namespace

`com::srishticpp::validate`

## Start here

[`com/example/validate/identity/IdentityValidationDemo.cpp`](com/example/validate/identity/IdentityValidationDemo.cpp) — check identity and URL syntax without external I/O.

## Examples by capability

### identity

Check that an email address or URL is well formed.

- [`com/example/validate/identity/IdentityValidationDemo.cpp`](com/example/validate/identity/IdentityValidationDemo.cpp) — check identity and URL syntax without external I/O.

### structured

Validate JSON, XML, and path syntax.

- [`com/example/validate/structured/StructuredDataValidationDemo.cpp`](com/example/validate/structured/StructuredDataValidationDemo.cpp) — check untrusted structured text before deeper processing.

## APIs demonstrated

`EmailValidator`, `JsonValidator`, `PathValidator`, `UrlValidator`, `XmlValidator`

## Dependencies

These examples also use: [`json`](../json/), [`lang`](../lang/), [`time`](../time/), [`unicode`](../unicode/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

The checks do not contact DNS, open files, authenticate users, or verify that an external resource exists. Follow a successful syntax check with the domain-specific checks your trust boundary requires.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ValidateIdentityDemo
../build/validate/ValidateIdentityDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/validate/ValidateIdentityDemo` becomes `../build/validate/Release/ValidateIdentityDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/validate/identity/IdentityValidationDemo.cpp -o ValidateIdentityDemo && ./ValidateIdentityDemo
```
