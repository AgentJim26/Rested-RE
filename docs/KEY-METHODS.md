# Recovered behavior — key methods

These notes come from targeted Capstone disassembly of the shipped x86_64 binary. They describe observed control flow, not decompiled source.

## `-[Request preparedURLRequest]`

- Calls `trueURL`; if nil, returns nil.
- Creates `NSMutableURLRequest requestWithURL:`.
- Defaults the HTTP method to `GET` when no method is set or the method is the empty string.
- Applies headers and body through the request preparation helpers.
- `prepareBodyForRequest:` exits early for GET when the method is GET unless a custom body is used; otherwise it computes the body string, applies the configured string encoding, sets `HTTPBody`, and sets `Content-Type` to `application/json` (with charset) or `application/x-www-form-urlencoded` as appropriate.
- Multipart bodies use `multipart/form-data; boundary=%@`.

## `-[HRDocument dataOfType:error:]`

Writes a binary property-list dictionary containing:

`baseURL`, `headers`, `parameters`, `httpMethod`, `stringEncoding`, optional `username`, optional `shouldStorePassword`, optional `password`, `usingHTTPBody`, `followRedirect`, `handleJSONPCallbacks`, `jsonpScript`, `presentBeforeChallenge`, `parametersType`, `paramBodyUIChoice`, and an optional `oauthToken` URI.

When `shouldStorePassword` is true, the password string is serialized directly into the plist. This is a plaintext-at-rest issue for saved requests.

## `-[HRDocument readFromData:ofType:error:]`

- Parses the data with `NSPropertyListSerialization` in binary format.
- Reads `paramBodyUIChoice`.
- Constructs `Request` with `initWithDictionary:` and assigns it.
- Returns success based on whether the request object exists.

## `-[OAuthToken saveToKeychain]`

- Skips if `inKeychain` is already true.
- Builds an account string as `consumerKey<hello>accessKey` and a password string as `consumerSecret<hello>accessSecret`.
- Calls `MCSMGenericKeychainItem genericKeychainItemWithService:account:attributes:password:error:` with service `com.helloresolven.Rested`.
- Sets `inKeychain` to true on success.

## `-[HRResponseViewController handleJSONP:script:]`

- Gets the WebView's `windowScriptObject`.
- If both a script and a value are present, shows `#response-jsonp` and evaluates the script with `evaluateWebScript:`.
- If the result is not JavaScript `undefined`, writes it into `#response-jsonp-results`.
- This is an intentional script-execution feature, not a sandbox escape; the script is user-configured or imported.

## Send flow

`-[HRWindowController sendRequest:]` reads `urlField.stringValue` and calls `-[HRResponseViewController sendRequest]`. The response controller builds `preparedURLRequest`, creates an `HRHTTPRequestOperation`, and on completion calls `showCompletedOperation:` to fill request/response headers and body plus the response time. `HRHTTPRequestOperation` overrides the redirect callback to honor `followRedirect` and records `actualSentRequest`.
