# sshclient examples

## Module purpose

SSH client sessions, authentication and remote commands

## Required installation feature

Install the SDK with the `sshclient` feature selected; these examples are then staged under `<version>/examples/sshclient/`.

## Primary namespace

`com::srishticpp::ssh::client`

## Start here

[`com/example/sshclient/commands/SshPasswordCommandDemo.cpp`](com/example/sshclient/commands/SshPasswordCommandDemo.cpp) — Execute one buffered command with password authentication.

## Examples by capability

### commands

Run a single command on the remote host and collect its output.

- [`com/example/sshclient/commands/SshKeyCommandDemo.cpp`](com/example/sshclient/commands/SshKeyCommandDemo.cpp) — Execute one command with private-key authentication and strict host-key. _(needs a reachable server; needs credentials)_
- [`com/example/sshclient/commands/SshPasswordCommandDemo.cpp`](com/example/sshclient/commands/SshPasswordCommandDemo.cpp) — Execute one buffered command with password authentication. _(needs a reachable server; needs credentials)_
- [`com/example/sshclient/commands/SshStreamCommandDemo.cpp`](com/example/sshclient/commands/SshStreamCommandDemo.cpp) — Stream stdin, stdout, and stderr for one command. The two output streams are. _(needs a reachable server; needs credentials)_

### shell

Hold an interactive session open.

- [`com/example/sshclient/shell/SshInteractiveShellDemo.cpp`](com/example/sshclient/shell/SshInteractiveShellDemo.cpp) — Open a pseudo-terminal shell, send input, resize it, and drain both output. _(needs a reachable server; needs credentials)_

### tunneling

Forward ports and hop through jump hosts.

- [`com/example/sshclient/tunneling/SshJumpHostDemo.cpp`](com/example/sshclient/tunneling/SshJumpHostDemo.cpp) — Connect to an internal SSH server through an authenticated jump-host. _(needs a reachable server; needs credentials)_
- [`com/example/sshclient/tunneling/SshLocalForwardDemo.cpp`](com/example/sshclient/tunneling/SshLocalForwardDemo.cpp) — Send one payload through a loopback-only local SSH forward. The configured. _(needs a reachable server; needs credentials)_

## APIs demonstrated

`File`, `InputStream`, `Integer`, `OutputStream`, `SshClient`, `SshClientBuilder`, `SshCommand`, `SshCommandResult`, `SshException`, `SshHostKeyPolicy`, `SshJumpHostProxy`, `SshLocalPortForward`, `SshSecret`, `SshSession`, `SshShell`, `SshTerminalOptions`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`io`](../io/), [`lang`](../lang/), [`net`](../net/), `ssh`, [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/sshclient/commands/SshKeyCommandDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SSH_DEMO_COMMAND`, `SRISHTI_SSH_DEMO_HOST`, `SRISHTI_SSH_DEMO_KEY`, `SRISHTI_SSH_DEMO_KEY_PASSPHRASE`, `SRISHTI_SSH_DEMO_KNOWN_HOSTS`, `SRISHTI_SSH_DEMO_PORT`, `SRISHTI_SSH_DEMO_USER`.
- `com/example/sshclient/commands/SshPasswordCommandDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SSH_DEMO_COMMAND`, `SRISHTI_SSH_DEMO_HOST`, `SRISHTI_SSH_DEMO_PASSWORD`, `SRISHTI_SSH_DEMO_PORT`, `SRISHTI_SSH_DEMO_USER`.
- `com/example/sshclient/commands/SshStreamCommandDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SSH_DEMO_HOST`, `SRISHTI_SSH_DEMO_INPUT`, `SRISHTI_SSH_DEMO_PASSWORD`, `SRISHTI_SSH_DEMO_PORT`, `SRISHTI_SSH_DEMO_USER`.
- `com/example/sshclient/shell/SshInteractiveShellDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SSH_DEMO_HOST`, `SRISHTI_SSH_DEMO_PASSWORD`, `SRISHTI_SSH_DEMO_PORT`, `SRISHTI_SSH_DEMO_USER`.
- `com/example/sshclient/tunneling/SshJumpHostDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SSH_DEMO_COMMAND`, `SRISHTI_SSH_DEMO_HOST`, `SRISHTI_SSH_DEMO_JUMP_HOST`, `SRISHTI_SSH_DEMO_JUMP_PASSWORD`, `SRISHTI_SSH_DEMO_JUMP_PORT`, `SRISHTI_SSH_DEMO_JUMP_USER`, `SRISHTI_SSH_DEMO_PASSWORD`, `SRISHTI_SSH_DEMO_PORT`, `SRISHTI_SSH_DEMO_USER`.
- `com/example/sshclient/tunneling/SshLocalForwardDemo.cpp` — needs a reachable server, and credentials. Reads `SRISHTI_SSH_DEMO_FORWARD_HOST`, `SRISHTI_SSH_DEMO_FORWARD_PAYLOAD`, `SRISHTI_SSH_DEMO_FORWARD_PORT`, `SRISHTI_SSH_DEMO_HOST`, `SRISHTI_SSH_DEMO_PASSWORD`, `SRISHTI_SSH_DEMO_PORT`, `SRISHTI_SSH_DEMO_USER`.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target SshPasswordCommandDemo
../build/sshclient/SshPasswordCommandDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/sshclient/SshPasswordCommandDemo` becomes `../build/sshclient/Release/SshPasswordCommandDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/sshclient/commands/SshPasswordCommandDemo.cpp -o SshPasswordCommandDemo && ./SshPasswordCommandDemo
```
