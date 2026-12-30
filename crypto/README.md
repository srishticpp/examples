# crypto examples

## Module purpose

Cryptographic keys, signatures, hashes and ciphers

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/crypto/`.

## Primary namespace

`com::srishticpp::crypto`

## Start here

[`com/example/crypto/digest/MessageDigestDemo.cpp`](com/example/crypto/digest/MessageDigestDemo.cpp) — hashing with a MessageDigest.

## Examples by capability

### cipher

Encrypt and decrypt with symmetric algorithms.

- [`com/example/crypto/cipher/CipherAesCbcDemo.cpp`](com/example/crypto/cipher/CipherAesCbcDemo.cpp) — AES-CBC encryption from a raw key + IV.
- [`com/example/crypto/cipher/CipherAesGcmDemo.cpp`](com/example/crypto/cipher/CipherAesGcmDemo.cpp) — authenticated encryption with AES-GCM.

### digest

Hash and authenticate a message.

- [`com/example/crypto/digest/MacDemo.cpp`](com/example/crypto/digest/MacDemo.cpp) — a keyed message authentication code (HMAC).
- [`com/example/crypto/digest/MessageDigestDemo.cpp`](com/example/crypto/digest/MessageDigestDemo.cpp) — hashing with a MessageDigest.

### keys

Generate, store, and distribute key material.

- [`com/example/crypto/keys/CertificateDemo.cpp`](com/example/crypto/keys/CertificateDemo.cpp) — parsing an X.509 certificate.
- [`com/example/crypto/keys/KeyGeneratorDemo.cpp`](com/example/crypto/keys/KeyGeneratorDemo.cpp) — generating a symmetric key with KeyGenerator.
- [`com/example/crypto/keys/KeyStoreDemo.cpp`](com/example/crypto/keys/KeyStoreDemo.cpp) — storing certificates in a KeyStore.

### random

Generate unpredictable values safely.

- [`com/example/crypto/random/SecureRandomDemo.cpp`](com/example/crypto/random/SecureRandomDemo.cpp) — cryptographically strong random bytes.

## APIs demonstrated

`Base64`, `Certificate`, `CertificateFactory`, `Charset`, `Cipher`, `GCMParameterSpec`, `HexFormat`, `IvParameterSpec`, `KeyGenerator`, `KeyStore`, `Mac`, `MessageDigest`, `SecretKey`, `SecretKeySpec`, `SecureRandom`, `X509Certificate`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target CryptoMessageDigestDemo
../build/crypto/CryptoMessageDigestDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/crypto/CryptoMessageDigestDemo` becomes `../build/crypto/Release/CryptoMessageDigestDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/crypto/digest/MessageDigestDemo.cpp -o CryptoMessageDigestDemo && ./CryptoMessageDigestDemo
```
