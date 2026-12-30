#!/usr/bin/env bash
# Generates the TLS certificate the minimal-server example uses for HTTPS + HTTP/3.
#
#   * If mkcert is installed, it produces a LOCALLY-TRUSTED certificate (mkcert
#     installs a local CA into the system/browser trust stores). Browsers then
#     accept it without a warning AND will use HTTP/3 over it.
#   * Otherwise it falls back to a self-signed openssl certificate. Browsers accept
#     that after a warning but will NOT use HTTP/3 with it (QUIC requires a trusted
#     cert), so curl/HTTP-2 still work but the browser stays on HTTP/2.
#
# DEMO ONLY -- never use a cert generated like this in production.
# Output (next to this script): fullchain.pem (certificate) + privkey.pem (key).
set -euo pipefail
cd "$(dirname "$0")"

if command -v mkcert >/dev/null 2>&1; then
  echo "mkcert found -- generating a locally-trusted certificate (HTTP/3 works in browsers)."
  # Idempotent; trusting the CA in the OS keychain may prompt for your password. If it
  # cannot (e.g. non-interactive), the cert is still generated -- run `mkcert -install`
  # yourself afterwards so browsers trust it.
  mkcert -install || echo "  NOTE: 'mkcert -install' did not complete -- run it yourself to trust the CA."
  mkcert -cert-file fullchain.pem -key-file privkey.pem localhost 127.0.0.1 ::1
else
  echo "mkcert not found -- generating a self-signed certificate with openssl."
  echo "  Browsers accept it after a warning but will NOT use HTTP/3 with it."
  echo "  For browser HTTP/3, install mkcert and re-run: https://github.com/FiloSottile/mkcert"
  openssl req -x509 -newkey rsa:2048 -sha256 -days 365 -nodes \
    -keyout privkey.pem -out fullchain.pem \
    -subj "/CN=localhost" \
    -addext "subjectAltName=DNS:localhost,DNS:localhost.localdomain,IP:127.0.0.1,IP:::1"
fi

chmod 600 privkey.pem
chmod 644 fullchain.pem
echo "Wrote $(pwd)/fullchain.pem and privkey.pem."
