//
//  HRHTTPRequestOperation.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface HRHTTPRequestOperation : AFHTTPRequestOperation <NSURLConnectionDataDelegate>
{
    BOOL                     followRedirects; // offset 24 size 1
    NSURLRequest *           actualSentRequest; // offset 32 size 8
}

@property (nonatomic) BOOL followRedirects;
@property (nonatomic, strong) NSURLRequest * actualSentRequest;

- (id)dealloc;
- (id)connection:(id)arg0 willSendRequest:(id)arg1 redirectResponse:(id)arg2;
- (id)followRedirects;
- (id)setFollowRedirects:(id)arg0;
- (id)actualSentRequest;
- (id)setActualSentRequest:(id)arg0;
+ (id)operationWithRequest:(id)arg0;

@end
