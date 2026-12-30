// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/integration/UnifiedLogOutput.hpp"

#include <os/log.h>

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/LockGuard.hpp"
#include "com/srishticpp/lang/Mutex.hpp"
#include "com/srishticpp/lang/OutputStream.hpp"
#include "com/srishticpp/lang/PrintWriter.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::integration {

namespace {

// An OutputStream of the application's own: it collects bytes and writes one log entry per
// line. The sink is held by SafePointer and handed to a PrintWriter, which prints to that
// very object, so these overrides run; System::setOut() then takes the PrintWriter.
class UnifiedLogStream final : public OutputStream {
public:
   UnifiedLogStream(os_log_t log, os_log_type_t type) : OutputStream(), mLog(log), mType(type) {
   }

   using OutputStream::write;

   void write(sint b) override {
      LockGuard guard(mMutex);

      append(static_cast<schar>(b));
   }

   void write(const Array<subyte>& buf, sint off, sint len) override {
      LockGuard guard(mMutex);

      for (sint i = 0_si; i < len; ++i) {
         append(static_cast<schar>(buf[off + i]));
      }
   }

   void flush() override {
      LockGuard guard(mMutex);

      flushLine();
   }

   void close() override {
      flush();
   }

   sbool isClosed() const override {
      return(false);   // a log is never closed
   }

   sbool checkError() override {
      return(false);
   }

private:
   void append(schar ch) {
      if (ch == '\n') {
         flushLine();
         return;
      }
      if (mUsed == LINE_CAPACITY) {
         flushLine();
      }
      mLine[mUsed++] = ch;
   }

   void flushLine() {
      if (mUsed == 0_si) {
         return;
      }
      mLine[mUsed] = '\0';
      // %{public}s: the unified log redacts dynamic strings as <private>
      // unless the format marks them public. Mark only what is safe to show.
      os_log_with_type(mLog, mType, "%{public}s", mLine);
      mUsed = 0_si;
   }

   static constexpr sint LINE_CAPACITY = 1023_si;

   os_log_t mLog;
   os_log_type_t mType;
   Mutex mMutex;
   schar mLine[LINE_CAPACITY + 1];   // srishti-validation-ignore SC006   // the C logging call takes a NUL-terminated line
   sint mUsed = 0_si;
};
} // namespace

void UnifiedLogOutput::install() {
   // Function-local statics: they must outlive every later write, and a
   // namespace-scope object would race Srishti's own static initialization.
   static os_log_t log = os_log_create("com.srishticpp.examples", "Srishti");
   static SafePointer<UnifiedLogStream> outSink = SafePointer<UnifiedLogStream>::create(log, OS_LOG_TYPE_DEFAULT);
   static SafePointer<UnifiedLogStream> errSink = SafePointer<UnifiedLogStream>::create(log, OS_LOG_TYPE_ERROR);
   static const sbool installed = [] {
                                     System::setOut(outSink);
                                     System::setErr(errSink);
                                     return(true);
                                  }();

   (void)installed;
}
} // namespace com::example::integration
