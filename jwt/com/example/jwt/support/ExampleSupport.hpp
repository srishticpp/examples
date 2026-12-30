/*
 * Shared key, issuer and consumer helpers for the JWT examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

/* Shared helpers for the standalone JWT examples: the issuer and audience they
 * agree on, environment-supplied keys, and the issuers and consumers they share. */
#pragma once
#ifndef COM_EXAMPLE_JWT_SUPPORT_EXAMPLESUPPORT_HPP
#define COM_EXAMPLE_JWT_SUPPORT_EXAMPLESUPPORT_HPP

#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtClaims.hpp"
#include "com/srishticpp/jwt/JwtPrivateKey.hpp"
#include "com/srishticpp/jwt/JwtPublicKey.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumer.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuer.hpp"
#include "com/srishticpp/jwt/JwtVerifiedToken.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::jwt::support {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using ::com::srishticpp::jwt::JwtAlgorithm;
using ::com::srishticpp::jwt::JwtClaims;
using ::com::srishticpp::jwt::JwtPrivateKey;
using ::com::srishticpp::jwt::JwtPublicKey;
using ::com::srishticpp::jwt::JwtSecretKey;
using ::com::srishticpp::jwt::JwtTokenConsumer;
using ::com::srishticpp::jwt::JwtTokenIssuer;
using ::com::srishticpp::jwt::JwtVerifiedToken;
/// @endcond

/**
 * @brief Shared helpers for the standalone JWT examples.
 *
 * A static-only utility class: it fixes the issuer and audience every example
 * agrees on, reads key material from the environment (the examples never embed
 * it in source), and builds the issuers and consumers the demos share. It holds
 * no state and is safe to call from any thread.
 *
 * @par Usage
 * @code
 * if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_HMAC_KEY"_s))) {
 *    return;   // printed which variable to set
 * }
 * const JwtSecretKey key = ExampleSupport::hmacKey("JWT_EXAMPLE_HMAC_KEY"_s);
 * const String token = ExampleSupport::hmacIssuer(key, "example-key"_s)
 *                      .issue(ExampleSupport::exampleClaims());
 * ExampleSupport::reportVerified(ExampleSupport::hmacConsumer(key).consume(token));
 * // verified JWT subject: example-user
 * @endcode
 *
 * @since SCPP1.0
 */
class ExampleSupport final {
public:
   ExampleSupport() = delete;  // static helpers only

   /**
    * @brief Returns the issuer every example signs and requires.
    *
    * @return "https://issuer.example"
    *
    * @par Usage
    * @code
    * ExampleSupport::exampleIssuer();   // "https://issuer.example"
    * @endcode
    */
   static String exampleIssuer();

   /**
    * @brief Returns the audience every example signs and requires.
    *
    * @return "srishti-example-api"
    *
    * @par Usage
    * @code
    * ExampleSupport::exampleAudience();   // "srishti-example-api"
    * @endcode
    */
   static String exampleAudience();

   /**
    * @brief Reports whether every named environment variable is set.
    *
    * These examples never embed key material in source, so a key must come from
    * the environment. An unset variable means "not configured for this machine",
    * which is not a failure: the demo says what to set and exits cleanly, the way
    * the SMTP and SSH examples do.
    *
    * @param names the variables the example needs
    * @return true when all are set; otherwise false, after printing the missing names
    *
    * @par Usage
    * @code
    * if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_HMAC_KEY"_s))) {
    *    return;   // printed "Not configured; skipping. Set:" and the name
    * }
    * @endcode
    */
   static sbool configured(const Array<String>& names);

   /**
    * @brief Returns the value of an environment variable that must be set.
    *
    * @param name the variable to read
    * @return its non-empty value
    * @throws IllegalStateException if the variable is unset or empty
    *
    * @par Usage
    * @code
    * const String secret = ExampleSupport::requiredEnvironment("JWT_EXAMPLE_HMAC_KEY"_s);
    * // throws IllegalStateException when the variable is unset
    * @endcode
    */
   static String requiredEnvironment(const String& name);

   /**
    * @brief Creates an HMAC key from the UTF-8 bytes of an environment variable.
    *
    * @param environmentName the variable holding the shared secret
    * @return the secret key
    * @throws IllegalStateException if the variable is unset or empty
    *
    * @par Usage
    * @code
    * const JwtSecretKey key = ExampleSupport::hmacKey("JWT_EXAMPLE_HMAC_KEY"_s);
    * @endcode
    */
   static JwtSecretKey hmacKey(const String& environmentName);

   /**
    * @brief Returns the claims the examples issue: subject "example-user".
    *
    * @return the claims
    *
    * @par Usage
    * @code
    * ExampleSupport::exampleClaims().subject().get();   // "example-user"
    * @endcode
    */
   static JwtClaims exampleClaims();

   /**
    * @brief Builds an HS256 issuer with the example issuer, audience and a five-minute lifetime.
    *
    * @param key the shared secret to sign with
    * @param keyId the key id written to the token header
    * @return the issuer
    *
    * @par Usage
    * @code
    * const String compact = ExampleSupport::hmacIssuer(key, "hmac-current"_s)
    *                        .issue(ExampleSupport::exampleClaims());
    * @endcode
    */
   static JwtTokenIssuer hmacIssuer(const JwtSecretKey& key, const String& keyId);

   /**
    * @brief Builds an asymmetric issuer with key id "example-key", the example issuer and
    *        audience, and a five-minute lifetime.
    *
    * @param algorithm the signing algorithm
    * @param key the private key to sign with
    * @return the issuer
    *
    * @par Usage
    * @code
    * const String compact = ExampleSupport::privateKeyIssuer(JwtAlgorithm::ES256, privateKey)
    *                        .issue(ExampleSupport::exampleClaims());
    * @endcode
    */
   static JwtTokenIssuer privateKeyIssuer(JwtAlgorithm algorithm,
                                          const JwtPrivateKey& key);

   /**
    * @brief Builds an HS256-only consumer requiring the example issuer, audience and an
    *        expiration, with 30 seconds of clock skew.
    *
    * @param key the shared secret to verify with
    * @return the consumer
    *
    * @par Usage
    * @code
    * ExampleSupport::hmacConsumer(key).consume(compact);   // the verified token
    * // throws JwtException for a token signed with another key
    * @endcode
    */
   static JwtTokenConsumer hmacConsumer(const JwtSecretKey& key);

   /**
    * @brief Builds a consumer accepting only one asymmetric algorithm, requiring the example
    *        issuer, audience and an expiration, with 30 seconds of clock skew.
    *
    * RS256 verifies with RSA, PS256 with RSA-PSS, and any other algorithm with ECDSA.
    *
    * @param algorithm the only algorithm accepted
    * @param key the public key to verify with
    * @return the consumer
    *
    * @par Usage
    * @code
    * const JwtVerifiedToken verified =
    *    ExampleSupport::publicKeyConsumer(JwtAlgorithm::ES256, publicKey).consume(compact);
    * @endcode
    */
   static JwtTokenConsumer publicKeyConsumer(JwtAlgorithm algorithm,
                                             const JwtPublicKey& key);

   /**
    * @brief Prints the subject and algorithm of a verified token.
    *
    * @param verified the verified token to report
    *
    * @par Usage
    * @code
    * ExampleSupport::reportVerified(ExampleSupport::hmacConsumer(key).consume(compact));
    * // verified JWT subject: example-user
    * // verified algorithm: HS256
    * @endcode
    */
   static void reportVerified(const JwtVerifiedToken& verified);
};
} // namespace com::example::jwt::support
#endif  // COM_EXAMPLE_JWT_SUPPORT_EXAMPLESUPPORT_HPP
