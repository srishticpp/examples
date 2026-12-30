// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti cache: create a named cache and store values in it.
//
// The API follows JCache (JSR-107): a CachingProvider hands out a CacheManager,
// the manager owns named Cache instances, and a Configuration describes each
// cache's key and value types. Going through the provider -- rather than
// constructing a cache directly -- is what lets the same application code run
// against an in-process cache or a distributed one.
#include "com/srishticpp/cache/Cache.hpp"
#include "com/srishticpp/cache/CacheManager.hpp"
#include "com/srishticpp/cache/Caching.hpp"
#include "com/srishticpp/cache/configuration/MutableConfiguration.hpp"
#include "com/srishticpp/cache/spi/CachingProvider.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::cache;
using namespace com::srishticpp::cache::configuration;
using namespace com::srishticpp::lang;

namespace com::example::cache {

class BasicCacheDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Non-const: createCache() and destroyCache() mutate the manager.
      SafePointer<CacheManager> manager =
         Caching::getCachingProvider()->getCacheManager();

      // The configuration carries the key and value types, so the cache is
      // type-checked rather than a map of Object.
      MutableConfiguration<String, Integer> configuration;
      // The key and value types are named explicitly: they cannot be deduced
      // from MutableConfiguration, which derives from Configuration<K, V>.
      // The handle is non-const because put()/remove() mutate the cache.
      SafePointer<Cache<String, Integer> > cache =
         manager->createCache<String, Integer>("users"_s, configuration);

      cache->put("active"_s, Integer(3_si));
      System::out.println("active        = "_s + cache->get("active"_s));

      // putIfAbsent reports whether it actually inserted, so a caller can tell
      // "I populated it" from "someone else already had".
      System::out.println("putIfAbsent   = "_s +
                          cache->putIfAbsent("active"_s, Integer(4_si)));
      System::out.println("still         = "_s + cache->get("active"_s));

      System::out.println("containsKey   = "_s + cache->containsKey("active"_s));
      System::out.println("remove        = "_s + cache->remove("active"_s));
      System::out.println("containsKey   = "_s + cache->containsKey("active"_s));

      // The manager owns the cache; destroying it releases the resources.
      manager->destroyCache("users"_s);
   }
};
} // namespace com::example::cache

SRISHTI_MAIN(com::example::cache::BasicCacheDemo)
