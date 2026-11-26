//
//  HRWindowController.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRWindowController : NSWindowController <MGScopeBarDelegate, NSWindowDelegate, NSTextFieldDelegate>
{
    HRExportAccessoryViewController * exportController; // offset 80 size 8
    HRAuthorizationWindowController * authPanelController; // offset 88 size 8
    HRAdvancedPropertiesWindowController * advancedPanelController; // offset 96 size 8
    NSSearchField *          searchField; // offset 104 size 8
    NSView *                 accessoryView; // offset 112 size 8
    MGScopeBar *             scopeBar; // offset 120 size 8
    void *                   semaphore; // offset 128 size 8
    BOOL                     searching; // offset 136 size 1
    BOOL                     showingFind; // offset 137 size 1
    Request *                request; // offset 144 size 8
    NSString *               findString; // offset 152 size 8
    NSSplitView *            requestSplitView; // offset 160 size 8
    NSArrayController *      headersArrayController; // offset 168 size 8
    NSArrayController *      parametersArrayController; // offset 176 size 8
    WebView *                requestView; // offset 184 size 8
    NSView *                 headersView; // offset 192 size 8
    NSView *                 parametersView; // offset 200 size 8
    NSView *                 bodyView; // offset 208 size 8
    NSView *                 responseSideView; // offset 216 size 8
    NSSegmentedControl *     splitViewToggle; // offset 224 size 8
    NSTextField *            urlField; // offset 232 size 8
    HRResponseViewController * responseViewController; // offset 240 size 8
    NSSplitView *            _mainSplitView; // offset 248 size 8
    NSTextView *             _textView; // offset 256 size 8
    NSSplitView *            _parametersBodySplitView; // offset 264 size 8
}

@property () Request * request;
@property (nonatomic, strong) NSString * findString;
@property () NSArrayController * headersArrayController;
@property () NSArrayController * parametersArrayController;
@property () WebView * requestView;
@property () NSSplitView * mainSplitView;
@property () NSSplitView * requestSplitView;
@property () NSTextView * textView;
@property () NSView * headersView;
@property () NSView * parametersView;
@property () NSView * bodyView;
@property () NSSegmentedControl * splitViewToggle;
@property () NSView * responseSideView;
@property (nonatomic, strong) HRResponseViewController * responseViewController;
@property (nonatomic) NSTextField * urlField;
@property () NSSplitView * parametersBodySplitView;

- (id)initWithWindow:(id)arg0;
- (id)dealloc;
- (id)windowDidLoad;
- (id)observeValueForKeyPath:(id)arg0 ofObject:(id)arg1 change:(id)arg2 context:(id)arg3;
- (id)saveLastSentRequest:(id)arg0;
- (id)sendRequest:(id)arg0;
- (id)showAuthorizationPanel:(id)arg0;
- (id)showAdvancedPanel:(id)arg0;
- (id)sheetDidEnd:(id)arg0 returnCode:(id)arg1 contextInfo:(id)arg2;
- (id)handleHeaders:(id)arg0;
- (id)handleParameters:(id)arg0;
- (id)toggleSplit:(id)arg0;
- (struct CGSize)windowWillResize:(id)arg0 toSize:(id)arg1;
- (id)HRDocument;
- (id)tableView:(id)arg0 willDisplayCell:(id)arg1 forTableColumn:(id)arg2 row:(id)arg3;
- (id)comboBoxCell:(id)arg0 objectValueForItemAtIndex:(id)arg1;
- (id)numberOfItemsInComboBoxCell:(id)arg0;
- (id)doFindPanelActions:(id)arg0;
- (id)performFindPanelAction:(id)arg0;
- (id)removeFindPanel:(id)arg0;
- (id)updateFilter:(id)arg0;
- (id)goThroughResults:(id)arg0;
- (id)searchForNext;
- (id)searchForPrevious;
- (id)refresh;
- (id)control:(id)arg0 textView:(id)arg1 doCommandBySelector:(id)arg2;
- (id)numberOfGroupsInScopeBar:(id)arg0;
- (id)scopeBar:(id)arg0 itemIdentifiersForGroup:(id)arg1;
- (id)scopeBar:(id)arg0 labelForGroup:(id)arg1;
- (id)scopeBar:(id)arg0 titleOfItem:(id)arg1 inGroup:(id)arg2;
- (id)webView:(id)arg0 validateUserInterfaceItem:(id)arg1 defaultValidation:(id)arg2;
- (id)webView:(id)arg0 doCommandBySelector:(id)arg1;
- (id)scopeBar:(id)arg0 selectionModeForGroup:(id)arg1;
- (id)scopeBar:(id)arg0 showSeparatorBeforeGroup:(id)arg1;
- (id)scopeBar:(id)arg0 imageForItem:(id)arg1 inGroup:(id)arg2;
- (id)accessoryViewForScopeBar:(id)arg0;
- (id)scopeBar:(id)arg0 selectedStateChanged:(id)arg1 forItem:(id)arg2 inGroup:(id)arg3;
- (id)resetCookies:(id)arg0;
- (id)selectURLField:(id)arg0;
- (id)request;
- (id)setRequest:(id)arg0;
- (id)findString;
- (id)setFindString:(id)arg0;
- (id)requestSplitView;
- (id)setRequestSplitView:(id)arg0;
- (id)headersArrayController;
- (id)setHeadersArrayController:(id)arg0;
- (id)parametersArrayController;
- (id)setParametersArrayController:(id)arg0;
- (id)requestView;
- (id)setRequestView:(id)arg0;
- (id)headersView;
- (id)setHeadersView:(id)arg0;
- (id)parametersView;
- (id)setParametersView:(id)arg0;
- (id)bodyView;
- (id)setBodyView:(id)arg0;
- (id)responseSideView;
- (id)setResponseSideView:(id)arg0;
- (id)splitViewToggle;
- (id)setSplitViewToggle:(id)arg0;
- (id)urlField;
- (id)setUrlField:(id)arg0;
- (id)responseViewController;
- (id)setResponseViewController:(id)arg0;
- (id)mainSplitView;
- (id)setMainSplitView:(id)arg0;
- (id)textView;
- (id)setTextView:(id)arg0;
- (id)parametersBodySplitView;
- (id)setParametersBodySplitView:(id)arg0;
+ (id)initialize;

@end
