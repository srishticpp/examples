// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#import "BundleFiles.h"

#include "com/example/bundle/LessonShelf.hpp"

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

// Objective-C++ names Srishti types one by one: `using namespace` would make
// lang's Class collide with Objective-C's Class.
using com::srishticpp::io::File;
using com::srishticpp::lang::Array;
using com::srishticpp::lang::Exceptions;
using com::srishticpp::lang::sint;
using com::srishticpp::lang::String;
using com::srishticpp::lang::subyte;
using com::example::bundle::LessonShelf;

namespace {

// NSString and Srishti's String both hold real UTF-8 at this boundary, so
// the conversion is exact for any text.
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

} // namespace

@implementation BundleFiles

+ (NSArray<NSString *> *)rows {
   // The bundle has a real filesystem path, so -- unlike Android assets --
   // Srishti's File APIs open bundled resources directly. Ask NSBundle for
   // the path rather than building one: the layout differs between iOS
   // (flat) and macOS (Contents/Resources), and NSBundle knows which.
   NSBundle *bundle = NSBundle.mainBundle;
   NSString *welcome = [bundle pathForResource:@"welcome" ofType:@"txt"];
   NSString *lessons = [bundle.resourcePath stringByAppendingPathComponent:@"lessons"];
   if (welcome == nil) {
      return @[@"fail\twelcome.txt is not in the app bundle\tcheck MACOSX_PACKAGE_LOCATION in CMakeLists.txt"];
   }

   try {
      NSMutableArray<NSString *> *rows = [NSMutableArray array];
      [rows addObjectsFromArray:rowsToNSArray(LessonShelf::rows(File(toSrishti(welcome)),
                                                                File(toSrishti(lessons))))];
      [rows addObject:@"section\tBundle\t"];
      [rows addObject:[NSString stringWithFormat:@"row\tPath\t%@", bundle.bundlePath]];
      // The bundle is signed and read-only on a device: write to the
      // sandbox's directories instead (filesystem/ shows where).
      [rows addObject:@"note\t\tThe bundle is read-only on a device; write to the sandbox instead."];
      return rows;
   } catch (...) {
      // No C++ exception may unwind through Objective-C or UIKit frames.
      return @[[NSString stringWithFormat:@"fail\tReading the bundle failed\t%@",
                toNSString(Exceptions::current().toString())]];
   }
}

@end
