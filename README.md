# Xhtml.dll - Modern Web Browser for mIRC

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)
![mIRC](https://img.shields.io/badge/mIRC-7.x-green.svg)

**Xhtml.dll** is a modern replacement for the legacy `nhtml.dll`, bringing the power of **Microsoft Edge WebView2** to mIRC. Embed fully-functional web browsers directly into mIRC windows with support for modern web technologies including HTML5, CSS3, JavaScript, React, Vue, Angular, and more.

## ✨ Features

- 🌐 **Modern Web Engine** - Powered by Microsoft Edge WebView2 (Chromium)
- 🚀 **Full Web Standards Support** - HTML5, CSS3, ES6+, WebGL, WebAssembly
- 🎨 **Framework Compatible** - Works with React, Vue, Angular, and other modern frameworks
- 🖱️ **Full Interactivity** - Complete mouse and keyboard support
- 📐 **Resizable Windows** - Automatically adjusts to window size changes
- 🔄 **Multiple Instances** - Open multiple browser windows simultaneously
- 🎯 **Simple API** - Easy-to-use mIRC scripting interface
- 🔧 **Drop-in Replacement** - Compatible with nhtml.dll syntax

## 📋 Requirements

- **Windows 10/11** (32-bit or 64-bit)
- **mIRC 7.x** or later
- **Microsoft Edge WebView2 Runtime** ([Download here](https://developer.microsoft.com/en-us/microsoft-edge/webview2/))

## 🚀 Quick Start

### Installation

1. Download `Xhtml.dll` from the [releases page](../../releases)
2. Copy `Xhtml.dll` to your mIRC root directory
3. Install [WebView2 Runtime](https://developer.microsoft.com/en-us/microsoft-edge/webview2/) if not already installed
4. Load the script: `/load -rs scripts/xhtml.mrc`

### Basic Usage

```mirc
; Open a URL in a browser window
/xhtml https://www.google.com

; Close the browser window
/xhtml.close
```

### Advanced Example

```mirc
alias mybrowser {
  ; Create a custom window
  window -pdoks @MyBrowser 100 100 1200 800
  
  ; Attach WebView2 to the window
  dll Xhtml.dll attach $window(@MyBrowser).hwnd
  
  ; Wait for initialization and navigate
  .timer 1 2 dll Xhtml.dll navigate https://github.com
}
```

## 📚 API Reference

### Functions

| Function | Description | Usage |
|----------|-------------|-------|
| `attach` | Attach WebView2 to a window | `$dll(Xhtml.dll, attach, <HWND>)` |
| `navigate` | Navigate to a URL | `$dll(Xhtml.dll, navigate, <URL>)` |
| `detach` | Detach and cleanup WebView2 | `$dll(Xhtml.dll, detach, <HWND>)` |
| `resize` | Resize browser to window | `$dll(Xhtml.dll, resize, <HWND>)` |
| `goback` | Navigate back | `$dll(Xhtml.dll, goback, <HWND>)` |
| `goforward` | Navigate forward | `$dll(Xhtml.dll, goforward, <HWND>)` |
| `refresh` | Reload current page | `$dll(Xhtml.dll, refresh, <HWND>)` |
| `stop` | Stop page loading | `$dll(Xhtml.dll, stop, <HWND>)` |
| `geturl` | Get current URL | `$dll(Xhtml.dll, geturl, <HWND>)` |

### Return Values

- `OK` - Operation successful
- `ERROR: <message>` - Operation failed with error message

## 🔨 Building from Source

### Prerequisites

- Visual Studio 2019 or later
- Windows SDK
- NuGet Package Manager

### Build Steps

1. Clone the repository:
   ```bash
   git clone https://github.com/yourusername/xhtmlMirc.git
   cd xhtmlMirc
   ```

2. Restore NuGet packages:
   ```bash
   cd src
   nuget restore packages.config -PackagesDirectory packages
   ```

3. Open `Xhtml.sln` in Visual Studio

4. Build the solution:
   - Select `Release` configuration
   - Select `Win32` platform (for 32-bit mIRC) or `x64` (for 64-bit mIRC)
   - Build → Build Solution (F7)

5. The compiled DLL will be in `src/Release/Xhtml.dll`

## 📖 Examples

### Simple URL Opener

```mirc
alias openurl {
  var %url = $$?="Enter URL:"
  window -pdoks @Browser 100 100 1000 700
  dll Xhtml.dll attach $window(@Browser).hwnd
  .timer 1 2 dll Xhtml.dll navigate %url
}
```

### Web App Dashboard

```mirc
alias dashboard {
  window -pdoks @Dashboard 0 0 $window(-1).w $window(-1).h
  dll Xhtml.dll attach $window(@Dashboard).hwnd
  .timer 1 2 dll Xhtml.dll navigate https://your-dashboard.com
}
```

### Multiple Browser Windows

```mirc
alias multibrowser {
  ; Google
  window -pdoks @Google 50 50 600 500
  dll Xhtml.dll attach $window(@Google).hwnd
  .timer 1 2 dll Xhtml.dll navigate https://www.google.com
  
  ; YouTube
  window -pdoks @YouTube 700 50 600 500
  dll Xhtml.dll attach $window(@YouTube).hwnd
  .timer 1 2 dll Xhtml.dll navigate https://www.youtube.com
}
```

## 🆚 Comparison with nhtml.dll

| Feature | nhtml.dll | Xhtml.dll |
|---------|-----------|-----------|
| Web Engine | Internet Explorer | Edge Chromium |
| HTML5 Support | ❌ Limited | ✅ Full |
| Modern JavaScript | ❌ No | ✅ Yes |
| React/Vue/Angular | ❌ No | ✅ Yes |
| WebGL | ❌ No | ✅ Yes |
| Active Development | ❌ Discontinued | ✅ Active |
| Security Updates | ❌ No | ✅ Yes |

## 🐛 Troubleshooting

### Browser window appears gray/blank

- Ensure WebView2 Runtime is installed
- Wait 2-3 seconds after `attach` before calling `navigate`
- Try manually resizing the window

### DLL fails to load

- Verify you're using the correct architecture (32-bit DLL for 32-bit mIRC)
- Check that `Xhtml.dll` is in the mIRC root directory
- Ensure WebView2 Runtime is installed

### Mouse clicks don't work

- Make sure you're using the latest version of Xhtml.dll
- Verify the window was created with the `-s` flag for resizing

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- Microsoft Edge WebView2 team for the excellent web rendering engine
- mIRC community for continued support and testing
- Original nhtml.dll developers for inspiration

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📧 Support

- **Issues**: [GitHub Issues](../../issues)
- **Discussions**: [GitHub Discussions](../../discussions)

## 🔗 Links

- [mIRC Official Website](https://www.mirc.com/)
- [WebView2 Documentation](https://docs.microsoft.com/en-us/microsoft-edge/webview2/)
- [WebView2 Runtime Download](https://developer.microsoft.com/en-us/microsoft-edge/webview2/)

---

**Made with ❤️ for the mIRC community**
