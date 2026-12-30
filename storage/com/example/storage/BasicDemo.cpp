// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti storage: put an object, get it back, using the in-memory provider.
//
// ObjectStorage is provider-neutral: the same StorageKey/StoredObject calls
// work against a cloud bucket, a local directory, or -- as here --
// InMemoryObjectStorage, which needs no configuration and no credentials.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/storage/StorageKey.hpp"
#include "com/srishticpp/storage/StoredObject.hpp"
#include "com/srishticpp/storage/memory/InMemoryObjectStorage.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::storage;
using namespace com::srishticpp::storage::memory;

namespace com::example::storage {

class BasicDemo {
public:
   static void main(sunused const Array<String>& args) {
      InMemoryObjectStorage storage;
      const StorageKey      key("reports/summary.txt"_s);

      storage.put(key, "ready"_s.getBytes());
      System::out.println("stored   : "_s + key.value());

      const StoredObject object = storage.get(key);
      System::out.println("retrieved: "_s + object.bytes().length() + " bytes"_s);
   }
};
} // namespace com::example::storage

SRISHTI_MAIN(com::example::storage::BasicDemo)
