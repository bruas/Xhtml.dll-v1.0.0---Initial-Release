# Building from Source

This guide explains how to build Xhtml.dll from source code.

## Prerequisites

### Required Software

1. **Visual Studio 2019 or later**
   - Download: [Visual Studio Community](https://visualstudio.microsoft.com/downloads/)
   - Required workloads:
     - Desktop development with C++
     - Windows 10 SDK (10.0.19041.0 or later)

2. **NuGet Package Manager**
   - Included with Visual Studio
   - Or download standalone: [nuget.exe](https://www.nuget.org/downloads)

3. **Git** (optional, for cloning)
   - Download: [Git for Windows](https://git-scm.com/download/win)

## Build Steps

### 1. Get the Source Code

**Option A: Clone with Git**
```bash
git clone https://github.com/yourusername/xhtmlMirc.git
cd xhtmlMirc
```

**Option B: Download ZIP**
- Download from GitHub
- Extract to a folder
- Open command prompt in that folder

### 2. Restore NuGet Packages

Navigate to the `src` directory and restore packages:

```bash
cd src
nuget restore packages.config -PackagesDirectory packages
```

Or use the provided batch file:
```bash
install_nuget.bat
```

### 3. Build with Visual Studio (GUI)

1. Open `src/Xhtml.sln` in Visual Studio
2. Select build configuration:
   - **Configuration**: Release
   - **Platform**: Win32 (for 32-bit mIRC) or x64 (for 64-bit mIRC)
3. Build the solution:
   - Menu: Build → Build Solution
   - Or press: F7
4. Find the compiled DLL:
   - 32-bit: `src/Release/Xhtml.dll`
   - 64-bit: `src/x64/Release/Xhtml.dll`

### 4. Build with MSBuild (Command Line)

**For 32-bit:**
```bash
cd src
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" Xhtml.vcxproj /p:Configuration=Release /p:Platform=Win32
```

**For 64-bit:**
```bash
cd src
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" Xhtml.vcxproj /p:Configuration=Release /p:Platform=x64
```

Or use the provided batch file:
```bash
build.bat
```

## Project Structure

```
xhtmlMirc/
├── src/
│   ├── Xhtml.cpp           # Main source code
│   ├── Xhtml.def           # DLL exports definition
│   ├── Xhtml.vcxproj       # Visual Studio project file
│   ├── Xhtml.sln           # Visual Studio solution file
│   ├── packages.config     # NuGet packages configuration
│   └── packages/           # NuGet packages (after restore)
├── scripts/
│   ├── xhtml.mrc          # Simple URL opener script
│   └── test.mrc           # Comprehensive test script
├── bin/
│   └── Xhtml.dll          # Compiled DLL (after build)
├── docs/
│   ├── API.md             # API documentation
│   ├── BUILD.md           # This file
│   ├── INSTALLATION.md    # Installation guide
│   └── EXAMPLES.md        # Usage examples
├── README.md              # Project overview
├── LICENSE                # MIT License
├── CHANGELOG.md           # Version history
└── .gitignore            # Git ignore rules
```

## Dependencies

The project uses the following NuGet packages:

- **Microsoft.Web.WebView2** (1.0.2792.45 or later)
  - Provides WebView2 SDK
  - Automatically downloaded during package restore

## Build Configurations

### Release (Recommended)

- Optimized for performance
- No debug symbols
- Smaller file size
- Use for distribution

### Debug

- Includes debug symbols
- Easier to debug
- Larger file size
- Use for development

## Platform Targets

### Win32 (x86)

- For 32-bit mIRC
- Most common configuration
- Output: `Release/Xhtml.dll`

### x64

- For 64-bit mIRC
- Less common
- Output: `x64/Release/Xhtml.dll`

**Important:** Match the DLL architecture to your mIRC version!

## Troubleshooting

### NuGet Restore Fails

**Error:** "Unable to find package"

**Solution:**
```bash
# Clear NuGet cache
nuget locals all -clear

# Restore again
nuget restore packages.config -PackagesDirectory packages
```

### MSBuild Not Found

**Error:** "MSBuild is not recognized"

**Solution:**
1. Find MSBuild location:
   ```bash
   dir "C:\Program Files\Microsoft Visual Studio" /s /b | findstr MSBuild.exe
   ```
2. Use full path or add to PATH

### WebView2 SDK Missing

**Error:** "Cannot find WebView2.h"

**Solution:**
```bash
# Ensure packages are restored
cd src
nuget restore packages.config -PackagesDirectory packages

# Verify packages folder exists
dir packages
```

### Build Errors

**Error:** "C1083: Cannot open include file"

**Solution:**
- Ensure Windows SDK is installed
- Check Visual Studio installation
- Repair Visual Studio if needed

## Advanced Build Options

### Custom Output Directory

Edit `Xhtml.vcxproj` and modify:
```xml
<OutDir>$(SolutionDir)bin\$(Platform)\$(Configuration)\</OutDir>
```

### Compiler Optimizations

For maximum performance, edit project properties:
- C/C++ → Optimization → Maximum Optimization (/O2)
- C/C++ → Code Generation → Favor Size Or Speed → Favor fast code (/Ot)

### Static Linking

To avoid runtime dependencies:
- C/C++ → Code Generation → Runtime Library → Multi-threaded (/MT)

## Testing the Build

After building, test the DLL:

1. Copy `Xhtml.dll` to mIRC directory
2. Load test script:
   ```mirc
   /load -rs scripts/test.mrc
   ```
3. Run test:
   ```mirc
   /testxhtml
   ```

## Continuous Integration

For automated builds, see `.github/workflows/build.yml` (if using GitHub Actions).

## Contributing

When submitting code:

1. Follow existing code style
2. Test both 32-bit and 64-bit builds
3. Update documentation if adding features
4. Add entries to CHANGELOG.md

## Getting Help

If you encounter build issues:

1. Check this guide
2. Search [existing issues](https://github.com/yourusername/xhtmlMirc/issues)
3. Create a [new issue](https://github.com/yourusername/xhtmlMirc/issues/new) with:
   - Visual Studio version
   - Windows version
   - Complete error message
   - Build configuration used
