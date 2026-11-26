//
//  HRResponseViewController.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRResponseViewController : NSViewController
{
    NSDate *                 startTime; // offset 104 size 8
    id                       collapse; // offset 112 size 3
    Request *                request; // offset 120 size 8
    HRHTTPRequestOperation * operation; // offset 128 size 8
}

@property (nonatomic) Request * request;
@property (nonatomic, strong) HRHTTPRequestOperation * operation;

- (id)initWithNibName:(id)arg0 bundle:(id)arg1;
- (id)dealloc;
- (id)webView;
- (id)setup;
- (id)webView:(id)arg0 didFinishLoadForFrame:(id)arg1;
- (id)webView:(id)arg0 didStartProvisionalLoadForFrame:(id)arg1;
- (id)webView:(id)arg0 didFailLoadWithError:(id)arg1 forFrame:(id)arg2;
- (id)webView:(id)arg0 didFailProvisionalLoadWithError:(id)arg1 forFrame:(id)arg2;
- (id)windowScriptObject;
- (id)document;
- (id)elementWithID:(id)arg0;
- (id)clear;
- (id)sendRequest;
- (id)showResponseBody;
- (id)showCompletedOperation:(id)arg0;
- (id)showRequestMethod:(id)arg0 URL:(id)arg1;
- (id)showRequestHeaders:(id)arg0;
- (id)showRequestBody:(id)arg0;
- (id)showResponseTime:(id)arg0;
- (id)showResponseHeaders:(id)arg0;
- (id)handleJSONP:(id)arg0 script:(id)arg1;
- (id)showPrettyImage:(id)arg0 type:(id)arg1;
- (id)showError:(id)arg0;
- (id)renderHTML;
- (id)renderHex;
- (id)renderRESTed;
- (id)renderPlain;
- (id)renderXML;
- (id)renderJSON;
- (id)show:(id)arg0;
- (id)hide:(id)arg0;
- (id)request;
- (id)setRequest:(id)arg0;
- (id)operation;
- (id)setOperation:(id)arg0;
+ (id)isSelectorExcludedFromWebScript:(id)arg0;
+ (id)webScriptNameForSelector:(id)arg0;

@end
