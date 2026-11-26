//
//  HRRequestSplitViewDelegate.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRRequestSplitViewDelegate : NSObject <NSSplitViewDelegate>
{
    NSSplitView *            _requestSplitView; // offset 8 size 8
    NSSplitView *            _parametersBodySplitView; // offset 16 size 8
    NSView *                 _headersView; // offset 24 size 8
    NSView *                 _parametersView; // offset 32 size 8
    NSView *                 _bodyView; // offset 40 size 8
}

@property () NSSplitView * requestSplitView;
@property () NSSplitView * parametersBodySplitView;
@property () NSView * headersView;
@property () NSView * parametersView;
@property () NSView * bodyView;

- (id)splitView:(id)arg0 canCollapseSubview:(id)arg1;
- (id)splitView:(id)arg0 shouldCollapseSubview:(id)arg1 forDoubleClickOnDividerAtIndex:(id)arg2;
- (id)splitView:(id)arg0 constrainSplitPosition:(id)arg1 ofSubviewAt:(id)arg2;
- (id)splitView:(id)arg0 constrainMinCoordinate:(id)arg1 ofSubviewAt:(id)arg2;
- (id)splitView:(id)arg0 constrainMaxCoordinate:(id)arg1 ofSubviewAt:(id)arg2;
- (id)splitView:(id)arg0 shouldAdjustSizeOfSubview:(id)arg1;
- (id)splitView:(id)arg0 shouldHideDividerAtIndex:(id)arg1;
- (id)requestSplitView;
- (id)setRequestSplitView:(id)arg0;
- (id)parametersBodySplitView;
- (id)setParametersBodySplitView:(id)arg0;
- (id)headersView;
- (id)setHeadersView:(id)arg0;
- (id)parametersView;
- (id)setParametersView:(id)arg0;
- (id)bodyView;
- (id)setBodyView:(id)arg0;

@end
