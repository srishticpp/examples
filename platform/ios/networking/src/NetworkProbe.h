// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Plain Objective-C interface (no C++), importable from Objective-C or Swift.
#pragma once

#ifndef SRISHTI_EXAMPLES_IOS_NETWORKING_NETWORKPROBE_H
#define SRISHTI_EXAMPLES_IOS_NETWORKING_NETWORKPROBE_H

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface NetworkProbe : NSObject

/// Fetches `url` with Srishti's HttpClient on a background queue and calls
/// `completion` on the MAIN queue with screen rows for SRSResultsView --
/// describing the response, or the failure.
+ (void)fetchRowsOfURL:(NSString *)url
            completion:(void (^)(NSArray<NSString *> *rows))completion;

@end

NS_ASSUME_NONNULL_END

#endif // SRISHTI_EXAMPLES_IOS_NETWORKING_NETWORKPROBE_H
