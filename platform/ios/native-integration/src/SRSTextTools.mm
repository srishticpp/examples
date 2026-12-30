// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Where Swift-facing Objective-C meets Srishti C++. The rules this file keeps:
//   1. Text crosses as UTF-8 through NSString's UTF8String -- exact for any
//      Unicode, unlike JNI's modified UTF-8 on Android.
//   2. No C++ exception crosses into Objective-C or Swift frames. Every method
//      catches, and an expected failure becomes an NSError that Swift sees as
//      a thrown error.
//   3. Callbacks from a Srishti Thread hop to the main queue before running
//      app code that may touch UIKit.
#import "SRSTextTools.h"

#include "com/example/integration/TextService.hpp"
#include "com/example/integration/UnifiedLogOutput.hpp"

#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/Runtime.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/Array.hpp"

// Objective-C++ names Srishti types one by one: `using namespace` would make
// lang's Class collide with Objective-C's Class.
using com::srishticpp::lang::Exceptions;
using com::srishticpp::lang::IllegalArgumentException;
using com::srishticpp::lang::Runtime;
using com::srishticpp::lang::SafePointer;
using com::srishticpp::lang::sint;
using com::srishticpp::lang::Array;
using com::srishticpp::lang::String;
using com::srishticpp::lang::subyte;
using com::srishticpp::lang::System;
using com::srishticpp::lang::Thread;
using com::example::integration::TextService;
using com::example::integration::UnifiedLogOutput;

NSErrorDomain const SRSTextToolsErrorDomain = @"com.srishticpp.examples.TextTools";

namespace {

String toSrishti(NSString *text) {
   return String(text.UTF8String);
}

NSString *toNSString(const String& text) {
   // UTF-8 bytes to an NSString: exact for any text, and framework API alone -- an application
   // never needs the native string the framework wraps.
   const Array<subyte> utf8 = text.getBytes();

   return [[NSString alloc] initWithBytes:utf8.begin()
                                   length:(NSUInteger)utf8.length()
                                 encoding:NSUTF8StringEncoding];
}

NSError *errorFrom(const String& message, NSInteger code) {
   return [NSError errorWithDomain:SRSTextToolsErrorDomain
                              code:code
                          userInfo:@{NSLocalizedDescriptionKey: toNSString(message)}];
}

} // namespace

@implementation SRSTextTools

+ (void)installConsoleLogging {
   try {
      UnifiedLogOutput::install();
   } catch (...) {
      NSLog(@"Srishti console logging was not installed");
   }
   // Srishti installs a crash handler for SIGSEGV, SIGABRT and friends when
   // the library loads: it prints the native stack and exits. An app that
   // uses a crash reporter (or wants Apple's own crash logs to show the
   // original signal) should turn it off here:
   //
   //   Runtime::getRuntime().disableCrashStackTrace();
}

+ (NSString *)describe:(NSString *)text {
   try {
      return toNSString(TextService::describe(toSrishti(text)));
   } catch (...) {
      return toNSString(String("describe failed: ") + Exceptions::current().toString());
   }
}

+ (nullable NSNumber *)parseQuantity:(NSString *)text error:(NSError **)error {
   try {
      return @(TextService::parseQuantity(toSrishti(text)));
   } catch (const IllegalArgumentException& e) {
      if (error != nullptr) {
         *error = errorFrom(e.getMessage(), 1);
      }
   } catch (...) {
      if (error != nullptr) {
         *error = errorFrom(Exceptions::current().toString(), 2);
      }
   }
   return nil;
}

+ (void)countDownFrom:(NSInteger)from
               onTick:(void (^)(NSInteger, NSString *))onTick
           completion:(void (^)(void))completion {
   try {
      // ARC keeps the blocks alive for as long as the lambda holds them.
      SafePointer<Thread> worker = Thread::of([from, onTick, completion]() {
         try {
            for (NSInteger remaining = from; remaining > 0; --remaining) {
               const String message = String::format(String("tick {} from Srishti thread \"{}\""),
                                                     static_cast<sint>(remaining),
                                                     Thread::currentThread().getName());
               System::out.println(message);  // appears in the unified log
               NSString *text = toNSString(message);
               dispatch_async(dispatch_get_main_queue(), ^{
                  onTick(remaining, text);
               });
               Thread::sleep(400);
            }
            System::out.flush();
         } catch (...) {
            System::err.println(String("countdown failed: ") + Exceptions::current().toString());
            System::err.flush();
         }
         dispatch_async(dispatch_get_main_queue(), completion);
      }, String("SrishtiCountdown"));
      worker->start();
      // Nobody joins it: the thread finishes on its own.
      worker->detach();
   } catch (...) {
      NSLog(@"countdown did not start: %@", toNSString(Exceptions::current().toString()));
   }
}

+ (BOOL)crashHandlerEnabled {
   return Runtime::getRuntime().isCrashStackTraceEnabled() ? YES : NO;
}

@end
