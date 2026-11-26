# UI Map — `HRDocument` window

The main window is `HRDocument.nib`, controlled by `HRWindowController`. The screenshot matches the nib's defaults: URL `http://localhost:3000/`, method `GET`, encoding `UTF8`, body placeholder `RESTed Is Awesome!`.

## Left request pane

- URL field — outlet `urlField`; bound to `selection.baseURLString`.
- Method popup — bound to `selection.httpMethod`; items include GET, POST, PUT, DELETE, HEAD, OPTIONS, TRACE, PATCH.
- Authorization button — action `showAuthorizationPanel:`; opens `HRAuthorizationWindowController` as a sheet for username/password authentication.
- Advanced button — action `showAdvancedPanel:`; opens `HRAdvancedPropertiesWindowController`, the JSONP JavaScript editor. It binds `self.request.jsonpScript` and can import `.js` / `.javascript` files.
- Follow Redirects checkbox — bound to `selection.followRedirect`.
- Header table — columns `Header Field` / `Header Value`; bound through `headersArrayController` to `selection.headers`. Header rows also carry an `inUse` flag.
- Parameter table — columns `Parameter Name` / `Parameter Value`; bound through `parametersArrayController` to `selection.parameters`.
- Parameter type control — bound to `selection.parametersType`; nib items are `Form-encoded` and `JSON-encoded`.
- Encoding popup — bound to `selection.stringEncoding`; items `UTF8`, `ASCII`, `ISO Latin-1`.
- Use Custom HTTP Body checkbox — bound to `selection.usingHTTPBody`.
- Body text view — bound to `selection.bodyString`; enabled only when `usingHTTPBody` is true.
- Bottom tabs — `Parameters` / `HTTP Body`; persisted as `paramBodyUIChoice`.
- Send Request button — action `sendRequest:`.

## Right response pane

`HRResponseViewController` owns a WebKit `WebView` that loads `request.html` (Bootstrap 3 + jQuery + prettify/beautify). Sections:

- Request method and URL, response time.
- Request Headers & Body.
- Response Headers.
- Response Body, with a `Display Options` menu that calls the Objective-C bridge: `renderRESTed`, `renderPlain`, `renderXML`, `renderJSON`, `renderHex`, `renderHTML`.
- JSONP Results panel, shown by `handleJSONP:script:`.

The page calls `window.controller.show(...)` / `hide(...)` for collapsible sections and `window.controller.render*()` for display modes. The bridge is exposed through `windowScriptObject` and `webScriptNameForSelector:`.

## Save/export

- `HRDocument` is an `NSDocument`; a new window is “Untitled” until saved as a `.request` binary plist.
- `saveLastSentRequest:` opens an `NSSavePanel` with `HRExportAccessoryViewController` checkboxes for request headers/body, response headers and response body.
