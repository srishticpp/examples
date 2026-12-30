# com::srishticpp::ssh -- SSH client transport, commands, shells, and tunnels.
# Every demo exits gracefully when its SRISHTI_SSH_DEMO_* environment variables
# are absent; none accepts a secret on the command line.
# Sources sit in their package tree, com/example/sshclient/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(SshPasswordCommandDemo  com/example/sshclient/commands/SshPasswordCommandDemo.cpp)
srishti_example(SshKeyCommandDemo       com/example/sshclient/commands/SshKeyCommandDemo.cpp)
srishti_example(SshStreamCommandDemo    com/example/sshclient/commands/SshStreamCommandDemo.cpp)
srishti_example(SshInteractiveShellDemo com/example/sshclient/shell/SshInteractiveShellDemo.cpp)
srishti_example(SshLocalForwardDemo     com/example/sshclient/tunneling/SshLocalForwardDemo.cpp)
srishti_example(SshJumpHostDemo         com/example/sshclient/tunneling/SshJumpHostDemo.cpp)
