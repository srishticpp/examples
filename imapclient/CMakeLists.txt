# IMAP client example programs (com::srishticpp::mail::imap).
#
# Sources sit in their package tree, com/example/imapclient/..., as a Java
# class sits in its package; paths are relative to this directory, the include
# root.
#
# DiagnosticCliDemo is a small "simap" diagnostic tool that talks to a
# real IMAP server configured via SRISHTI_IMAP_CLI_* environment
# variables and exits gracefully when they are unset.
#
# The remaining examples share ImapExampleSupport and TagGenerator (a tagged
# command/response exchange); the connect examples also read DemoConfig, the
# SRISHTI_IMAP_DEMO_* environment (never argv), and exit gracefully when it is
# unset. ImapClientTourDemo and ReadOnlyAgentDemo are fully self-contained and
# need no configuration:
#   * ConnectTlsDemo       implicit TLS connect + LOGIN
#   * ConnectOAuthDemo     TLS connect + XOAUTH2 bearer-token authentication
#   * ImapClientTourDemo   loopback tour: list, search, read (BODY.PEEK),
#                          mark read, download attachment, move, sync, IDLE
#   * ReadOnlyAgentDemo    read-only MailAccessPolicy for agent access
srishti_example(ImapDiagnosticCliDemo com/example/imapclient/DiagnosticCliDemo.cpp)
srishti_example(ImapConnectTlsDemo
                com/example/imapclient/ConnectTlsDemo.cpp
                com/example/imapclient/DemoConfig.cpp
                com/example/imapclient/ImapExampleSupport.cpp
                com/example/imapclient/TagGenerator.cpp)
srishti_example(ImapConnectOAuthDemo
                com/example/imapclient/ConnectOAuthDemo.cpp
                com/example/imapclient/DemoConfig.cpp
                com/example/imapclient/EnvTokenProvider.cpp
                com/example/imapclient/ImapExampleSupport.cpp
                com/example/imapclient/TagGenerator.cpp)
srishti_example(ImapClientTourDemo
                com/example/imapclient/ImapClientTourDemo.cpp
                com/example/imapclient/ImapExampleSupport.cpp
                com/example/imapclient/TagGenerator.cpp)
srishti_example(ImapReadOnlyAgentDemo com/example/imapclient/ReadOnlyAgentDemo.cpp)
