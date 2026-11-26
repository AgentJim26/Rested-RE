# Rested 2.7.1 — Reverse-Engineering Reconstruction

This repository is a clean-room, static-analysis reconstruction of **Rested 2.7.1**, a native macOS REST/HTTP client by Hello, Resolven (bundle `com.helloresolven.Rested`, built 2015-05-10).

It is **not** the original source code. The shipped app is a closed-source, code-signed Mac App Store binary. The public `helloresolven/rested` repository is an issue tracker and test-request collection, not the application source. No original implementation files were available or copied here.

## What is in this repository

- `docs/RESTED-REPORT.md` — full reverse-engineering report: build identity, architecture, request model, `.request` document format, OAuth/keychain behavior, UI features, security observations and evidence.
- `docs/UI-MAP.md` — screenshot-to-class/outlet map for the main document window.
- `docs/KEY-METHODS.md` — behavior recovered from targeted disassembly of important methods.
- `analysis/objc-classes.txt` — Objective-C class/method/ivar/property metadata recovered from the binary's runtime structures.
- `reconstructed/Headers/` — reconstructed Objective-C headers for the 16 application classes. These are interface skeletons generated from runtime metadata, not original code and not a buildable project.
- `scripts/` — the analysis scripts used to parse the Mach-O and Objective-C metadata.

## Key findings

- Objective-C/AppKit, NSDocument-based application, x86_64-only, minimum macOS 10.7, built with Xcode 6.3.1 against the 10.10 SDK.
- Networking uses AFNetworking 1.x over NSURLConnection. OAuth is OAuth 1.0a via GTMOAuth (Google endpoints compiled in). JSON parsing uses JSONKit. The UI includes MGScopeBar and MCSMKeychainItem.
- Requests are saved as binary property lists with the `.request` extension.
- If “store password” is enabled, the document writer stores the HTTP password in plaintext inside the `.request` file.
- The response pane is a WebKit WebView loading a Bootstrap/jQuery page with a JavaScript bridge; JSONP handling evaluates a user-supplied/imported script in that WebView.
- No analytics, telemetry or advertising SDKs were found.

## Status and limitations

This is a reference reconstruction for interoperability and study. Method bodies are not recovered; the headers are not a compilable replacement for the original app. No application binary or third-party framework source is included. The original app and its bundled frameworks remain the property of their respective owners. Provided as-is, without warranty.

Generated from static analysis. No runtime execution of the application was performed.
