// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The screen every example in this directory draws its results on: a title, a
// subtitle, then rows grouped into sections.
//
// The Srishti side returns one string per row, tab-separated, so the C++ stays
// about Srishti and this stays about UIKit:
//
//   section<tab>Application Support<tab>
//   row<tab>launches.log<tab>4 launches
//   ok<tab>HTTP status<tab>200
//   fail<tab>Request<tab>connect timed out
//   note<tab><tab>free text
//
// Plain Objective-C, no C++: any Objective-C or Swift file can import it.
#pragma once

#ifndef SRISHTI_EXAMPLES_IOS_SRSRESULTSVIEW_H
#define SRISHTI_EXAMPLES_IOS_SRSRESULTSVIEW_H

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface SRSResultsView : UIView

- (instancetype)initWithTitle:(NSString *)title subtitle:(NSString *)subtitle;

/// Replaces the rows with `encoded`, as returned by the Srishti side.
- (void)setRows:(NSArray<NSString *> *)encoded;

/// Adds one row; may be called as results arrive, on the main queue.
- (void)appendRow:(NSString *)encoded;

@end

NS_ASSUME_NONNULL_END

#endif // SRISHTI_EXAMPLES_IOS_SRSRESULTSVIEW_H
