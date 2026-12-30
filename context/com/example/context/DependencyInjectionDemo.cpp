// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti context: let the container construct your object graph.
//
// You register the types; the container works out the order. A bean declares
// what it needs in its constructor, and the constructor is visible through
// reflection (SR_CLASS / SR_CONSTRUCTOR), so there is no separate wiring file
// to keep in step with the code.
//
// Beans are singletons by default: ask twice, get the same instance.
#include "com/example/context/Service.hpp"
#include "com/example/context/Repository.hpp"

#include "com/srishticpp/context/ApplicationContext.hpp"
#include "com/srishticpp/context/ApplicationContextBuilder.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::context;
using namespace com::srishticpp::lang;

namespace com::example::context {

/**
 * @brief Lets the container build a Service and the Repository it depends on.
 */
class DependencyInjectionDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Registration order does not matter: Service needs Repository, and the
      // container builds Repository first regardless of the order here.
      ApplicationContext context = ApplicationContextBuilder()
                                   .registerSingleton<Service>()
                                   .registerSingleton<Repository>()
                                   .build();

      const Service service = context.get<Service>();

      System::out.println(service.handle("42"_s));

      // Bean names are derived from the type, so a bean can also be found by
      // name -- useful for diagnostics and for configuration that names beans.
      System::out.println("beans        = "_s + context.getBeanNames().length());
      System::out.println("has service  = "_s + context.containsBean("service"_s));
      System::out.println("has repo     = "_s + context.containsBean("repository"_s));

      // Closing releases the beans in reverse dependency order.
      context.close();
   }
};
} // namespace com::example::context

SRISHTI_MAIN(com::example::context::DependencyInjectionDemo)
