// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: snapshot iteration with CopyOnWriteArrayList.
//
// CopyOnWriteArrayList mirrors java.util.concurrent.CopyOnWriteArrayList: every
// mutation copies the backing array, so an Iterator walks a stable snapshot
// taken when it was created and never throws ConcurrentModificationException.
// That makes it ideal for read-mostly, occasionally-updated shared state such as
// listener lists -- writers are expensive, but readers need no locking.
#include "com/srishticpp/collection/CopyOnWriteArrayList.hpp"
#include "com/srishticpp/collection/Iterator.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::collection::lists {

class CopyOnWriteArrayListDemo {
public:
   static void main(sunused const Array<String>& args) {
      CopyOnWriteArrayList<String> listeners;

      listeners.add("logger"_s);
      listeners.add("metrics"_s);

      // Take an iterator now; it captures a snapshot of the current two elements.
      Iterator<String> snapshot = listeners.iterator();

      // Mutate the list AFTER the iterator was created. addIfAbsent() skips dups.
      listeners.add("audit"_s);
      listeners.addIfAbsent("logger"_s); // already present -> no-op

      // The snapshot still reflects the original two elements, unaffected by the add.
      String seen;
      while (snapshot.hasNext()) {
         seen = seen + " "_s + snapshot.next();
      }
      System::out.println("snapshot saw ="_s + seen);
      System::out.println("live size    = "_s + listeners.size());
   }
};
} // namespace com::example::collection::lists

SRISHTI_MAIN(com::example::collection::lists::CopyOnWriteArrayListDemo)
