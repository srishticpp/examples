# com::srishticpp::mail::smtp -- outbound transactional email.
# LoopbackDemo is fully self-contained (in-process mini SMTP server on a
# loopback socket). The other demos talk to a real SMTP server configured via
# SRISHTI_SMTP_DEMO_* environment variables and exit gracefully when unset.
# Sources sit in their package tree, com/example/smtpclient/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(SmtpQuickStartDemo      com/example/smtpclient/quickstart/QuickStartDemo.cpp)
srishti_example(SmtpLoopbackDemo        com/example/smtpclient/quickstart/LoopbackDemo.cpp)
srishti_example(SmtpHtmlEmailDemo       com/example/smtpclient/content/HtmlEmailDemo.cpp)
srishti_example(SmtpUtf8EmailDemo       com/example/smtpclient/content/Utf8EmailDemo.cpp)
srishti_example(SmtpAttachmentDemo      com/example/smtpclient/content/AttachmentDemo.cpp)
srishti_example(SmtpImplicitTlsAuthDemo com/example/smtpclient/security/ImplicitTlsAuthDemo.cpp)
