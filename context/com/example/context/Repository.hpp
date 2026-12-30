/*
 * Leaf bean of the application context examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_CONTEXT_REPOSITORY_HPP
#define COM_EXAMPLE_CONTEXT_REPOSITORY_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::context {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A leaf bean: it depends on nothing, so the container can build it
 *        first and hand it to whoever needs it.
 *
 * It holds no state, so every copy behaves the same and it is safe to share
 * between threads.
 *
 * @par Usage
 * @code
 * ApplicationContext context = ApplicationContextBuilder()
 *                              .registerSingleton<Repository>()
 *                              .build();
 * context.get<Repository>().find("42"_s);   // "row(42)"
 * context.close();
 * @endcode
 *
 * @since SCPP1.0
 */
class Repository : public DefaultObject {
public:

   /**
    * @brief Creates the repository; the container calls this no-argument constructor.
    */
   Repository() = default;

   /**
    * @brief Looks up a row by id.
    *
    * @param id the id to look up
    * @return a description of the row, "row(<id>)"
    *
    * @par Usage
    * @code
    * Repository repository;
    * repository.find("42"_s);   // "row(42)"
    * @endcode
    */
   String find(const String& id) const;
};
} // namespace com::example::context

#endif // COM_EXAMPLE_CONTEXT_REPOSITORY_HPP
