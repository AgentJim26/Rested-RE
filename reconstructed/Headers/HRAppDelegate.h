//
//  HRAppDelegate.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRAppDelegate : NSObject <NSApplicationDelegate>
{
    HRPreferencesWindowController * preferencesController; // offset 8 size 8
    HROAuthManagerWindowController * oauthManagerController; // offset 16 size 8
    NSManagedObjectContext * __managedObjectContext; // offset 24 size 8
    NSManagedObjectModel *   __managedObjectModel; // offset 32 size 8
    NSPersistentStoreCoordinator * __persistentStoreCoordinator; // offset 40 size 8
}

@property (nonatomic, readonly) NSManagedObjectContext * managedObjectContext;
@property (nonatomic, readonly) NSManagedObjectModel * managedObjectModel;
@property (nonatomic, readonly) NSPersistentStoreCoordinator * persistentStoreCoordinator;

- (id)applicationDidFinishLaunching:(id)arg0;
- (id)dealloc;
- (id)applicationWillTerminate:(id)arg0;
- (id)applicationShouldTerminate:(id)arg0;
- (id)saveContext;
- (id)managedObjectContext;
- (id)managedObjectModel;
- (id)persistentStoreCoordinator;
- (id)applicationDocumentsDirectory;
- (id)showPreferences:(id)arg0;
- (id)showOAuthTokenManager:(id)arg0;

@end
