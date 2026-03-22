# API Documentation

Complete reference for all Xhtml.dll functions.

## Function Reference

### attach

Attaches a WebView2 browser instance to an mIRC window.

**Syntax:**
```mirc
$dll(Xhtml.dll, attach, <HWND>)
```

**Parameters:**
- `HWND` - Window handle obtained from `$window(@WindowName).hwnd`

**Returns:**
- `OK` - Successfully attached
- `ERROR: No HWND provided` - Missing window handle
- `ERROR: Invalid HWND` - Window handle is invalid
- `ERROR: Already attached` - Window already has a WebView2 instance
- `ERROR: Failed to create container window` - Container creation failed
- `ERROR: Failed to create WebView2` - WebView2 initialization failed

**Example:**
```mirc
window -pdoks @Browser 100 100 800 600
var %result = $dll(Xhtml.dll, attach, $window(@Browser).hwnd)
if (OK isin %result) {
  echo -a Browser attached successfully
}
```

**Notes:**
- WebView2 initializes asynchronously (takes 1-3 seconds)
- Wait before calling `navigate` to ensure initialization completes
- Each window can only have one WebView2 instance

---

### navigate

Navigates the browser to a specified URL.

**Syntax:**
```mirc
$dll(Xhtml.dll, navigate, <URL>)
```

**Parameters:**
- `URL` - Web address to navigate to (http://, https://, file://)

**Returns:**
- `OK` - Navigation started successfully
- `ERROR: No URL provided` - Missing URL parameter
- `ERROR: No WebView attached` - No active WebView2 instance
- `ERROR: WebView not initialized` - WebView2 still initializing
- `ERROR: Navigation failed` - Navigation request failed

**Example:**
```mirc
; Simple navigation
dll Xhtml.dll navigate https://www.google.com

; With error checking
var %result = $dll(Xhtml.dll, navigate, https://github.com)
if (ERROR isin %result) {
  echo -a Navigation failed: %result
}
```

**Notes:**
- Wait 2-3 seconds after `attach` before calling `navigate`
- Supports http://, https://, and file:// protocols
- Navigation is asynchronous (page may not load immediately)

---

### detach

Detaches and cleans up the WebView2 instance from a window.

**Syntax:**
```mirc
$dll(Xhtml.dll, detach, <HWND>)
```

**Parameters:**
- `HWND` - Window handle (optional, uses first instance if omitted)

**Returns:**
- `OK` - Successfully detached
- `ERROR: No WebView attached` - No instance found

**Example:**
```mirc
; Detach specific window
dll Xhtml.dll detach $window(@Browser).hwnd

; Detach first instance
dll Xhtml.dll detach $null

; Before closing window
on *:CLOSE:@Browser: {
  dll Xhtml.dll detach $window(@Browser).hwnd
}
```

**Notes:**
- Always call before closing the window
- Releases all WebView2 resources
- Destroys the container window

---

### resize

Resizes the browser to match the window's current size.

**Syntax:**
```mirc
$dll(Xhtml.dll, resize, <HWND>)
```

**Parameters:**
- `HWND` - Window handle (optional, uses first instance if omitted)

**Returns:**
- `OK` - Successfully resized
- `ERROR: No WebView attached` - No instance found
- `ERROR: WebView not initialized` - WebView2 not ready
- `ERROR: Resize failed` - Resize operation failed

**Example:**
```mirc
; Manual resize
dll Xhtml.dll resize $window(@Browser).hwnd

; Auto-resize on window size change
on *:SIGNAL:RESIZE_@Browser: {
  dll Xhtml.dll resize $window(@Browser).hwnd
}

alias -l checksize {
  if ($window(@Browser)) {
    var %w = $window(@Browser).w
    var %h = $window(@Browser).h
    if (%w != %lastw || %h != %lasth) {
      set -u10 %lastw %w
      set -u10 %lasth %h
      .signal RESIZE_@Browser
    }
    .timer 1 0.5 checksize
  }
}
```

---

### goback

Navigates to the previous page in history.

**Syntax:**
```mirc
$dll(Xhtml.dll, goback, <HWND>)
```

**Parameters:**
- `HWND` - Window handle (optional)

**Returns:**
- `OK` - Successfully navigated back
- `ERROR: No WebView attached` - No instance found
- `ERROR: WebView not initialized` - WebView2 not ready
- `ERROR: GoBack failed` - Operation failed (possibly no history)

**Example:**
```mirc
dll Xhtml.dll goback $window(@Browser).hwnd
```

---

### goforward

Navigates to the next page in history.

**Syntax:**
```mirc
$dll(Xhtml.dll, goforward, <HWND>)
```

**Parameters:**
- `HWND` - Window handle (optional)

**Returns:**
- `OK` - Successfully navigated forward
- `ERROR: No WebView attached` - No instance found
- `ERROR: WebView not initialized` - WebView2 not ready
- `ERROR: GoForward failed` - Operation failed (possibly no forward history)

**Example:**
```mirc
dll Xhtml.dll goforward $window(@Browser).hwnd
```

---

### refresh

Reloads the current page.

**Syntax:**
```mirc
$dll(Xhtml.dll, refresh, <HWND>)
```

**Parameters:**
- `HWND` - Window handle (optional)

**Returns:**
- `OK` - Successfully refreshed
- `ERROR: No WebView attached` - No instance found
- `ERROR: WebView not initialized` - WebView2 not ready
- `ERROR: Refresh failed` - Operation failed

**Example:**
```mirc
dll Xhtml.dll refresh $window(@Browser).hwnd
```

---

### stop

Stops loading the current page.

**Syntax:**
```mirc
$dll(Xhtml.dll, stop, <HWND>)
```

**Parameters:**
- `HWND` - Window handle (optional)

**Returns:**
- `OK` - Successfully stopped
- `ERROR: No WebView attached` - No instance found
- `ERROR: WebView not initialized` - WebView2 not ready
- `ERROR: Stop failed` - Operation failed

**Example:**
```mirc
dll Xhtml.dll stop $window(@Browser).hwnd
```

---

### geturl

Retrieves the current URL from the browser.

**Syntax:**
```mirc
$dll(Xhtml.dll, geturl, <HWND>)
```

**Parameters:**
- `HWND` - Window handle (optional)

**Returns:**
- Current URL string
- `ERROR: No WebView attached` - No instance found
- `ERROR: WebView not initialized` - WebView2 not ready
- `ERROR: GetURL failed` - Operation failed

**Example:**
```mirc
var %url = $dll(Xhtml.dll, geturl, $window(@Browser).hwnd)
echo -a Current URL: %url
```

---

### status

Returns debug information about active WebView2 instances.

**Syntax:**
```mirc
$dll(Xhtml.dll, status, $null)
```

**Returns:**
- `Instances: <count> | HWND:<hwnd> Ready:<YES/NO> ...`

**Example:**
```mirc
var %status = $dll(Xhtml.dll, status, $null)
echo -a %status
; Output: Instances: 2 | HWND:123456 Ready:YES | HWND:789012 Ready:NO
```

**Notes:**
- Useful for debugging
- Shows all active instances and their initialization state

---

## Best Practices

### Initialization Pattern

Always wait for WebView2 to initialize before navigating:

```mirc
alias openbrowser {
  window -pdoks @Browser 100 100 800 600
  dll Xhtml.dll attach $window(@Browser).hwnd
  .timer 1 2 dll Xhtml.dll navigate https://example.com
}
```

### Error Handling

Check return values for errors:

```mirc
var %result = $dll(Xhtml.dll, navigate, %url)
if (ERROR isin %result) {
  echo -a Failed: %result
  halt
}
```

### Resource Cleanup

Always detach before closing windows:

```mirc
on *:CLOSE:@Browser: {
  dll Xhtml.dll detach $window(@Browser).hwnd
}
```

### Window Creation

Use proper flags for resizable windows:

```mirc
; -p = picture window
; -d = desktop window
; -o = on top
; -k = lock size (omit for resizable)
; -s = sizeable (resizable)
window -pdoks @Browser 100 100 800 600
```

## Common Patterns

### Simple Browser

```mirc
alias browser {
  var %url = $$?="Enter URL:"
  window -pdoks @Browser 100 100 1000 700
  dll Xhtml.dll attach $window(@Browser).hwnd
  .timer 1 2 dll Xhtml.dll navigate %url
}
```

### Browser with Navigation Controls

```mirc
alias browser {
  window -pdoks @Browser 100 100 1000 700
  dll Xhtml.dll attach $window(@Browser).hwnd
  .timer 1 2 dll Xhtml.dll navigate https://www.google.com
}

alias browser.back { dll Xhtml.dll goback $window(@Browser).hwnd }
alias browser.forward { dll Xhtml.dll goforward $window(@Browser).hwnd }
alias browser.refresh { dll Xhtml.dll refresh $window(@Browser).hwnd }
alias browser.stop { dll Xhtml.dll stop $window(@Browser).hwnd }
alias browser.go {
  var %url = $$?="Enter URL:"
  dll Xhtml.dll navigate %url
}
```

### Auto-Resizing Browser

```mirc
alias browser {
  window -pdoks @Browser 100 100 1000 700
  dll Xhtml.dll attach $window(@Browser).hwnd
  .timer 1 2 browser.nav
  browser.startresize
}

alias -l browser.nav {
  dll Xhtml.dll navigate https://www.google.com
}

alias -l browser.startresize {
  .timer 1 0.5 browser.checksize
}

alias -l browser.checksize {
  if ($window(@Browser)) {
    var %w = $window(@Browser).w
    var %h = $window(@Browser).h
    if (%w != %browser.lastw || %h != %browser.lasth) {
      set -u10 %browser.lastw %w
      set -u10 %browser.lasth %h
      dll Xhtml.dll resize $window(@Browser).hwnd
    }
    .timer 1 0.5 browser.checksize
  }
}
```
