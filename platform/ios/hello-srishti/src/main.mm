// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The UIKit side of Hello Srishti: an app delegate, a scene delegate that puts
// the results on screen, and the Objective-C++ call into Srishti.
//
// A .mm file is Objective-C++: it can include Srishti headers and call C++
// directly. Swift cannot; native-integration/ shows the bridge Swift needs.
#import <TargetConditionals.h>
#import <UIKit/UIKit.h>

#import "SRSResultsView.h"

#include "com/example/hello/Greeting.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

// Objective-C++ names Srishti types one by one: `using namespace` would make
// lang's Class collide with Objective-C's Class.
using com::srishticpp::lang::Array;
using com::srishticpp::lang::Exceptions;
using com::srishticpp::lang::sint;
using com::srishticpp::lang::String;
using com::srishticpp::lang::subyte;
using com::example::hello::Greeting;

// A Srishti String as an NSString: UTF-8 bytes in, exact for any text, through
// framework API alone.
static NSString *toNSString(const String& text) {
   const Array<subyte> utf8 = text.getBytes();

   return [[NSString alloc] initWithBytes:utf8.begin()
                                   length:(NSUInteger)utf8.length()
                                 encoding:NSUTF8StringEncoding];
}

// A Srishti Array<String> as an NSArray. Both sides speak real UTF-8 here, so
// the conversion is exact for any text.
static NSArray<NSString *> *rowsToNSArray(const Array<String>& rows) {
   NSMutableArray<NSString *> *out = [NSMutableArray arrayWithCapacity:(NSUInteger)rows.length()];
   for (sint i = 0; i < rows.length(); ++i) {
      [out addObject:toNSString(rows[i])];
   }
   return out;
}

@interface AppDelegate : UIResponder <UIApplicationDelegate>
@end

@implementation AppDelegate
@end

@interface SceneDelegate : UIResponder <UIWindowSceneDelegate>
@property (strong, nonatomic) UIWindow *window;
@end

@implementation SceneDelegate

- (void)scene:(UIScene *)scene
  willConnectToSession:(UISceneSession *)session
  options:(UISceneConnectionOptions *)connectionOptions {
   NSArray<NSString *> *rows = nil;
   try {
      const String target(TARGET_OS_SIMULATOR ? "iOS Simulator" : "iOS device");
      rows = rowsToNSArray(Greeting::rows(target));
   } catch (...) {
      // No C++ exception may unwind through Objective-C or UIKit frames: it
      // would terminate the app instead of showing the failure.
      rows = @[[NSString stringWithFormat:@"fail\tSrishti call failed\t%@",
                toNSString(Exceptions::current().toString())]];
   }
   for (NSString *row in rows) {
      NSLog(@"%@", [row stringByReplacingOccurrencesOfString:@"\t" withString:@" "]);
   }

   SRSResultsView *results = [[SRSResultsView alloc] initWithTitle:@"Hello Srishti"
                                                          subtitle:@"Srishti C++ called from an iOS app"];
   [results setRows:rows];

   UIViewController *controller = [[UIViewController alloc] init];
   controller.view = results;
   self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene *)scene];
   self.window.rootViewController = controller;
   [self.window makeKeyAndVisible];
}

@end

int main(int argc, char *argv[]) {
   @autoreleasepool {
      return UIApplicationMain(argc, argv, nil, NSStringFromClass([AppDelegate class]));
   }
}
