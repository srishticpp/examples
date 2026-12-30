// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#import "SandboxPaths.h"

#include "com/example/sandbox/SandboxStore.hpp"

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

using com::srishticpp::io::File;
using com::srishticpp::lang::Array;
using com::srishticpp::lang::Exceptions;
using com::srishticpp::lang::sint;
using com::srishticpp::lang::String;
using com::srishticpp::lang::subyte;
using com::example::sandbox::SandboxStore;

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

NSArray<NSString *> *rowsToNSArray(const Array<String>& rows) {
   NSMutableArray<NSString *> *out = [NSMutableArray arrayWithCapacity:(NSUInteger)rows.length()];
   for (sint i = 0; i < rows.length(); ++i) {
      [out addObject:toNSString(rows[i])];
   }
   return out;
}

NSURL *directory(NSSearchPathDirectory which) {
   return [NSFileManager.defaultManager URLsForDirectory:which inDomains:NSUserDomainMask].firstObject;
}

} // namespace

@implementation SandboxPaths

+ (NSArray<NSString *> *)rows {
   // Ask Foundation for sandbox locations; never build them from HOME. The
   // container path changes between installs and app updates, so store
   // paths relative to these directories, not absolute ones.
   NSURL *documents = directory(NSDocumentDirectory);  // user-visible data; backed up
   NSURL *support = directory(NSApplicationSupportDirectory);  // app data; backed up
   NSURL *caches = directory(NSCachesDirectory);  // re-creatable; not backed up

   NSMutableArray<NSString *> *rows = [NSMutableArray array];
   try {
      [rows addObjectsFromArray:rowsToNSArray(
          SandboxStore::exercise(File(toSrishti(support.path)),
                                 File(toSrishti(caches.path))))];
   } catch (...) {
      // No C++ exception may unwind through Objective-C or UIKit frames.
      return @[[NSString stringWithFormat:@"fail\tSrishti file access failed\t%@",
                toNSString(Exceptions::current().toString())]];
   }

   // Files Srishti writes are ordinary files: platform attributes still apply
   // through Foundation. Keep a re-creatable file out of iCloud backups.
   NSURL *log = [NSURL fileURLWithPath:toNSString(
       SandboxStore::launchLog(File(toSrishti(support.path))).getPath())];
   NSError *error = nil;
   BOOL excluded = [log setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:&error];
   [rows addObject:[NSString stringWithFormat:@"%@\tlaunches.log excluded from backup\t%@",
                    excluded ? @"ok" : @"fail", excluded ? @"yes" : error.localizedDescription]];

   [rows addObject:@"section\tWhere Foundation points\t"];
   for (NSString *label in @[@"Documents", @"Application Support", @"Caches"]) {
      NSURL *url = [label isEqualToString:@"Documents"] ? documents
         : [label isEqualToString:@"Caches"] ? caches : support;
      [rows addObject:[NSString stringWithFormat:@"row\t%@\t%@", label, url.path]];
   }
   return rows;
}

@end
