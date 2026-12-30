// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// App and scene delegates: one results view. hello-srishti/ explains the
// pieces; this example's subject is SandboxPaths.mm.
#import <UIKit/UIKit.h>

#import "SRSResultsView.h"
#import "SandboxPaths.h"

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
   SRSResultsView *results = [[SRSResultsView alloc] initWithTitle:@"Srishti Files"
                                                          subtitle:@"The app sandbox through Srishti's io module"];
   UIViewController *controller = [[UIViewController alloc] init];
   controller.view = results;
   self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene *)scene];
   self.window.rootViewController = controller;
   [self.window makeKeyAndVisible];

   NSArray<NSString *> *rows = [SandboxPaths rows];
   for (NSString *row in rows) {
      NSLog(@"%@", [row stringByReplacingOccurrencesOfString:@"\t" withString:@" "]);
   }
   [results setRows:rows];
}

@end

int main(int argc, char *argv[]) {
   @autoreleasepool {
      return UIApplicationMain(argc, argv, nil, NSStringFromClass([AppDelegate class]));
   }
}
