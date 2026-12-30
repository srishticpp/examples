// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Collects log messages so a demo can wait for a supervisor event.
#include "com/example/httpserver/workers/LogWatch.hpp"

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/LockGuard.hpp"
#include "com/srishticpp/lang/Mutex.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {
struct LogWatch::Data {
   // mutable: awaitMessage() is const but must lock to read the messages.
   mutable Mutex        dMutex;
   DynamicArray<String> dMessages;
};

LogWatch::LogWatch() : mData(SafePointer<Data>::create()) {
}

void LogWatch::publish(const LogRecord& record) {
   LockGuard guard(mData->dMutex, "LogWatch::publish");

   mData->dMessages.add(record.message());
}

void LogWatch::flush() {
}

void LogWatch::close() {
}

String LogWatch::awaitMessage(const String& fragment, slong timeoutMillis) const {
   const slong deadline = System::currentTimeMillis() + timeoutMillis;

   while (System::currentTimeMillis() < deadline) {
      {
         LockGuard guard(mData->dMutex, "LogWatch::awaitMessage");
         for (sint i = 0_si; i < mData->dMessages.size(); ++i) {
            if (mData->dMessages[i].contains(fragment)) {
               return(mData->dMessages[i]);
            }
         }
      }
      Thread::sleep(50_sl);
   }
   return(String::SNULL);
}
} // namespace com::example::httpserver::workers
