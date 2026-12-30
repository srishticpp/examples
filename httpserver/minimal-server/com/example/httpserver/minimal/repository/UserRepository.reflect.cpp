/*
 * Reflection registration making UserRepository a container bean.
 * It registers when the program loads; nothing includes it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/example/httpserver/minimal/repository/UserRepository.hpp"

using com::example::httpserver::minimal::repository::UserRepository;
using com::srishticpp::sdbc::context::TransactionalEntityManager;

SR_CLASS(UserRepository,
   SR_CONSTRUCTOR((TransactionalEntityManager),
      SA_Param(0, "entities")));
