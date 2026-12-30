// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Plain Objective-C interface: no C++ in this header, so any Objective-C or
// Swift file can import it. The implementation (.mm) is where Srishti is used.
#pragma once

#ifndef SRISHTI_EXAMPLES_IOS_BUNDLE_BUNDLEFILES_H
#define SRISHTI_EXAMPLES_IOS_BUNDLE_BUNDLEFILES_H

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface BundleFiles : NSObject

/// Reads the bundled welcome.txt and lessons/ with Srishti and describes them
/// as screen rows for SRSResultsView.
+ (NSArray<NSString *> *)rows;

@end

NS_ASSUME_NONNULL_END

#endif // SRISHTI_EXAMPLES_IOS_BUNDLE_BUNDLEFILES_H
