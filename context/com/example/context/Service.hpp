/*
 * Constructor-injected bean of the application context examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_CONTEXT_SERVICE_HPP
#define COM_EXAMPLE_CONTEXT_SERVICE_HPP

#include "com/example/context/Repository.hpp"

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::context {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A bean whose constructor declares its dependency.
 *
 * The container reads the constructor through reflection, so the dependency is
 * expressed once -- in the signature -- rather than in a separate wiring file.
 * It keeps the injected repository and never changes it, so copies, which
 * share one state, are safe to use from several threads.
 *
 * @par Usage
 * @code
 * // Registration order does not matter: the container builds Repository first.
 * ApplicationContext context = ApplicationContextBuilder()
 *                              .registerSingleton<Service>()
 *                              .registerSingleton<Repository>()
 *                              .build();
 * context.get<Service>().handle("42"_s);   // "service -> row(42)"
 * context.close();
 * @endcode
 *
 * @since SCPP1.0
 */
class Service : public DefaultObject {
public:

   /**
    * @brief Creates the service; the container injects the repository.
    *
    * @param repository the repository the service reads from
    *
    * @par Usage
    * @code
    * const Repository repository;
    * Service service(repository);
    * service.handle("7"_s);   // "service -> row(7)"
    * @endcode
    */
   explicit Service(const Repository& repository);

   /**
    * @brief Handles a request for an id by reading it from the repository.
    *
    * @param id the id to handle
    * @return "service -> " followed by the repository's answer
    *
    * @par Usage
    * @code
    * context.get<Service>().handle("42"_s);   // "service -> row(42)"
    * @endcode
    */
   String handle(const String& id) const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::context

#endif // COM_EXAMPLE_CONTEXT_SERVICE_HPP
