# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2026-03-22

### Added
- Initial release of Xhtml.dll
- Microsoft Edge WebView2 integration
- Core functions: attach, navigate, detach, resize
- Navigation functions: goback, goforward, refresh, stop
- Utility function: geturl, status
- Win32 container window for proper rendering
- Full mouse and keyboard interaction support
- Auto-resize functionality
- Multiple instance support
- Simple xhtml.mrc script for easy URL opening
- Comprehensive test script (test.mrc)
- Full documentation and examples

### Features
- Modern web standards support (HTML5, CSS3, ES6+)
- Framework compatibility (React, Vue, Angular)
- WebGL and WebAssembly support
- Resizable browser windows
- Drop-in replacement for nhtml.dll

### Technical
- Self-loading DLL (stays in memory between calls)
- Proper COM object lifecycle management
- Win32 child window container for WebView2
- Asynchronous WebView2 initialization handling
- Thread-safe instance management

## [Unreleased]

### Planned
- JavaScript execution from mIRC
- Event callbacks (page load, navigation, etc.)
- Cookie management
- Download handling
- Print functionality
- Developer tools integration
- Custom user agent support
- Proxy configuration
