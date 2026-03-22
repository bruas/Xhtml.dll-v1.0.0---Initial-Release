# Installation Guide

This guide will help you install and set up Xhtml.dll for mIRC.

## Prerequisites

Before installing Xhtml.dll, ensure you have:

1. **Windows 10 or Windows 11**
   - 32-bit or 64-bit version

2. **mIRC 7.x or later**
   - Download from [mirc.com](https://www.mirc.com/)
   - Check your mIRC version: `/version`
   - Check architecture: `$bits` (returns 32 or 64)

3. **Microsoft Edge WebView2 Runtime**
   - Usually pre-installed on Windows 11
   - Download if needed: [WebView2 Runtime](https://developer.microsoft.com/en-us/microsoft-edge/webview2/)

## Installation Steps

### Option 1: Binary Installation (Recommended)

1. **Download the DLL**
   - Go to the [Releases page](https://github.com/yourusername/xhtmlMirc/releases)
   - Download `Xhtml.dll` (for 32-bit mIRC) or `Xhtml-x64.dll` (for 64-bit mIRC)

2. **Copy to mIRC Directory**
   ```
   Copy Xhtml.dll to your mIRC root directory
   Example: C:\Users\YourName\AppData\Roaming\mIRC\
   ```

3. **Install WebView2 Runtime** (if not already installed)
   - Download from [Microsoft](https://developer.microsoft.com/en-us/microsoft-edge/webview2/)
   - Run the installer
   - Restart your computer if prompted

4. **Load the Script**
   - Copy `xhtml.mrc` to your mIRC directory
   - In mIRC: `/load -rs xhtml.mrc`

5. **Test the Installation**
   ```mirc
   /xhtml https://www.google.com
   ```

### Option 2: Build from Source

See [BUILD.md](BUILD.md) for detailed build instructions.

## Verification

To verify the installation is working correctly:

1. **Load the test script:**
   ```mirc
   /load -rs scripts/test.mrc
   ```

2. **Run the test:**
   ```mirc
   /testxhtml
   ```

3. **Expected result:**
   - A window titled `@TestXhtml` should appear
   - After 3 seconds, Google should load in the window
   - You should be able to click and interact with the page
   - The window should be resizable

## Troubleshooting

### DLL Won't Load

**Error: "Unable to load DLL"**

- Verify the DLL is in the correct directory
- Check you're using the right architecture (32-bit vs 64-bit)
- Ensure WebView2 Runtime is installed
- Try running mIRC as administrator

### Window Appears Gray/Blank

**Browser content doesn't render**

1. Verify WebView2 Runtime is installed:
   - Open Edge browser
   - Go to `edge://settings/help`
   - Check version

2. Wait longer for initialization:
   - Increase timer delay: `.timer 1 5 dll Xhtml.dll navigate <url>`

3. Try manual resize:
   ```mirc
   /dll Xhtml.dll resize $window(@YourWindow).hwnd
   ```

### Mouse Clicks Don't Work

**Can't interact with web content**

- Ensure you're using the latest version of Xhtml.dll
- Verify window was created with `-s` flag:
  ```mirc
  window -pdoks @Browser 100 100 800 600
  ```

### Multiple Instances Issue

**Error: "Already attached"**

- Each window can only have one WebView2 instance
- Close existing instance first:
  ```mirc
  /dll Xhtml.dll detach $window(@YourWindow).hwnd
  ```

## Uninstallation

To remove Xhtml.dll:

1. **Unload scripts:**
   ```mirc
   /unload -rs xhtml.mrc
   /unload -rs test.mrc
   ```

2. **Close all browser windows:**
   ```mirc
   /xhtml.close
   ```

3. **Exit mIRC completely**

4. **Delete files:**
   - Delete `Xhtml.dll` from mIRC directory
   - Delete `xhtml.mrc` and `test.mrc` if desired

5. **Optional: Uninstall WebView2 Runtime**
   - Only if not used by other applications
   - Control Panel → Programs → Uninstall

## Next Steps

- Read the [API Documentation](API.md)
- Check out [Examples](EXAMPLES.md)
- Join the community discussions

## Getting Help

If you encounter issues:

1. Check the [Troubleshooting](#troubleshooting) section above
2. Search [existing issues](https://github.com/yourusername/xhtmlMirc/issues)
3. Create a [new issue](https://github.com/yourusername/xhtmlMirc/issues/new) with:
   - mIRC version (`/version`)
   - Windows version
   - Error messages
   - Steps to reproduce
