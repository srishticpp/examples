# com::srishticpp::mail -- the provider-neutral email model and mailbox
# contracts. It sends nothing: smtpclient sends, imapclient reads, and both
# speak these types.
# Sources sit in their package tree, com/example/mail/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(MailEmailMessageDemo com/example/mail/EmailMessageDemo.cpp)
