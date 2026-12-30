// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti context: initialize and dispose beans with the container.
//
// A bean that implements InitializingBean gets afterPropertiesSet() once it is
// fully constructed AND injected -- which is why that work does not belong in
// the constructor, where the dependencies are not yet guaranteed to be usable.
//
// DisposableBean::destroy() runs at close(), in reverse dependency order, so a
// bean is always torn down before anything it depends on.
#include "com/example/context/Connection.hpp"

#include "com/srishticpp/context/ApplicationContext.hpp"
#include "com/srishticpp/context/ApplicationContextBuilder.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::context;
using namespace com::srishticpp::lang;

namespace com::example::context {

/**
 * @brief Builds a context around a lifecycle-aware bean and closes it, printing each callback.
 */
class BeanLifecycleDemo {
public:
   static void main(sunused const Array<String>& args) {
      System::out.println("building the context:"_s);
      ApplicationContext context = ApplicationContextBuilder()
                                   .registerSingleton<Connection>()
                                   .build();

      // The bean is live here -- afterPropertiesSet() has already run.
      const Connection connection = context.get<Connection>();
      System::out.println("  in use: "_s + connection.toString());

      System::out.println("closing the context:"_s);
      context.close();
      System::out.println("done"_s);
   }
};
} // namespace com::example::context

SRISHTI_MAIN(com::example::context::BeanLifecycleDemo)
