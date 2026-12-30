# sftpclient examples

## Module purpose

SFTP client for remote files over SSH

## Required installation feature

Install the SDK with the `sftpclient` feature selected; these examples are then staged under `<version>/examples/sftpclient/`.

## Primary namespace

`com::srishticpp::sftp`

## Start here

[`com/example/sftpclient/connection/QuickStartDemo.cpp`](com/example/sftpclient/connection/QuickStartDemo.cpp) — connect, inspect, and list a remote directory.

## Examples by capability

### authentication

Prove who the caller is before the request proceeds.

- [`com/example/sftpclient/authentication/KeyAuthDemo.cpp`](com/example/sftpclient/authentication/KeyAuthDemo.cpp) — key authentication and host-key verification. _(needs a reachable server; needs credentials)_

### connection

Open, inspect, and close a session.

- [`com/example/sftpclient/connection/QuickStartDemo.cpp`](com/example/sftpclient/connection/QuickStartDemo.cpp) — connect, inspect, and list a remote directory. _(needs a reachable server; needs credentials)_
- [`com/example/sftpclient/connection/SftpSharedSshSessionDemo.cpp`](com/example/sftpclient/connection/SftpSharedSshSessionDemo.cpp) — Open SFTP on a caller-owned SSH session. Closing the SFTP subsystem leaves. _(needs a reachable server; needs credentials)_

### directories

List and traverse remote directories.

- [`com/example/sftpclient/directories/DirectoryWalkDemo.cpp`](com/example/sftpclient/directories/DirectoryWalkDemo.cpp) — streaming directory traversal and remote file ops. _(needs a reachable server; needs credentials)_
- [`com/example/sftpclient/directories/SftpDirectoryStreamDemo.cpp`](com/example/sftpclient/directories/SftpDirectoryStreamDemo.cpp) — Iterate a remote directory without materializing its complete listing. _(needs a reachable server; needs credentials)_

### transfers

Upload and download files, with progress and resume.

- [`com/example/sftpclient/transfers/SftpDownloadDemo.cpp`](com/example/sftpclient/transfers/SftpDownloadDemo.cpp) — Download one remote file with staged local replacement. _(needs a reachable server; needs credentials)_
- [`com/example/sftpclient/transfers/SftpUploadDemo.cpp`](com/example/sftpclient/transfers/SftpUploadDemo.cpp) — Upload one local file with staged commit semantics. _(needs a reachable server; needs credentials)_
- [`com/example/sftpclient/transfers/UploadDownloadDemo.cpp`](com/example/sftpclient/transfers/UploadDownloadDemo.cpp) — transfers with progress, cancellation, and resume. _(needs a reachable server; needs credentials)_

## APIs demonstrated

`ArrayList`, `File`, `Files`, `Integer`, `SftpClient`, `SftpClientBuilder`, `SftpCommitMode`, `SftpConflictPolicy`, `SftpDirectoryEntry`, `SftpDirectoryStream`, `SftpException`, `SftpFileAttributes`, `SftpPath`, `SftpSession`, `SftpTransferCancelledException`, `SftpTransferOptions`, `SftpTransferResult`, `SshAuthenticationException`, `SshClient`, `SshClientBuilder`, `SshCommandResult`, `SshException`, `SshHostKeyException`, `SshHostKeyPolicy`, `SshSecret`, `StringBuilder`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`io`](../io/), `ssh`, [`sshclient`](../sshclient/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/sftpclient/authentication/KeyAuthDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_DIR`, `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_KEY`, `SRISHTI_SFTP_DEMO_KEY_PASSPHRASE`, `SRISHTI_SFTP_DEMO_KNOWN_HOSTS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_USER`.
- `com/example/sftpclient/connection/QuickStartDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_DIR`, `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_KEY`, `SRISHTI_SFTP_DEMO_PASS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_USER`.
- `com/example/sftpclient/connection/SftpSharedSshSessionDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_DIRECTORY`, `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_PASS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_USER`.
- `com/example/sftpclient/directories/DirectoryWalkDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_DIR`, `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_KEY`, `SRISHTI_SFTP_DEMO_PASS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_USER`.
- `com/example/sftpclient/directories/SftpDirectoryStreamDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_DIRECTORY`, `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_PASS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_USER`.
- `com/example/sftpclient/transfers/SftpDownloadDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_LOCAL`, `SRISHTI_SFTP_DEMO_PASS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_REMOTE`, `SRISHTI_SFTP_DEMO_USER`.
- `com/example/sftpclient/transfers/SftpUploadDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_LOCAL`, `SRISHTI_SFTP_DEMO_PASS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_REMOTE`, `SRISHTI_SFTP_DEMO_USER`.
- `com/example/sftpclient/transfers/UploadDownloadDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SFTP_DEMO_DIR`, `SRISHTI_SFTP_DEMO_HOST`, `SRISHTI_SFTP_DEMO_KEY`, `SRISHTI_SFTP_DEMO_PASS`, `SRISHTI_SFTP_DEMO_PORT`, `SRISHTI_SFTP_DEMO_USER`.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target SftpQuickStartDemo
../build/sftpclient/SftpQuickStartDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/sftpclient/SftpQuickStartDemo` becomes `../build/sftpclient/Release/SftpQuickStartDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/sftpclient/connection/QuickStartDemo.cpp -o SftpQuickStartDemo && ./SftpQuickStartDemo
```
