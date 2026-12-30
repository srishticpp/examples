// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The Objective-C face of the Srishti code, written for Swift.
//
// Swift cannot call C++ through this route, and cannot import a header that
// mentions it, so this header is plain Objective-C: Foundation types in,
// Foundation types out. SRSTextTools.mm is the one place both worlds meet.
#pragma once

#ifndef SRISHTI_EXAMPLES_IOS_NATIVE_INTEGRATION_SRSTEXTTOOLS_H
#define SRISHTI_EXAMPLES_IOS_NATIVE_INTEGRATION_SRSTEXTTOOLS_H

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

extern NSErrorDomain const SRSTextToolsErrorDomain;

@interface SRSTextTools : NSObject

/// Sends Srishti's System::out and System::err to the unified log (Console.app
/// and the Xcode console, subsystem com.srishticpp.examples). Call once, early.
+ (void)installConsoleLogging;

/// Any Unicode in, any Unicode out.
+ (NSString *)describe:(NSString *)text;

/// A positive whole number. Swift sees `throws -> NSNumber`: a Srishti
/// IllegalArgumentException arrives as an NSError in SRSTextToolsErrorDomain.
+ (nullable NSNumber *)parseQuantity:(NSString *)text error:(NSError **)error;

/// Counts down on a thread Srishti starts. Both blocks are called on the MAIN
/// queue, so they may touch UIKit.
+ (void)countDownFrom:(NSInteger)from
               onTick:(void (^)(NSInteger remaining, NSString *message))onTick
           completion:(void (^)(void))completion;

/// Whether Srishti's crash handler is installed in this process.
+ (BOOL)crashHandlerEnabled;

@end

NS_ASSUME_NONNULL_END

#endif // SRISHTI_EXAMPLES_IOS_NATIVE_INTEGRATION_SRSTEXTTOOLS_H
