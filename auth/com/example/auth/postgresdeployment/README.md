# PostgreSQL-authenticated SSH deployment

This application-shaped example keeps `auth` backend-neutral while composing
PostgreSQL, Argon2id, bearer authentication, scoped authorization, and SSH at
the application layer.

The data model is in `schema.sql`: `users`, `roles`, `permissions`,
`user_roles`, and `role_permissions`. Store passwords as Argon2id PHC strings;
never store plaintext passwords. A deployment account needs the
`deployment.create` permission, normally granted through a `DEPLOYER` role.

The executable contains the four application classes from the use case:

- `UserAccountRepository` loads one credential-free account snapshot and its
  authorities from PostgreSQL.
- `PostgresPasswordAuthenticationProvider` checks account status and delegates
  the stored Argon2id hash comparison to `PasswordEncoder`.
- `DeploymentController` reads `AuthenticationContext` and requires
  `deployment.create` before calling the service.
- `DeploymentService` opens an SSH-agent-authenticated session and executes the
  requested deployment command.

The complete request lifecycle is:

```text
username/password -> PostgreSQL provider -> password match -> Authentication
-> external token issuer -> later bearer credentials -> token verification
-> AuthenticationContext -> deployment.create check -> SSH deployment
```

This demo models an externally issued opaque access token by authenticating its
configured value once with a process-local HMAC key. Only the keyed tag is retained. Replace that
small verifier with the issuer's signature/introspection client in a real
service. The `Authentication` produced by verification contains identity and
authorities, never the bearer token or password hash.

Build it with the rest of the installed SDK examples. To run it, apply
`schema.sql`, seed a user/role/permission assignment, then set:

```sh
export SRISHTI_POSTGRES_TEST_URL='sdbc:postgresql://localhost/app?user=app&password=...'
export SRISHTI_AUTH_USERNAME='deployer'
export SRISHTI_AUTH_PASSWORD='...'
export SRISHTI_EXTERNAL_ACCESS_TOKEN='...'
export SRISHTI_SSH_DEMO_HOST='deploy.example'
export SRISHTI_SSH_DEMO_USER='automation'
export SRISHTI_SSH_DEMO_COMMAND='./deploy.sh'
```

The access token and password are read from the environment only to keep the
example self-contained. Production applications should receive the password
over TLS, receive the bearer token in the HTTP Authorization header, use a
secret manager where applicable, and enforce a pinned/managed known-hosts
policy rather than the demo's `ACCEPT_NEW` policy.
