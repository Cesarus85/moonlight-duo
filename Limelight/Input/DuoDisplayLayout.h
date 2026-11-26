#import <UIKit/UIKit.h>

static NSString * const MLMatchDisplayKey = @"MoonlightMatchDisplay";
static NSString * const MLDuoTabletopKey = @"MoonlightDuoTabletop";

static inline BOOL MLTabletopEnabled(void) {
    id value = [NSUserDefaults.standardUserDefaults objectForKey:MLDuoTabletopKey];
    return value == nil || [value boolValue];
}

static inline CGSize MLStreamSizeForDisplay(UIWindow *window) {
    CGSize size = window.bounds.size;
    if (size.width <= 0 || size.height <= 0) {
        return CGSizeZero;
    }

    // Match the landscape display and cap the long edge to keep encoding costs reasonable.
    CGFloat width = MAX(size.width, size.height);
    CGFloat height = MIN(size.width, size.height);
    CGFloat scale = MIN(window.traitCollection.displayScale, 2560.0 / width);
    return CGSizeMake(floor(width * scale / 2) * 2, floor(height * scale / 2) * 2);
}

static inline CGRect MLAspectFit(CGRect viewport, CGFloat aspectRatio) {
    if (CGRectIsEmpty(viewport) || aspectRatio <= 0) {
        return CGRectZero;
    }
    CGFloat width = MIN(CGRectGetWidth(viewport), CGRectGetHeight(viewport) * aspectRatio);
    CGFloat height = width / aspectRatio;
    return CGRectMake(CGRectGetMidX(viewport) - width / 2, CGRectGetMidY(viewport) - height / 2,
                      width, height);
}

// Hinge and available area must be in the same view's coordinate space.
static inline BOOL MLSplitTabletop(CGRect area, CGRect hinge, CGRect *video, CGRect *controls) {
    CGFloat top = CGRectGetMinY(hinge) - CGRectGetMinY(area);
    CGFloat bottom = CGRectGetMaxY(area) - CGRectGetMaxY(hinge);
    if (CGRectGetWidth(hinge) <= CGRectGetHeight(hinge) ||
        CGRectGetMinX(hinge) > CGRectGetMinX(area) + 1 ||
        CGRectGetMaxX(hinge) < CGRectGetMaxX(area) - 1 ||
        top < 80 || bottom < 120) {
        return NO;
    }
    *video = CGRectMake(CGRectGetMinX(area), CGRectGetMinY(area), CGRectGetWidth(area), top);
    *controls = CGRectMake(CGRectGetMinX(area), CGRectGetMaxY(hinge), CGRectGetWidth(area), bottom);
    return YES;
}
