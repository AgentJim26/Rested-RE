//
//  OAuthToken.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"
#import <CoreData/CoreData.h>

@interface OAuthToken : NSManagedObject

@property (nonatomic, strong) NSString * accessKey;
@property (nonatomic, strong) NSString * accessSecret;
@property (nonatomic, strong) NSString * consumerKey;
@property (nonatomic, strong) NSString * consumerSecret;
@property (nonatomic, strong) NSString * name;
@property (nonatomic, strong) NSString * realm;
@property (nonatomic, strong) NSNumber * inKeychain;

- (id)awakeFromFetch;
- (id)awakeFromInsert;
- (id)prepareForDeletion;
- (id)saveToKeychain;
- (id)description;

@end
