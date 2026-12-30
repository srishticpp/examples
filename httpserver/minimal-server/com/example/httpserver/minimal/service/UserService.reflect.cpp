/*
 * Reflection registration making UserService a container bean.
 * It registers when the program loads; nothing includes it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/example/httpserver/minimal/service/UserService.hpp"

using com::example::httpserver::minimal::repository::UserRepository;
using com::example::httpserver::minimal::service::UserService;
using com::srishticpp::sdbc::context::TransactionTemplate;

SR_CLASS(UserService,
   SR_CONSTRUCTOR((UserRepository, TransactionTemplate),
      SA_Param(0, "users"),
      SA_Param(1, "transactions")));
