# com::srishticpp::crypto -- secure random, digests, MACs, symmetric ciphers,
# key generation, key stores, and X.509 certificates. Each example sits in its
# package folder, com/example/crypto/<capability>/; paths are relative to this
# directory, which srishti_example makes the include root.
srishti_example(CryptoSecureRandomDemo  com/example/crypto/random/SecureRandomDemo.cpp)
srishti_example(CryptoMessageDigestDemo com/example/crypto/digest/MessageDigestDemo.cpp)
srishti_example(CryptoMacDemo           com/example/crypto/digest/MacDemo.cpp)
srishti_example(CryptoCipherAesGcmDemo  com/example/crypto/cipher/CipherAesGcmDemo.cpp)
srishti_example(CryptoCipherAesCbcDemo  com/example/crypto/cipher/CipherAesCbcDemo.cpp)
srishti_example(CryptoKeyGeneratorDemo  com/example/crypto/keys/KeyGeneratorDemo.cpp)
srishti_example(CryptoKeyStoreDemo      com/example/crypto/keys/KeyStoreDemo.cpp)
srishti_example(CryptoCertificateDemo   com/example/crypto/keys/CertificateDemo.cpp)
