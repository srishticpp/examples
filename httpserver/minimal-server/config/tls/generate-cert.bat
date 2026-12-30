@echo off
REM Generates the TLS certificate the minimal-server example uses for HTTPS + HTTP/3.
REM
REM   * If mkcert is installed, it produces a LOCALLY-TRUSTED certificate (mkcert
REM     installs a local CA into the Windows/browser trust stores). Browsers then
REM     accept it without a warning AND will use HTTP/3 over it.
REM   * Otherwise it falls back to a self-signed openssl certificate (requires
REM     openssl on PATH, e.g. Git for Windows). Browsers accept that after a warning
REM     but will NOT use HTTP/3 with it (QUIC requires a trusted cert).
REM
REM DEMO ONLY -- never use a cert generated like this in production.
REM Output (next to this script): fullchain.pem (certificate) + privkey.pem (key).
setlocal EnableDelayedExpansion
cd /d "%~dp0"

where mkcert >nul 2>nul
if !errorlevel!==0 (
  echo mkcert found -- generating a locally-trusted certificate ^(HTTP/3 works in browsers^).
  REM Trusting the CA may require elevation; if it fails, run "mkcert -install" yourself.
  mkcert -install
  mkcert -cert-file fullchain.pem -key-file privkey.pem localhost 127.0.0.1 ::1
  if errorlevel 1 goto :fail
) else (
  set "OPENSSL_EXE=openssl"

  if exist "%ProgramFiles%\Git\usr\bin\openssl.exe" (
    set "OPENSSL_EXE=%ProgramFiles%\Git\usr\bin\openssl.exe"
    if exist "%ProgramFiles%\Git\usr\ssl\openssl.cnf" (
      set "OPENSSL_CONF=%ProgramFiles%\Git\usr\ssl\openssl.cnf"
    )
  ) else (
    where openssl >nul 2>nul
    if errorlevel 1 goto :missing_dependency
  )

  echo mkcert not found -- generating a self-signed certificate with OpenSSL.
  echo   Browsers accept it after a warning but will NOT use HTTP/3 with it.
  echo   For browser HTTP/3, install mkcert and re-run: https://github.com/FiloSottile/mkcert
  "!OPENSSL_EXE!" req -x509 -newkey rsa:2048 -sha256 -days 365 -nodes ^
    -keyout privkey.pem -out fullchain.pem ^
    -subj "/CN=localhost" ^
    -addext "subjectAltName=DNS:localhost,DNS:localhost.localdomain,IP:127.0.0.1,IP:::1"
  if errorlevel 1 goto :fail
)

echo Wrote %cd%\fullchain.pem and privkey.pem.
endlocal
exit /b 0

:missing_dependency
echo ERROR: Neither mkcert nor OpenSSL was found.
echo Install mkcert ^(recommended for locally trusted HTTP/3 testing^) or Git for Windows.
exit /b 1

:fail
echo Failed to generate certificate.
exit /b 1
