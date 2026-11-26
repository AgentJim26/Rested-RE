//
//  HRAuthorizationWindowController.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRAuthorizationWindowController : NSWindowController
{
    Request *                request; // offset 80 size 8
    NSManagedObjectContext * _managedObjectContext; // offset 88 size 8
}

@property (nonatomic) Request * request;
@property (nonatomic) NSManagedObjectContext * managedObjectContext;

- (id)initWithWindow:(id)arg0;
- (id)windowDidLoad;
- (id)dealloc;
- (id)ok:(id)arg0;
- (id)showManageOAuth:(id)arg0;
- (id)request;
- (id)setRequest:(id)arg0;
- (id)managedObjectContext;
- (id)setManagedObjectContext:(id)arg0;

@end
