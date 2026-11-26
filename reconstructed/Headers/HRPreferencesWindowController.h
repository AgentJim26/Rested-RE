//
//  HRPreferencesWindowController.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRPreferencesWindowController : NSWindowController
{
    NSSegmentedControl *     _defaultResponseSegmentControl; // offset 80 size 8
}

@property () NSSegmentedControl * defaultResponseSegmentControl;

- (id)initWithWindow:(id)arg0;
- (id)windowDidLoad;
- (id)setResponseUI:(id)arg0;
- (id)defaultResponseSegmentControl;
- (id)setDefaultResponseSegmentControl:(id)arg0;

@end
