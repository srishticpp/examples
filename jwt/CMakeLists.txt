# com::srishticpp::jwt -- issuing, parsing, verifying, and validating signed
# compact JSON Web Tokens. All demos are offline and deterministic: keys are
# generated in-process or read from the environment, never from disk or a
# network JWKS endpoint.
#
# Every example lives in its package tree, com/example/jwt/<capability>/...,
# as a Java class lives in its package; paths here are relative to this
# directory, which srishti_example makes the include root.

srishti_example(JwtTokenDemo  com/example/jwt/tokens/TokenDemo.cpp)
srishti_example(JwtHeaderDemo com/example/jwt/tokens/HeaderDemo.cpp)
srishti_example(JwtClaimsDemo com/example/jwt/tokens/ClaimsDemo.cpp)
srishti_example(JwtParserDemo com/example/jwt/tokens/ParserDemo.cpp)

srishti_example(JwtHs256IssueVerifyDemo com/example/jwt/signing/Hs256IssueVerifyDemo.cpp
                com/example/jwt/support/ExampleSupport.cpp)
srishti_example(JwtRs256IssueVerifyDemo com/example/jwt/signing/Rs256IssueVerifyDemo.cpp
                com/example/jwt/support/ExampleSupport.cpp)
srishti_example(JwtPs256IssueVerifyDemo com/example/jwt/signing/Ps256IssueVerifyDemo.cpp
                com/example/jwt/support/ExampleSupport.cpp)
srishti_example(JwtEs256IssueVerifyDemo com/example/jwt/signing/Es256IssueVerifyDemo.cpp
                com/example/jwt/support/ExampleSupport.cpp)

srishti_example(JwtClaimsValidationDemo
                com/example/jwt/validation/ClaimsValidationDemo.cpp
                com/example/jwt/support/ExampleSupport.cpp)
srishti_example(JwtCustomClaimValidatorDemo
                com/example/jwt/validation/CustomClaimValidatorDemo.cpp
                com/example/jwt/validation/TenantValidator.cpp
                com/example/jwt/support/ExampleSupport.cpp)

srishti_example(JwtKeyRotationDemo com/example/jwt/keys/KeyRotationDemo.cpp
                com/example/jwt/support/ExampleSupport.cpp)
srishti_example(JwtLocalJwksDemo   com/example/jwt/keys/LocalJwksDemo.cpp
                com/example/jwt/support/ExampleSupport.cpp)

srishti_example(JwtTokenIssuerDemo   com/example/jwt/integration/TokenIssuerDemo.cpp)
srishti_example(JwtTokenConsumerDemo com/example/jwt/integration/TokenConsumerDemo.cpp)

# These integration examples remain part of the JWT example group, but are
# available only when their additional SDK modules are installed.
if(EXISTS "${SRISHTI_INCLUDE_DIR}/com/srishticpp/auth/AuthenticationProvider.hpp")
  srishti_example(JwtAuthProviderAdapterDemo
                  com/example/jwt/integration/AuthProviderAdapterDemo.cpp
                  com/example/jwt/integration/JwtBearerAuthenticationProvider.cpp
                  com/example/jwt/support/ExampleSupport.cpp)
endif()

if(EXISTS "${SRISHTI_INCLUDE_DIR}/com/srishticpp/auth/AuthenticationProvider.hpp" AND
   EXISTS "${SRISHTI_INCLUDE_DIR}/com/srishticpp/http/server/BearerAuthenticationFilter.hpp")
  srishti_example(JwtHttpBearerAuthDemo
                  com/example/jwt/integration/HttpBearerAuthDemo.cpp
                  com/example/jwt/integration/JwtBearerAuthenticationProvider.cpp
                  com/example/jwt/support/ExampleSupport.cpp)
endif()
