# Authentication and authorization example programs (com::srishticpp::auth).
# Sources sit in their package folders under com/example/auth/; paths are
# relative to this directory, which srishti_example makes the include root.
#
# The authorization demo needs nothing beyond auth itself, so it is the module's
# entry point and always builds.
srishti_example(AuthAuthorizationDemo com/example/auth/authorization/AuthorizationDemo.cpp)

#
# The deployment demo is application-shaped: it authenticates users against a
# live PostgreSQL database and then drives a permission-gated SSH session, so it
# needs the PostgreSQL Client and SSH Client features on top of auth. An SDK
# installed without either still ships these sources (they belong to the auth
# feature), so skip the target rather than fail the whole examples project.
#
# Two package configs answer this question differently, so test both ways.
# The in-tree config publishes an imported target per module; the generated
# installer config exposes ordinary modules only through the aggregate
# SRISHTI_LIBS and creates no Srishti::postgres at all. Checking just the
# targets skipped this example on a complete installed SDK; checking just the
# archives misses a shared-library install. Either signal is enough.
#
# (The original guard tested SRISHTI_SDK_LIB_NAMES, which neither config
# defines, so it was always true and this example never built anywhere.)
set(_auth_have_postgres FALSE)
set(_auth_have_sshclient FALSE)
if(TARGET Srishti::postgres)
  set(_auth_have_postgres TRUE)
elseif(EXISTS "${SRISHTI_LIBRARY_DIR}/${CMAKE_STATIC_LIBRARY_PREFIX}srishticpppostgres${CMAKE_STATIC_LIBRARY_SUFFIX}")
  set(_auth_have_postgres TRUE)
endif()
if(TARGET Srishti::sshclient)
  set(_auth_have_sshclient TRUE)
elseif(EXISTS "${SRISHTI_LIBRARY_DIR}/${CMAKE_STATIC_LIBRARY_PREFIX}srishticppsshclient${CMAKE_STATIC_LIBRARY_SUFFIX}")
  set(_auth_have_sshclient TRUE)
endif()

if(NOT _auth_have_postgres OR NOT _auth_have_sshclient)
  message(STATUS "Skipping auth/com/example/auth/postgresdeployment: needs the postgres and "
                 "sshclient features (build it with srishtic instead)")
  return()
endif()

# Needs a live database and host via SRISHTI_POSTGRES_TEST_URL, SRISHTI_AUTH_*,
# SRISHTI_EXTERNAL_ACCESS_TOKEN and SRISHTI_SSH_DEMO_* and exits gracefully when
# they are unset.
srishti_example(AuthPostgresDeploymentDemo
                com/example/auth/postgresdeployment/PostgresDeploymentDemo.cpp
                com/example/auth/postgresdeployment/Argon2PasswordEncoder.cpp
                com/example/auth/postgresdeployment/DeploymentController.cpp
                com/example/auth/postgresdeployment/DeploymentService.cpp
                com/example/auth/postgresdeployment/DigestBearerAuthenticationProvider.cpp
                com/example/auth/postgresdeployment/PostgresPasswordAuthenticationProvider.cpp
                com/example/auth/postgresdeployment/UserAccount.cpp
                com/example/auth/postgresdeployment/UserAccountRepository.cpp)
