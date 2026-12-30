# com::srishticpp::event -- strongly typed in-process application events.
# Every demo is self-contained: no broker, no network, no configuration.
#
# Every example lives in its package tree, com/example/event/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(EventPublishSubscribeDemo com/example/event/PublishSubscribeDemo.cpp
                                          com/example/event/OrderCreated.cpp)
srishti_example(EventFilteredSubscriptionDemo com/example/event/FilteredSubscriptionDemo.cpp
                                              com/example/event/PaymentReceived.cpp)
srishti_example(EventListenerPriorityDemo com/example/event/ListenerPriorityDemo.cpp
                                          com/example/event/ConfigurationChanged.cpp)
srishti_example(EventErrorHandlingDemo com/example/event/ErrorHandlingDemo.cpp
                                       com/example/event/UserRegistered.cpp
                                       com/example/event/ReportingErrorHandler.cpp)
srishti_example(EventAsyncPublishDemo com/example/event/AsyncPublishDemo.cpp
                                      com/example/event/ReportRequested.cpp)
