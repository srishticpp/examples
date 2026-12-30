# jwt examples

## Module purpose

JSON Web Token signing, verification and claims

## Required installation feature

Install the SDK with the `jwt` feature selected; these examples are then staged under `<version>/examples/jwt/`.

## Primary namespace

`com::srishticpp::jwt`

## Start here

[`com/example/jwt/signing/Hs256IssueVerifyDemo.cpp`](com/example/jwt/signing/Hs256IssueVerifyDemo.cpp) — Issue and verify an HS256 token with a shared secret from the environment.

## Examples by capability

### integration

Wire the module into a surrounding application.

- [`com/example/jwt/integration/AuthProviderAdapterDemo.cpp`](com/example/jwt/integration/AuthProviderAdapterDemo.cpp) — Authenticate a bearer credential through a JWT-backed AuthenticationProvider. _(needs credentials)_
- [`com/example/jwt/integration/HttpBearerAuthDemo.cpp`](com/example/jwt/integration/HttpBearerAuthDemo.cpp) — Wire a JWT-backed provider into an HTTP BearerAuthenticationFilter. _(needs credentials)_
- [`com/example/jwt/integration/TokenConsumerDemo.cpp`](com/example/jwt/integration/TokenConsumerDemo.cpp) — Runnable example for the secure JwtTokenConsumer verification pipeline.
- [`com/example/jwt/integration/TokenIssuerDemo.cpp`](com/example/jwt/integration/TokenIssuerDemo.cpp) — Runnable example for issuing signed tokens with JwtTokenIssuer.

### keys

Generate, store, and distribute key material.

- [`com/example/jwt/keys/KeyRotationDemo.cpp`](com/example/jwt/keys/KeyRotationDemo.cpp) — Verify tokens against a key set holding a current and a retired key. _(needs credentials)_
- [`com/example/jwt/keys/LocalJwksDemo.cpp`](com/example/jwt/keys/LocalJwksDemo.cpp) — Verify a signed token against a locally supplied JWKS document. _(needs credentials)_

### signing

Sign and verify with each supported algorithm.

- [`com/example/jwt/signing/Es256IssueVerifyDemo.cpp`](com/example/jwt/signing/Es256IssueVerifyDemo.cpp) — Issue and verify an ES256 token with an EC key pair from the environment. _(needs credentials)_
- [`com/example/jwt/signing/Hs256IssueVerifyDemo.cpp`](com/example/jwt/signing/Hs256IssueVerifyDemo.cpp) — Issue and verify an HS256 token with a shared secret from the environment. _(needs credentials)_
- [`com/example/jwt/signing/Ps256IssueVerifyDemo.cpp`](com/example/jwt/signing/Ps256IssueVerifyDemo.cpp) — Issue and verify a PS256 token with an RSA key pair from the environment. _(needs credentials)_
- [`com/example/jwt/signing/Rs256IssueVerifyDemo.cpp`](com/example/jwt/signing/Rs256IssueVerifyDemo.cpp) — Issue and verify an RS256 token with an RSA key pair from the environment. _(needs credentials)_

### tokens

Build, parse, and read a token and its claims.

- [`com/example/jwt/tokens/ClaimsDemo.cpp`](com/example/jwt/tokens/ClaimsDemo.cpp) — Runnable example for building and reading JwtClaims.
- [`com/example/jwt/tokens/HeaderDemo.cpp`](com/example/jwt/tokens/HeaderDemo.cpp) — Runnable example for building and reading a JwtHeader.
- [`com/example/jwt/tokens/ParserDemo.cpp`](com/example/jwt/tokens/ParserDemo.cpp) — Runnable example for strict, verification-free JWT parsing.
- [`com/example/jwt/tokens/TokenDemo.cpp`](com/example/jwt/tokens/TokenDemo.cpp) — Runnable example for the immutable parsed Jwt value object.

### validation

Reject a token that is syntactically valid but not acceptable.

- [`com/example/jwt/validation/ClaimsValidationDemo.cpp`](com/example/jwt/validation/ClaimsValidationDemo.cpp) — Require issuer, audience and expiration before trusting a token. _(needs credentials)_
- [`com/example/jwt/validation/CustomClaimValidatorDemo.cpp`](com/example/jwt/validation/CustomClaimValidatorDemo.cpp) — Add an application-defined claim rule to a JwtValidator. _(needs credentials)_

## APIs demonstrated

`AuthenticationException`, `AuthenticatorBuilder`, `BearerAuthenticationFilter`, `BearerTokenCredentials`, `Exception`, `FixedJwtClock`, `IllegalArgumentException`, `IllegalStateException`, `Instant`, `Json`, `JsonWebKeyParser`, `JsonWebKeyProvider`, `Jwt`, `JwtAlgorithm`, `JwtAlgorithmPolicy`, `JwtClaimValidationException`, `JwtClaims`, `JwtClaimsBuilder`, `JwtException`, `JwtExpiredException`, `JwtHeader`, `JwtHeaderBuilder`, `JwtKeyId`, `JwtKeySetBuilder`, `JwtKeyUse`, `JwtParseOptions`, `JwtParser`, `JwtSecretKey`, `JwtTokenBuilder`, `JwtTokenIssuer`, `JwtTokenIssuerBuilder`, `JwtValidationErrorCode`, `JwtValidatorBuilder`, `SecretString`

## Dependencies

These examples also use: [`crypto`](../crypto/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`time`](../time/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/jwt/integration/AuthProviderAdapterDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_HMAC_KEY`.
- `com/example/jwt/integration/HttpBearerAuthDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_HMAC_KEY`.
- `com/example/jwt/keys/KeyRotationDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_HMAC_KEY_CURRENT`, `JWT_EXAMPLE_HMAC_KEY_RETIRED`.
- `com/example/jwt/keys/LocalJwksDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_LOCAL_JWKS`, `JWT_EXAMPLE_SIGNED_TOKEN`.
- `com/example/jwt/signing/Es256IssueVerifyDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_EC_PRIVATE_PEM`, `JWT_EXAMPLE_EC_PUBLIC_PEM`.
- `com/example/jwt/signing/Hs256IssueVerifyDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_HMAC_KEY`.
- `com/example/jwt/signing/Ps256IssueVerifyDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_RSA_PRIVATE_PEM`, `JWT_EXAMPLE_RSA_PUBLIC_PEM`.
- `com/example/jwt/signing/Rs256IssueVerifyDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_RSA_PRIVATE_PEM`, `JWT_EXAMPLE_RSA_PUBLIC_PEM`.
- `com/example/jwt/validation/ClaimsValidationDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_HMAC_KEY`.
- `com/example/jwt/validation/CustomClaimValidatorDemo.cpp` — runs offline, but needs credentials configured first. Reads `JWT_EXAMPLE_HMAC_KEY`.

## Notes

No example embeds key material: every key comes from the environment. An example whose variables are unset says what to set and exits cleanly rather than failing.

`AuthProviderAdapterDemo` and `HttpBearerAuthDemo` are built only when the `auth` (and, for the second, `httpserver`) features are also installed.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target JwtHs256IssueVerifyDemo
../build/jwt/JwtHs256IssueVerifyDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/jwt/JwtHs256IssueVerifyDemo` becomes `../build/jwt/Release/JwtHs256IssueVerifyDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/jwt/support/ExampleSupport.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/jwt/support com/example/jwt/signing/Hs256IssueVerifyDemo.cpp com/example/jwt/support/ExampleSupport.cpp -o JwtHs256IssueVerifyDemo && ./JwtHs256IssueVerifyDemo
```
