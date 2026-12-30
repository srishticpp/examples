/*
 * Constructor-injected bean of the application context examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/context/Service.hpp"

namespace com::example::context {

struct Service::Data {
   Repository dRepository;

   explicit Data(const Repository& repository) : dRepository(repository) {
   }
};

Service::Service(const Repository& repository) : mData(SafePointer<Data>::create(repository)) {
}

String Service::handle(const String& id) const {
   return("service -> "_s + mData->dRepository.find(id));
}
} // namespace com::example::context
