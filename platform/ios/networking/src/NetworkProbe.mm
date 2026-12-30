// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#import "NetworkProbe.h"

#include "com/example/networking/PageProbe.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

using com::srishticpp::lang::Array;
using com::srishticpp::lang::Exceptions;
using com::srishticpp::lang::sint;
using com::srishticpp::lang::String;
using com::srishticpp::lang::subyte;
using com::example::networking::PageProbe;

namespace {

NSString *toNSString(const String& text) {
   // UTF-8 bytes to an NSString: exact for any text, and framework API alone -- an application
   // never needs the native string the framework wraps.
   const Array<subyte> utf8 = text.getBytes();

   return [[NSString alloc] initWithBytes:utf8.begin()
                                   length:(NSUInteger)utf8.length()
                                 encoding:NSUTF8StringEncoding];
}

NSArray<NSString *> *rowsToNSArray(const Array<String>& rows) {
   NSMutableArray<NSString *> *out = [NSMutableArray arrayWithCapacity:(NSUInteger)rows.length()];
   for (sint i = 0; i < rows.length(); ++i) {
      [out addObject:toNSString(rows[i])];
   }
   return out;
}

} // namespace

@implementation NetworkProbe

+ (void)fetchRowsOfURL:(NSString *)url
            completion:(void (^)(NSArray<NSString *> *))completion {
   // Srishti's client blocks the calling thread for the whole request. On the
   // main thread that freezes the UI, and a launch that blocks for long enough
   // is killed by the system watchdog -- so run it on a background queue.
   const String target(url.UTF8String);
   dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
      NSArray<NSString *> *rows = nil;
      try {
         rows = rowsToNSArray(PageProbe::fetch(target));
      } catch (...) {
         // No C++ exception may escape a GCD block: report it as a row.
         rows = @[[NSString stringWithFormat:@"fail\tRequest failed\t%@",
                   toNSString(Exceptions::current().toString())]];
      }
      // UIKit only on the main queue.
      NSArray<NSString *> *shown = rows;
      dispatch_async(dispatch_get_main_queue(), ^{
         completion(shown);
      });
   });
}

@end
