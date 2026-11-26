//
//  HRExportAccessoryViewController.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRExportAccessoryViewController : NSViewController
{
    BOOL                     _saveRequest; // offset 100 size 1
    BOOL                     _saveResponseHeaders; // offset 101 size 1
    BOOL                     _saveResponseBody; // offset 102 size 1
}

@property (nonatomic) BOOL saveRequest;
@property (nonatomic) BOOL saveResponseHeaders;
@property (nonatomic) BOOL saveResponseBody;

- (id)initWithNibName:(id)arg0 bundle:(id)arg1;
- (id)saveRequest;
- (id)setSaveRequest:(id)arg0;
- (id)saveResponseHeaders;
- (id)setSaveResponseHeaders:(id)arg0;
- (id)saveResponseBody;
- (id)setSaveResponseBody:(id)arg0;

@end
