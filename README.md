# COMTool / COMAgent

A Windows desktop communication utility implemented in four languages. The C++ core provides synchronous and asynchronous serial and TCP communication through a native DLL. Python, C# and TypeScript (Electron) provide independent graphical applications using the same library.

## Repository structure

```text
COM/
├── cpp/                         # C++20 core, CLI and native DLL
│   └── tests/                    # GoogleTest / GoogleMock unit tests
├── Python/                      # Python / CustomTkinter GUI
│   ├── comtool/                  # ctypes wrapper and native DLL
│   ├── assets/                   # Application icons
│   ├── main.py
│   └── requirements.txt
├── CSharp/
│   └── COMAgent/
│       ├── COMAgent.app/         # WPF application
│       │   ├── Assets/
│       │   └── Native/           # Native DLL
│       └── COMAgent.Native/     # Managed P/Invoke wrapper
├── TypeScript/                  # Electron + React + TypeScript GUI
│   ├── src/
│   │   ├── main/                 # Main process: serial/TCP engines, IPC, native bindings (koffi)
│   │   ├── preload/
│   │   ├── renderer/             # React UI
│   │   └── shared/               # Shared types
│   ├── resources/                # Native DLL and icons
│   ├── electron-builder.yml
│   └── package.json
├── .gitignore
└── README.md
```

The applications support serial port selection, configurable baud rate and timeout, and TCP client connections configured by IP address, port and timeout. Both connection types support TEXT/HEX communication and saving communication logs.

## 1. C++ — Native library

### Prerequisites

- Windows x64
- MSYS2 with the UCRT64 MinGW-w64 toolchain (GCC/G++)
- CMake and Ninja

If the toolchain is not installed, open the **MSYS2 UCRT64** terminal and install the required packages (update MSYS2 first if necessary):

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

### Configure and build

Open PowerShell in the repository root. Add the UCRT64 tools to the current session's PATH (adjust the MSYS2 installation path if necessary):

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S cpp -B cpp/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build cpp/build
```

This assumes a fresh CMake build directory and the project's existing output configuration. If `cpp/build` was configured with another generator or toolchain, remove that generated build directory before reconfiguring, or use a separate build directory and adjust the paths below.

Expected output:

```text
cpp/build/bin/
├── COMTool.exe
└── COMTool.dll
```

`COMTool.exe` is the C++ command-line application. `COMTool.dll` is the native library required by all GUI applications.

### Check native dependencies

The existing CMake configuration statically links the MinGW runtime libraries. Verify the resulting DLL:

```powershell
objdump -p cpp/build/bin/COMTool.dll | Select-String "DLL Name"
```

The DLL should not directly depend on `libstdc++-6.dll`, `libgcc_s_seh-1.dll` or `libwinpthread-1.dll`. Windows system libraries and UCRT imports are expected.

### Copy the native DLL

Run from the repository root after building or updating the C++ library:

```powershell
New-Item -ItemType Directory -Force Python/comtool | Out-Null
New-Item -ItemType Directory -Force CSharp/COMAgent/COMAgent.app/Native | Out-Null
New-Item -ItemType Directory -Force TypeScript/resources | Out-Null

Copy-Item cpp/build/bin/COMTool.dll Python/comtool/COMTool.dll -Force
Copy-Item cpp/build/bin/COMTool.dll CSharp/COMAgent/COMAgent.app/Native/COMTool.dll -Force
Copy-Item cpp/build/bin/COMTool.dll TypeScript/resources/COMTool.dll -Force
```

Use the x64 DLL for all applications. Close any running applications before replacing their DLL copies.

## 2. Python — COMTool

### Prerequisites

- Python x64 (with Tkinter and pip)
- The C++ DLL copied to `Python/comtool/COMTool.dll`
- `requirements.txt`, including CustomTkinter, pyserial and auto-py-to-exe (build tool)

### Create the environment and run the application

Open PowerShell in the `Python` directory:

```powershell
python -m venv .venv
.\.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
python main.py
```

### Build a single executable

Launch the packaging tool from the activated environment:

```powershell
auto-py-to-exe
```

Configure the following options:

| Setting | Value |
| --- | --- |
| Script Location | `Python/main.py` |
| Onefile | One File |
| Console Window | Window Based (hide the console) |
| Icon | `Python/assets/favicon.ico` |
| Advanced → `--name` | `COMTool` |
| Advanced → `--collect-all` | `customtkinter` |

Under **Additional Files**, add both folders and set their destinations explicitly:

| Source folder (relative to `Python/`) | Destination |
| --- | --- |
| `comtool/` | `comtool/` |
| `assets/` | `assets/` |

These destinations preserve the paths used by the application's DLL loader and icon resources.

Click **Convert .PY to .EXE**. The resulting `COMTool.exe` is located in the configured output directory. It includes the Python runtime, dependencies, native DLL and application resources.

Optionally export the auto-py-to-exe configuration to JSON and keep it in the repository. Review any absolute paths when using it on a different computer.

## 3. C# — COMAgent

### Prerequisites

- Visual Studio Community with the **.NET desktop development** workload
- .NET 10 SDK with WPF support
- The C++ DLL copied to `CSharp/COMAgent/COMAgent.app/Native/COMTool.dll`

### Build and run

1. Open the COMAgent solution in Visual Studio.
2. Restore NuGet packages (normally automatic during build).
3. Set `COMAgent.app` as the startup project.
4. Select `Debug` or `Release` and build the solution.
5. Press `F5` to run the application.

`COMAgent.app` references `COMAgent.Native`, which provides the managed wrapper around `COMTool.dll`. The `System.IO.Ports` package is used for COM port enumeration.

### Publish a single executable

Keep the single-file settings in `COMAgent.app.csproj` or its publish profile. In particular, ensure that the native DLL is copied to the publish output and included in the bundle. The configuration used for a DLL loaded by name (`DllImport("COMTool.dll")`) is:

```xml
<PropertyGroup>
  <AssemblyName>COMAgent</AssemblyName>
  <RuntimeIdentifier>win-x64</RuntimeIdentifier>
  <SelfContained>true</SelfContained>
  <PublishSingleFile>true</PublishSingleFile>
  <IncludeNativeLibrariesForSelfExtract>true</IncludeNativeLibrariesForSelfExtract>
  <IncludeAllContentForSelfExtract>true</IncludeAllContentForSelfExtract>
  <EnableCompressionInSingleFile>true</EnableCompressionInSingleFile>
  <PublishTrimmed>false</PublishTrimmed>
  <DebugType>none</DebugType>
  <DebugSymbols>false</DebugSymbols>
</PropertyGroup>

<ItemGroup>
  <Content Include="Native\COMTool.dll">
    <TargetPath>COMTool.dll</TargetPath>
    <CopyToOutputDirectory>PreserveNewest</CopyToOutputDirectory>
    <CopyToPublishDirectory>PreserveNewest</CopyToPublishDirectory>
    <ExcludeFromSingleFile>false</ExcludeFromSingleFile>
  </Content>
</ItemGroup>
```

Merge these settings with the existing project file; do not duplicate the `Content` item. Preserve the existing WPF, icon, project reference and NuGet settings. If using the configuration above, `ComNative.cs` must load `COMTool.dll` by name rather than `Native\COMTool.dll`.

**Visual Studio:**

1. Right-click `COMAgent.app` and select **Publish**.
2. Select **Folder** as the target and create a publish profile.
3. Review the profile settings:

| Setting | Value |
| --- | --- |
| Configuration | Release |
| Target Framework | net10.0-windows |
| Deployment Mode | Self-contained |
| Target Runtime | win-x64 |
| Produce single file | Enabled |
| Enable ReadyToRun | Disabled |
| Trim unused code | Disabled |

4. Click **Publish** and locate `COMAgent.exe` in the selected output directory.

**Command-line alternative:** from the repository root, with the project settings above in place:

```powershell
dotnet publish CSharp/COMAgent/COMAgent.app/COMAgent.app.csproj -c Release -o CSharp/COMAgent/COMAgent.app/publish -p:DebugType=None -p:DebugSymbols=false
```

The `publish` directory should contain `COMAgent.exe` without additional files required for normal application use. The executable contains the .NET runtime, managed assemblies and native library. Some resources are extracted at runtime.

## 4. TypeScript — COMTool (Electron)

### Prerequisites

- Windows x64
- Node.js (current LTS) and npm
- The C++ DLL copied to `TypeScript/resources/COMTool.dll`

The application uses Electron, React, Tailwind CSS and electron-vite. The main process calls the native library through [koffi](https://koffi.dev/) (`src/main/native/native.ts`). The DLL is loaded from `resources/` in development and from the application's `resources` directory when packaged.

### Install and run

Open PowerShell in the `TypeScript` directory:

```powershell
npm install
npm run dev
```

### Lint and type-check

```powershell
npm run lint
npm run typecheck
```

`npm run typecheck` checks both the main/preload (`tsconfig.node.json`) and renderer (`tsconfig.web.json`) projects. Use `npm run format` to apply Prettier.

### Build a portable executable

```powershell
npm run build:win
```

This type-checks the project, bundles it with electron-vite and runs electron-builder. `electron-builder.yml` produces a portable x64 build (`dist/COMTool.exe`) and copies `resources/COMTool.dll` next to the application as an extra resource.

The `build:portable` script uses `pnpm`; use it only if pnpm is installed.

## 5. Tests

The C++ core has unit tests based on GoogleTest and GoogleMock (v1.17.0). CMake downloads them with `FetchContent`, so the first configure requires network access. Tests are built together with the project when `BUILD_TESTING` is enabled (the default).

| File | Scope |
| --- | --- |
| `test_basic.cpp` | Minimal sanity checks (arithmetic, buffer size and emptiness) |
| `test_protocol.cpp` | Protocol logic with `FakeCommunicator`: connect/disconnect, last error, handler change, send, receive, behavior without a connection |
| `test_protocol_mock.cpp` | The same scenarios and a full communication sequence with `MockCommunicator` (gmock expectations) |

The tests use fake and mock communicators, so no serial hardware is required.

Build and run from the repository root (with the UCRT64 tools on `PATH`, see section 1):

```powershell
cmake -S cpp -B cpp/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build cpp/build
ctest --test-dir cpp/build --output-on-failure
```

Run a subset by name, for example:

```powershell
ctest --test-dir cpp/build -R ProtocolMockTest --output-on-failure
```

The Python, C# and TypeScript applications have no automated tests yet; for TypeScript use `npm run lint` and `npm run typecheck`.

## 6. Release verification

- [ ] Build the C++ library and verify its dependencies.
- [ ] Run the C++ unit tests (`ctest`).
- [ ] Copy the latest native DLL to all application projects.
- [ ] Build the Python single-file executable.
- [ ] Publish the C# single-file executable.
- [ ] Build the TypeScript portable executable.
- [ ] Launch each executable outside the repository.
- [ ] Check the application icon, COM port refresh, serial settings and TCP connection settings.
- [ ] Verify serial TEXT and HEX loopback, TCP send/receive with a reachable server, disconnect/reconnect, log saving and application shutdown.
- [ ] Test on a clean Windows x64 machine without Python, .NET SDK or MinGW installed.

A compatible USB-to-UART device and its Windows driver (e.g. CP2102) are still required for serial hardware communication.

## 7. Version control

Track source files, CMake files, project files, application assets, dependency declarations (including `package.json` and its lockfile) and reusable packaging/publish configurations. Generated binaries, virtual environments, `node_modules/`, caches and local build outputs (`out/`, `dist/`) are excluded by `.gitignore`.

After a fresh clone, build the C++ project and copy the native DLL before building any GUI. Distribute the finished executables separately, for example as release assets.
