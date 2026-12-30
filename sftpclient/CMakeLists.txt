# com::srishticpp::sftp -- SFTP file transfer over an SSH session.
# All demos talk to a real SFTP server configured via SRISHTI_SFTP_DEMO_*
# environment variables and exit gracefully when they are unset:
#   SRISHTI_SFTP_DEMO_HOST / _PORT / _USER / _PASS / _KEY / _DIR
#   KeyAuthDemo also reads _KEY_PASSPHRASE / _KNOWN_HOSTS
# Sources sit in their package tree, com/example/sftpclient/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(SftpQuickStartDemo        com/example/sftpclient/connection/QuickStartDemo.cpp)
srishti_example(SftpSharedSshSessionDemo  com/example/sftpclient/connection/SftpSharedSshSessionDemo.cpp)
srishti_example(SftpKeyAuthDemo           com/example/sftpclient/authentication/KeyAuthDemo.cpp)
srishti_example(SftpUploadDownloadDemo    com/example/sftpclient/transfers/UploadDownloadDemo.cpp)
srishti_example(SftpUploadDemo            com/example/sftpclient/transfers/SftpUploadDemo.cpp)
srishti_example(SftpDownloadDemo          com/example/sftpclient/transfers/SftpDownloadDemo.cpp)
srishti_example(SftpDirectoryWalkDemo     com/example/sftpclient/directories/DirectoryWalkDemo.cpp)
srishti_example(SftpDirectoryStreamDemo   com/example/sftpclient/directories/SftpDirectoryStreamDemo.cpp)
