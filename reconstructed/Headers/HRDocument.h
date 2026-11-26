//
//  HRDocument.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRDocument : NSDocument
{
    HRAuthorizationWindowController * authPanelController; // offset 104 size 8
    HRExportAccessoryViewController * exportController; // offset 112 size 8
    Request *                request; // offset 120 size 8
    NSUInteger               _paramBodyUIChoice; // offset 128 size 8
}

@property (nonatomic, strong) Request * request;
@property (nonatomic) NSUInteger paramBodyUIChoice;

- (id)init;
- (id)dealloc;
- (id)makeWindowControllers;
- (id)dataOfType:(id)arg0 error:(id)arg1;
- (id)readFromData:(id)arg0 ofType:(id)arg1 error:(id)arg2;
- (id)setRequest:(id)arg0;
- (id)observeRequest:(id)arg0;
- (id)deobserveRequest:(id)arg0;
- (id)observeObject:(id)arg0 forKeyPaths:(id)arg1 withContext:(id)arg2;
- (id)stopObservingObject:(id)arg0 forKeyPaths:(id)arg1;
- (id)observeObjects:(id)arg0 forKeyPath:(id)arg1 withContext:(id)arg2;
- (id)stopObservingObjects:(id)arg0 forKeyPath:(id)arg1;
- (id)observeValueForKeyPath:(id)arg0 ofObject:(id)arg1 change:(id)arg2 context:(id)arg3;
- (id)handleHeadersChange:(id)arg0;
- (id)handleParametersChange:(id)arg0;
- (id)request;
- (id)paramBodyUIChoice;
- (id)setParamBodyUIChoice:(id)arg0;
+ (id)autosavesInPlace;

@end
