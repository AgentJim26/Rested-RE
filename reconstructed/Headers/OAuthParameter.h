//
//  OAuthParameter.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface OAuthParameter : NSObject
{
    NSString *               name_; // offset 8 size 8
    NSString *               value_; // offset 16 size 8
}

@property (nonatomic, copy) NSString * name;
@property (nonatomic, copy) NSString * value;

- (id)dealloc;
- (id)encodedValue;
- (id)encodedName;
- (id)encodedParam;
- (id)quotedEncodedParam;
- (id)description;
- (id)name;
- (id)setName:(id)arg0;
- (id)value;
- (id)setValue:(id)arg0;
+ (id)parameterWithName:(id)arg0 value:(id)arg1;
+ (id)sortDescriptors;

@end
