# Rested 2.7.1 — Reverse Engineering Report

Analysis of the supplied `Rested.app` bundle (Mac App Store build dated 2015-05-10).

## 1. Target identity

- **App:** Rested — a native macOS REST/HTTP client ("RESTed HTTP Request" document type).
- **Bundle ID:** `com.helloresolven.Rested`
- **Version:** 2.7.1 (CFBundleVersion `2015`)
- **Copyright:** © 2012 Hello Resolven; credits list Hello, Resolven Apps & Patrick Rogers.
- **Build:** Xcode 6.3.1 (`DTXcode 0631`), SDK `macosx10.10`, built 2015-05-10.
- **Minimum OS:** macOS 10.7.
- **Architecture:** single-arch x86_64 Mach-O executable, PIE, 519,872 bytes.
- **Language/runtime:** Objective-C with manual retain/release (calls to `autorelease`/`release` are visible), AppKit + Foundation.
- **Distribution:** code-signed App Store build. The code-signature SuperBlob contains CodeDirectory, Requirements, Entitlements and a CMS signature; embedded entitlements request App Sandbox, `com.apple.security.network.client`, `com.apple.security.network.server`, and `com.apple.security.files.user-selected.read-write`.
- **Leaked build path:** `/Users/patrick/Code/osx/Rested/Rested/...` (visible in vendor debug strings).

## 2. What the app does

Rested is a GUI HTTP/REST workbench: compose a request (method, URL, headers, query/path/body parameters, auth), send it, and inspect the status, headers, body, timing and pretty-printed/rendered response. It is an NSDocument-based app: each request is saved as a `.request` document.

## 3. High-level architecture

44 Objective-C classes are registered in the binary:

- **Application layer (16):** `HRAppDelegate`, `HRDocument`, `HRWindowController`, `HRResponseViewController`, `HRHTTPRequestOperation`, `HRAuthorizationWindowController`, `HROAuthManagerWindowController`, `HRAdvancedPropertiesWindowController`, `HRPreferencesWindowController`, `HRExportAccessoryViewController`, `HRMainSplitViewDelegate`, `HRRequestSplitViewDelegate`, `Request`, `OAuthToken`, `OAuthParameter`, `NSURLTransformer`.
- **Vendored libraries (28):**
  - **AFNetworking 1.x:** `AFHTTPClient`, `AFURLConnectionOperation`, `AFHTTPRequestOperation`, `AFJSONRequestOperation`, `AFXMLRequestOperation`, `AFPropertyListRequestOperation`, `AFImageRequestOperation`, `AFMultipartFormData`, `AFQueryStringPair`.
  - **Google Toolbox for Mac:** `GTMHTTPFetcher`, `GTMOAuthAuthentication`, `GTMOAuthSignIn`, `GTMOAuthWindowController`, `GTMHTTPFetchHistory`, `GTMURLCache`, `GTMCookieStorage`, `GTMCachedURLResponse`.
  - **JSONKit:** `JKArray`, `JKDictionary`, `JKDictionaryEnumerator`, `JKSerializer`, `JSONDecoder`.
  - **MCSMKeychainItem:** generic/internet/application-UUID keychain wrappers.
  - **MGScopeBar:** scope-bar UI control.

UI resources: `MainMenu.nib`, `HRDocument.nib` (main request window), panels for Authorization, OAuth manager, Advanced properties, Preferences, Export accessory, and the Google OAuth window.

Networking is NSURLConnection-based through AFNetworking 1.x. The response pane is a WebKit `WebView` loading `request.html`, which uses Bootstrap 3, jQuery, Google Code Prettify and JS beautifiers. A JavaScript bridge exposes Objective-C selectors to the page (`window.controller`), and the page is used to display request/response metadata and switch rendering modes.

## 4. Request model and sending behavior

`Request` (a model object, not an NSManagedObject) has these persisted fields:

- `baseURLString`, `httpMethod`
- `headers` (`NSMutableArray` of header objects with `key`, `value`, `inUse`)
- `parameters` (`NSMutableArray`; parameter objects support name/value and path/query/body placement)
- `parametersType` (encoding choice), `usingHTTPBody`, `bodyString`, `stringEncoding`
- `username`, `password`, `shouldStorePassword`
- `followRedirect`, `presentBeforeChallenge`
- `oauthToken` (Core Data object reference)
- `handleJSONPCallbacks`, `jsonpScript`

Observed methods:

- `shouldAppendParametersToURL`, `pathParameters`, `queryParameters`, `trueURL`, `encodedParametersString:`, `preparedURLRequest`, `prepareBodyForRequest:`, `prepareHeaderForRequest:`, `authorizeRequestWithOAuth:`, `computedBodyString`, `updateBodyString`.
- `preparedURLRequest` builds an `NSMutableURLRequest` from `trueURL`, defaults the method to `GET`, applies headers, body and auth, and sets the timeout.
- Body handling covers form-url-encoded, JSON (`application/json` selected by `isJSONRequest`/`parametersType`), and `multipart/form-data` with a generated boundary.
- `HRHTTPRequestOperation` subclasses `AFHTTPRequestOperation`, overrides `connection:willSendRequest:redirectResponse:` to honor the `followRedirect` flag, and records the `actualSentRequest` (the final request after redirects).
- JSONP support: `HRResponseViewController.handleJSONP:script:` shows the JSONP results panel, calls `evaluateWebScript:` with the user-configured JavaScript, and puts the returned value into the page's `#response-jsonp-results` element. The Advanced panel binds `request.jsonpScript` to a text view and can import `.js`/`.javascript` files.
- Cookies: optionally uses `NSHTTPCookieStorage` (`useCookies` preference; `cookiesForURL:` / `requestHeaderFieldsWithCookies:`).
- TLS: `allowSelfSignedCertificates` preference lets the user accept untrusted certificates for requests.

HTTP methods offered by the UI: GET, POST, PUT, DELETE, HEAD, OPTIONS, TRACE, PATCH (the method-control strings are packed together in the nib).

## 5. Document format (`.request`)

`HRDocument` implements `NSDocument` serialization with binary property lists, not JSON:

- Write (`dataOfType:error:`) builds a dictionary with:
  `baseURL`, `headers`, `parameters`, `httpMethod`, `stringEncoding`, optional `username`, optional `shouldStorePassword`, optional `password`, `usingHTTPBody`, `followRedirect`, `handleJSONPCallbacks`, `jsonpScript`, `presentBeforeChallenge`, `parametersType`, `paramBodyUIChoice`, and (if set) `oauthToken` as the Core Data object ID URI (`objectID.URIRepresentation.absoluteString`, e.g. `x-coredata://.../OAuthToken/p1`).
- Read (`readFromData:ofType:error:`) parses `NSPropertyListBinaryFormat_v1_0`, reads `paramBodyUIChoice`, then constructs `Request` via `initWithDictionary:`.

Note: when `shouldStorePassword` is true, `dataOfType:error:` writes the request's `password` string directly into the plist. That means saved `.request` files can contain a plaintext HTTP Basic/Digest password.

## 6. OAuth and keychain behavior

OAuth is OAuth **1.0a**, implemented with GTMOAuth:

- Google endpoints compiled in:
  - `https://www.google.com/accounts/OAuthGetRequestToken`
  - `https://www.google.com/accounts/OAuthAuthorizeToken`
  - `https://www.google.com/accounts/OAuthGetAccessToken`
  - `http://www.google.com/OAuthCallback`
  - scope `https://www.googleapis.com/auth/userinfo.email` / `https://www.googleapis.com/userinfo/email`
  - revoke `https://www.google.com/accounts/accounts/AuthSubRevokeToken`
- The app also supports arbitrary OAuth providers through consumer key/secret and token/secret fields.
- OAuth tokens are Core Data objects (`OAuth.mom`, entity `OAuthToken`) with optional string attributes `consumerKey`, `consumerSecret`, `accessKey`, `accessSecret`, `realm`, `name`, and an `inKeychain` Boolean (default false).
- `OAuthToken.saveToKeychain` stores a generic keychain item:
  - service: `com.helloresolven.Rested`
  - account: `consumerKey<hello>accessKey` (literal separator `<hello>`)
  - password: `consumerSecret<hello>accessSecret`
  It then sets `inKeychain` to true. `awakeFromFetch`/`prepareForDeletion` manage the keychain lifecycle.
- The OAuth manager window lists tokens, can add/edit consumer credentials, request a token, open the authorize URL, and exchange the verifier for an access token.

## 7. UI feature map

- **Main window:** URL field, method control, request split view with Headers and Parameters tables, a body view, "Follow Redirects" checkbox, "Use Custom HTTP Body" checkbox, "Advanced" button, segmented split toggles, and a response pane.
- **Header autocomplete:** `Headers.plist` supplies 31 common HTTP header names and example values. One key is malformed: `"Cache-Control\t"` contains a trailing tab, which likely prevents that autocomplete entry from matching.
- **Response pane:** `request.html` shows request method/URL, request headers/body, response headers/body, response time, JSONP results, and a Display Options menu: Default, Plain-text, XML/HTML, JSON, Hex, Rendered HTML. Rendering uses Bootstrap 3 + prettify/beautify; syntax highlighting and line numbers are preference-controlled.
- **Find:** search field with next/previous actions over the rendered response.
- **Export:** "Save Last Request & Response…" opens a save panel with an accessory view offering: Include Request Headers & Body, Include Response Headers, Include Response Body. The save method pulls `responseViewController.operation.responseData`.
- **Preferences (`Defaults.plist`):** `prettifySentJSON`, `defaultSaveLocation` (`~/Documents`), `prettyPrint`, `highlightSyntax`, `includeLineNumbers`, `useCookies`, `allowSelfSignedCertificates`, `timeoutLengthInSeconds` (10), `autoRefresh`, `paramBodyUIChoice`.
- **About/credits:** JSONKit, MGScopeBar, MCSMKeychainItem and other third-party licenses.

## 8. Security and privacy observations

**Observed:**

- Sandboxed App Store build with network client/server and user-selected file access. No analytics, telemetry, crash-reporting or advertising SDK strings were found.
- Saved `.request` documents can include a plaintext password when "store password" is enabled.
- OAuth token secrets are moved into the login keychain under the app's service name, with a predictable account format.
- The JSONP feature evaluates a user-supplied/imported JavaScript string inside the response WebView and writes the result into the page. This is intentional functionality, but it is a local script-execution surface. It is enabled per request via `handleJSONPCallbacks`.
- "Rendered HTML" mode loads response HTML in a WebView; remote subresources/scripts can therefore run in that context.
- The self-signed-certificate preference disables certificate validation for the request when enabled.
- The app links the deprecated WebKit `WebView` and `NSURLConnection` stacks; it is x86-64-only and targets macOS 10.7, so it needs Rosetta on Apple Silicon and is unlikely to be maintained against modern TLS/OS changes.

**Not observed / unknown:**

- No evidence of a remote config, update, or exfiltration channel beyond the Google OAuth endpoints.
- The Apple code signature's trust chain was not verified on this Linux host; only the signature structure and embedded entitlements were inspected.
- No runtime execution was performed, so behavior is established from static metadata, strings, nib/plist resources and targeted disassembly.

## 9. Evidence and method

- Parsed Mach-O header, load commands, segments and sections (27 load commands; `__TEXT`/`__DATA`/`__LINKEDIT`).
- Reconstructed the Objective-C metadata directly from `__objc_classlist`, `__objc_const`, `__objc_methname`, `__objc_methtype`, `__objc_ivar`, `__objc_catlist` and `__objc_protolist` (44 classes, full method/ivar/property dump).
- Decoded `Info.plist`, `Defaults.plist`, `Headers.plist`, `container-migration.plist`, the entitlement xcent, and the Core Data `OAuth.mom` model.
- Inspected nib object graphs and `request.html`/credits.
- Disassembled selected methods with Capstone: `preparedURLRequest`, `prepareBodyForRequest:`, `dataOfType:error:`, `readFromData:ofType:error:`, `saveToKeychain`, `handleJSONP:script:`, and the send/export paths.
- Parsed the code-signature SuperBlob and `CodeResources` seal.

Artifacts are in `/home/jim/.openclaw/workspace/rested-re/` (`objc-dump.txt`, `allstrings.txt`, `d_*.txt`, extracted app bundle).
