# com::srishticpp::messaging -- broker-neutral message, destination, producer,
# consumer, subscription and transaction contracts. The module ships no broker;
# a provider adapter supplies the transport, so these examples stay in the
# message model and need nothing running.
srishti_example(MessagingMessageModelDemo com/example/messaging/MessageModelDemo.cpp)
