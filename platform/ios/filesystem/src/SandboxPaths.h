// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Plain Objective-C interface (no C++), importable from Objective-C or Swift.
#pragma once

#ifndef SRISHTI_EXAMPLES_IOS_FILESYSTEM_SANDBOXPATHS_H
#define SRISHTI_EXAMPLES_IOS_FILESYSTEM_SANDBOXPATHS_H

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface SandboxPaths : NSObject

/// Asks Foundation where the sandbox's directories are, runs Srishti's file
/// code against them, and returns screen rows for SRSResultsView.
+ (NSArray<NSString *> *)rows;

@end

NS_ASSUME_NONNULL_END

#endif // SRISHTI_EXAMPLES_IOS_FILESYSTEM_SANDBOXPATHS_H
