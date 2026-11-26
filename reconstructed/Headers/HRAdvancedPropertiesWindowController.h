//
//  HRAdvancedPropertiesWindowController.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRAdvancedPropertiesWindowController : NSWindowController
{
    NSTextView *             jsTextView; // offset 80 size 8
    Request *                request; // offset 88 size 8
}

@property (nonatomic) NSTextView * jsTextView;
@property (nonatomic) Request * request;

- (id)initWithWindow:(id)arg0;
- (id)windowDidLoad;
- (id)ok:(id)arg0;
- (id)importJavascript:(id)arg0;
- (id)request;
- (id)setRequest:(id)arg0;
- (id)jsTextView;
- (id)setJsTextView:(id)arg0;

@end
