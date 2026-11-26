//
//  Request.h
//  Reconstructed interface from Rested 2.7.1 Objective-C metadata.
//  This is not original source; method bodies are not recovered.
//

#import "RestedTypes.h"

@interface Request : NSObject
{
    NSString *               baseURLString; // offset 8 size 8
    NSString *               httpMethod; // offset 16 size 8
    NSMutableArray *         headers; // offset 24 size 8
    NSMutableArray *         parameters; // offset 32 size 8
    int                      parametersType; // offset 40 size 4
    BOOL                     usingHTTPBody; // offset 44 size 1
    NSString *               bodyString; // offset 48 size 8
    NSUInteger               stringEncoding; // offset 56 size 8
    OAuthToken *             oauthToken; // offset 64 size 8
    NSString *               username; // offset 72 size 8
    NSString *               password; // offset 80 size 8
    BOOL                     shouldStorePassword; // offset 88 size 1
    BOOL                     followRedirect; // offset 89 size 1
    BOOL                     handleJSONPCallbacks; // offset 90 size 1
    NSString *               jsonpScript; // offset 96 size 8
    BOOL                     presentBeforeChallenge; // offset 104 size 1
}

@property (nonatomic, strong) NSString * baseURLString;
@property (nonatomic, strong) NSString * httpMethod;
@property (nonatomic, strong) NSArray * headers;
@property (nonatomic, strong) NSArray * parameters;
@property (nonatomic) int parametersType;
@property (nonatomic, getter=isUsingHTTPBody) BOOL usingHTTPBody;
@property (nonatomic, strong) NSString * bodyString;
@property (nonatomic) NSUInteger stringEncoding;
@property (nonatomic, strong) NSString * username;
@property (nonatomic, strong) NSString * password;
@property (nonatomic, getter=willFollowRedirects) BOOL followRedirect;
@property (nonatomic, getter=shouldPresentBeforeChallenge) BOOL presentBeforeChallenge;
@property (nonatomic, strong) OAuthToken * oauthToken;
@property (nonatomic) BOOL handleJSONPCallbacks;
@property (nonatomic, strong) NSString * jsonpScript;
@property (nonatomic) BOOL shouldStorePassword;

- (id)initWithDictionary:(id)arg0;
- (id)dealloc;
- (id)shouldAppendParametersToURL;
- (id)sendableParameters;
- (id)encodedParametersString:(id)arg0;
- (id)baseURL;
- (id)trueURL;
- (id)parametersUsedInURL;
- (id)pathParameters;
- (id)queryParameters;
- (id)prepareHeaderForRequest:(id)arg0;
- (id)isJSONRequest;
- (id)prepareBodyForRequest:(id)arg0;
- (id)authorizeRequestWithOAuth:(id)arg0;
- (id)preparedURLRequest;
- (id)computedBodyString;
- (id)updateBodyString;
- (id)addHeader:(id)arg0;
- (id)removeHeader:(id)arg0;
- (id)countOfHeaders;
- (id)getHeaders:(id)arg0 range:(id)arg1;
- (id)objectInHeadersAtIndex:(id)arg0;
- (id)insertObject:(id)arg0 inHeadersAtIndex:(id)arg1;
- (id)insertHeaders:(id)arg0 atIndexes:(id)arg1;
- (id)removeObjectFromHeadersAtIndex:(id)arg0;
- (id)removeHeadersAtIndexes:(id)arg0;
- (id)replaceObjectInHeadersAtIndex:(id)arg0 withObject:(id)arg1;
- (id)replaceHeadersAtIndexes:(id)arg0 withHeaders:(id)arg1;
- (id)addParameter:(id)arg0;
- (id)removeParameter:(id)arg0;
- (id)countOfParameters;
- (id)getParameters:(id)arg0 range:(id)arg1;
- (id)objectInParametersAtIndex:(id)arg0;
- (id)insertObject:(id)arg0 inParametersAtIndex:(id)arg1;
- (id)insertParameters:(id)arg0 atIndexes:(id)arg1;
- (id)removeObjectFromParametersAtIndex:(id)arg0;
- (id)removeParametersAtIndexes:(id)arg0;
- (id)replaceObjectInParametersAtIndex:(id)arg0 withObject:(id)arg1;
- (id)replaceParametersAtIndexes:(id)arg0 withParameters:(id)arg1;
- (id)baseURLString;
- (id)setBaseURLString:(id)arg0;
- (id)httpMethod;
- (id)setHttpMethod:(id)arg0;
- (id)headers;
- (id)setHeaders:(id)arg0;
- (id)parameters;
- (id)setParameters:(id)arg0;
- (id)parametersType;
- (id)setParametersType:(id)arg0;
- (id)isUsingHTTPBody;
- (id)setUsingHTTPBody:(id)arg0;
- (id)bodyString;
- (id)setBodyString:(id)arg0;
- (id)stringEncoding;
- (id)setStringEncoding:(id)arg0;
- (id)username;
- (id)setUsername:(id)arg0;
- (id)password;
- (id)setPassword:(id)arg0;
- (id)shouldStorePassword;
- (id)setShouldStorePassword:(id)arg0;
- (id)willFollowRedirects;
- (id)setFollowRedirect:(id)arg0;
- (id)shouldPresentBeforeChallenge;
- (id)setPresentBeforeChallenge:(id)arg0;
- (id)oauthToken;
- (id)setOauthToken:(id)arg0;
- (id)handleJSONPCallbacks;
- (id)setHandleJSONPCallbacks:(id)arg0;
- (id)jsonpScript;
- (id)setJsonpScript:(id)arg0;

@end
