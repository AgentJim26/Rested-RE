//
//  HROAuthManagerWindowController.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HROAuthManagerWindowController : NSWindowController
{
    NSMutableDictionary *    token; // offset 80 size 8
    NSArrayController *      tokenArrayController; // offset 88 size 8
    NSPanel *                addTokenPanel; // offset 96 size 8
    NSTabView *              tabView; // offset 104 size 8
    NSForm *                 knownCredentialsForm; // offset 112 size 8
    NSForm *                 acquireCredentialsForm; // offset 120 size 8
    NSButton *               acquireButton; // offset 128 size 8
    NSManagedObjectContext * _managedObjectContext; // offset 136 size 8
}

@property (nonatomic) NSManagedObjectContext * managedObjectContext;
@property () NSArrayController * tokenArrayController;
@property () NSPanel * addTokenPanel;
@property () NSTabView * tabView;
@property () NSForm * knownCredentialsForm;
@property () NSForm * acquireCredentialsForm;
@property () NSButton * acquireButton;

- (id)initWithWindow:(id)arg0;
- (id)dealloc;
- (id)windowDidLoad;
- (id)handleKeys:(id)arg0;
- (id)sheetDidEnd:(id)arg0 returnCode:(id)arg1 contextInfo:(id)arg2;
- (id)resetAddTokenWindow;
- (id)saveKnownCredentials:(id)arg0;
- (id)requestToken:(id)arg0;
- (id)authorize:(id)arg0;
- (id)accessToken:(id)arg0;
- (id)cancel:(id)arg0;
- (id)tokenArrayController;
- (id)setTokenArrayController:(id)arg0;
- (id)addTokenPanel;
- (id)setAddTokenPanel:(id)arg0;
- (id)tabView;
- (id)setTabView:(id)arg0;
- (id)knownCredentialsForm;
- (id)setKnownCredentialsForm:(id)arg0;
- (id)acquireCredentialsForm;
- (id)setAcquireCredentialsForm:(id)arg0;
- (id)acquireButton;
- (id)setAcquireButton:(id)arg0;
- (id)managedObjectContext;
- (id)setManagedObjectContext:(id)arg0;

@end
