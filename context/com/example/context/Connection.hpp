/*
 * Lifecycle-aware bean of the application context examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_CONTEXT_CONNECTION_HPP
#define COM_EXAMPLE_CONTEXT_CONNECTION_HPP

#include "com/srishticpp/context/DisposableBean.hpp"
#include "com/srishticpp/context/InitializingBean.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::context {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using ::com::srishticpp::context::DisposableBean;
using ::com::srishticpp::context::InitializingBean;
/// @endcond

/**
 * @brief A bean that participates in the container lifecycle.
 *
 * afterPropertiesSet() runs once the bean is fully constructed and injected;
 * destroy() runs when the context closes, in reverse dependency order.
 * Each callback prints one line to System::out.
 *
 * @par Usage
 * @code
 * ApplicationContext context = ApplicationContextBuilder()
 *                              .registerSingleton<Connection>()
 *                              .build();   // prints "  Connection: opened"
 * context.close();                         // prints "  Connection: closed"
 * @endcode
 *
 * @since SCPP1.0
 */
class Connection : public DefaultObject,
   public InitializingBean,
   public DisposableBean {
public:

   /**
    * @brief Creates the connection; the container calls this no-argument constructor.
    */
   Connection() = default;

   /**
    * @brief Opens the connection once the container has finished building the bean.
    *
    * @par Usage
    * @code
    * ApplicationContext context = ApplicationContextBuilder()
    *                              .registerSingleton<Connection>()
    *                              .build();   // calls afterPropertiesSet(): "  Connection: opened"
    * @endcode
    */
   void afterPropertiesSet() override;

   /**
    * @brief Closes the connection when the context closes.
    *
    * @par Usage
    * @code
    * context.close();   // calls destroy(): "  Connection: closed"
    * @endcode
    */
   void destroy() override;
};
} // namespace com::example::context

#endif // COM_EXAMPLE_CONTEXT_CONNECTION_HPP
