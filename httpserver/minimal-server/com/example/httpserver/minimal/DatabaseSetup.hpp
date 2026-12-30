/*
 * Persistence composition root of the minimal server example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_DATABASESETUP_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_DATABASESETUP_HPP

#include "com/srishticpp/context/ApplicationContext.hpp"
#include "com/srishticpp/context/ApplicationContextBuilder.hpp"

namespace com::example::httpserver::minimal {
/// @cond INTERNAL
using namespace com::srishticpp::context;
/// @endcond

/**
 * @brief The example's persistence composition root.
 *
 * configure() registers everything database-related -- the pooled SQLite data
 * source, the schema, the pool shutdown lifecycle, the transaction
 * infrastructure, and the UserRepository and UserService beans -- into a
 * caller-owned ApplicationContextBuilder, so other setup code can add its own
 * beans to the same context before build(). seedDemoUsers() then populates the
 * demo rows through the built context. MinimalServer keeps only the HTTP
 * concerns; everything database-related lives here. The class is stateless and
 * cannot be instantiated.
 *
 * @par Usage
 * @code
 * ApplicationContextBuilder beans;
 * DatabaseSetup::configure(beans);
 * ApplicationContext context = beans.build();
 * DatabaseSetup::seedDemoUsers(context);   // users 1, 2 and 3 now exist
 * context.close();                         // closes the pool after its dependents
 * @endcode
 *
 * @since SCPP1.0
 */
class DatabaseSetup final {
public:
   DatabaseSetup() = delete;  // stateless: static configuration entry points only

   /**
    * @brief Registers the persistence beans into the caller's builder.
    *
    * Builds the pooled SQLite data source, creates the schema, and registers the
    * pool, its lifecycle, the transaction infrastructure, UserRepository and
    * UserService. The caller owns the builder: register further beans as needed,
    * then build() the context and close() it on shutdown so the pool closes
    * after every dependent bean.
    *
    * @param builder the builder to register the beans into
    * @return builder, for chaining
    *
    * @par Usage
    * @code
    * ApplicationContextBuilder beans;
    * DatabaseSetup::configure(beans).registerSingleton<UserController>();
    * ApplicationContext context = beans.build();
    * @endcode
    */
   static ApplicationContextBuilder& configure(ApplicationContextBuilder& builder);

   /**
    * @brief Seeds demo users 1, 2 and 3 through the context's UserService.
    *
    * The three saves join one outer transaction, so seeding is atomic.
    *
    * @param context a context built from a builder passed to configure()
    *
    * @par Usage
    * @code
    * DatabaseSetup::seedDemoUsers(context);
    * context.get<UserService>().findAll().size();   // 3
    * @endcode
    */
   static void seedDemoUsers(const ApplicationContext& context);
};
}  // namespace com::example::httpserver::minimal

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_DATABASESETUP_HPP
