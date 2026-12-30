// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#import "SRSResultsView.h"

// Built in code rather than from a storyboard so each example directory stays
// a handful of files that can be copied out and built on its own.
@implementation SRSResultsView {
   UIStackView *_rows;
   UIView      *_card;
}

- (instancetype)initWithTitle:(NSString *)title subtitle:(NSString *)subtitle {
   // CGRectMake, not CGRectZero: the constant is a CoreGraphics symbol, and
   // linking UIKit alone keeps each example's CMakeLists to one framework.
   self = [super initWithFrame:CGRectMake(0.0, 0.0, 0.0, 0.0)];
   if (self == nil) {
      return nil;
   }
   self.backgroundColor = UIColor.systemGroupedBackgroundColor;

   UILabel *titleLabel = [[UILabel alloc] init];
   titleLabel.text = title;
   titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleLargeTitle];
   titleLabel.adjustsFontForContentSizeCategory = YES;
   titleLabel.numberOfLines = 0;

   UILabel *subtitleLabel = [[UILabel alloc] init];
   subtitleLabel.text = subtitle;
   subtitleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleSubheadline];
   subtitleLabel.adjustsFontForContentSizeCategory = YES;
   subtitleLabel.textColor = UIColor.secondaryLabelColor;
   subtitleLabel.numberOfLines = 0;

   _rows = [[UIStackView alloc] init];
   _rows.axis = UILayoutConstraintAxisVertical;
   _rows.spacing = 0.0;

   _card = [[UIView alloc] init];
   _card.backgroundColor = UIColor.secondarySystemGroupedBackgroundColor;
   _card.layer.cornerRadius = 14.0;
   [_card addSubview:_rows];
   _rows.translatesAutoresizingMaskIntoConstraints = NO;
   [NSLayoutConstraint activateConstraints:@[
      [_rows.topAnchor constraintEqualToAnchor:_card.topAnchor constant:4.0],
      [_rows.bottomAnchor constraintEqualToAnchor:_card.bottomAnchor constant:-4.0],
      [_rows.leadingAnchor constraintEqualToAnchor:_card.leadingAnchor constant:16.0],
      [_rows.trailingAnchor constraintEqualToAnchor:_card.trailingAnchor constant:-16.0]
   ]];

   UIStackView *column = [[UIStackView alloc] initWithArrangedSubviews:@[
      titleLabel, subtitleLabel, _card
   ]];
   column.axis = UILayoutConstraintAxisVertical;
   column.spacing = 6.0;
   [column setCustomSpacing:18.0 afterView:subtitleLabel];

   // The scroll view keeps a long report reachable; the content is inset from
   // the safe area so nothing hides under the status bar or home indicator.
   UIScrollView *scroll = [[UIScrollView alloc] init];
   scroll.alwaysBounceVertical = YES;
   [scroll addSubview:column];
   [self addSubview:scroll];
   scroll.translatesAutoresizingMaskIntoConstraints = NO;
   column.translatesAutoresizingMaskIntoConstraints = NO;
   [NSLayoutConstraint activateConstraints:@[
      [scroll.topAnchor constraintEqualToAnchor:self.safeAreaLayoutGuide.topAnchor],
      [scroll.bottomAnchor constraintEqualToAnchor:self.bottomAnchor],
      [scroll.leadingAnchor constraintEqualToAnchor:self.leadingAnchor],
      [scroll.trailingAnchor constraintEqualToAnchor:self.trailingAnchor],
      [column.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:16.0],
      [column.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-24.0],
      [column.leadingAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.leadingAnchor constant:20.0],
      [column.trailingAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.trailingAnchor constant:-20.0]
   ]];
   return self;
}

- (void)setRows:(NSArray<NSString *> *)encoded {
   for (UIView *row in _rows.arrangedSubviews.copy) {
      [row removeFromSuperview];
   }
   for (NSString *row in encoded) {
      [self appendRow:row];
   }
}

- (void)appendRow:(NSString *)encoded {
   NSArray<NSString *> *parts = [encoded componentsSeparatedByString:@"\t"];
   NSString *kind = parts.count > 0 ? parts[0] : @"note";
   NSString *label = parts.count > 1 ? parts[1] : @"";
   NSString *value = parts.count > 2 ? parts[2] : @"";

   if ([kind isEqualToString:@"section"]) {
      UILabel *header = [[UILabel alloc] init];
      header.text = label.uppercaseString;
      header.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
      header.adjustsFontForContentSizeCategory = YES;
      header.textColor = UIColor.secondaryLabelColor;
      header.numberOfLines = 0;
      [self addRowView:header topInset:_rows.arrangedSubviews.count == 0 ? 12.0 : 20.0 bottomInset:6.0];
      return;
   }
   if ([kind isEqualToString:@"note"]) {
      UILabel *note = [[UILabel alloc] init];
      note.text = value.length > 0 ? value : label;
      note.font = [UIFont preferredFontForTextStyle:UIFontTextStyleFootnote];
      note.adjustsFontForContentSizeCategory = YES;
      note.textColor = UIColor.secondaryLabelColor;
      note.numberOfLines = 0;
      [self addRowView:note topInset:8.0 bottomInset:10.0];
      return;
   }
   if (_rows.arrangedSubviews.count > 0) {
      UIView *rule = [[UIView alloc] init];
      rule.backgroundColor = UIColor.separatorColor;
      [rule.heightAnchor constraintEqualToConstant:1.0 / UIScreen.mainScreen.scale].active = YES;
      [_rows addArrangedSubview:rule];
   }

   UIStackView *line = [[UIStackView alloc] init];
   line.axis = UILayoutConstraintAxisVertical;
   line.spacing = 2.0;
   if (label.length > 0) {
      UILabel *labelView = [[UILabel alloc] init];
      labelView.text = label;
      labelView.font = [UIFont preferredFontForTextStyle:UIFontTextStyleSubheadline];
      labelView.adjustsFontForContentSizeCategory = YES;
      labelView.textColor = UIColor.secondaryLabelColor;
      labelView.numberOfLines = 0;
      [line addArrangedSubview:labelView];
   }
   UILabel *valueView = [[UILabel alloc] init];
   valueView.text = value;
   valueView.numberOfLines = 0;
   valueView.adjustsFontForContentSizeCategory = YES;
   // A path or a URL reads better monospaced.
   BOOL fixedWidth = [value hasPrefix:@"/"] || [value containsString:@"://"];
   valueView.font = fixedWidth
      ? [UIFont monospacedSystemFontOfSize:UIFont.systemFontSize weight:UIFontWeightRegular]
      : [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
   valueView.textColor = [kind isEqualToString:@"ok"] ? UIColor.systemGreenColor
      : [kind isEqualToString:@"fail"] ? UIColor.systemRedColor : UIColor.labelColor;
   [line addArrangedSubview:valueView];
   [self addRowView:line topInset:10.0 bottomInset:10.0];
}

- (void)addRowView:(UIView *)view topInset:(CGFloat)top bottomInset:(CGFloat)bottom {
   UIView *container = [[UIView alloc] init];
   [container addSubview:view];
   view.translatesAutoresizingMaskIntoConstraints = NO;
   [NSLayoutConstraint activateConstraints:@[
      [view.topAnchor constraintEqualToAnchor:container.topAnchor constant:top],
      [view.bottomAnchor constraintEqualToAnchor:container.bottomAnchor constant:-bottom],
      [view.leadingAnchor constraintEqualToAnchor:container.leadingAnchor],
      [view.trailingAnchor constraintEqualToAnchor:container.trailingAnchor]
   ]];
   [_rows addArrangedSubview:container];
}

@end
