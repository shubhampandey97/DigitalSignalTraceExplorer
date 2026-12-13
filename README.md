# Digital Signal Trace Explorer

A C++17 and Qt 6 desktop application for exploring digital signal traces.

## Project status

**Current milestone:** Milestone 01 — Project Foundation

The foundation includes the CMake build system, a Qt Widgets desktop application,
GoogleTest infrastructure, and code-quality configuration.

## Technology stack

- C++17
- Qt 6 Widgets
- CMake
- Ninja
- GoogleTest
- MSVC on Windows

## Prerequisites

- Visual Studio 2022 Build Tools with the x64 C++ toolchain
- CMake 3.24 or newer
- Ninja
- Qt 6.12 or newer, MSVC 2022 64-bit kit
- Git
- clang-format
- clang-tidy
- Cppcheck
- Internet access during the first test-enabled CMake configure, to fetch GoogleTest

## Configure the environment

Open a Visual Studio 2022 x64 Developer PowerShell.

Set the Qt installation path:

```powershell
$QtRoot = "C:\Qt\6.12.1\msvc2022_64"
```

## Debug build

```powershell
cmake -S . -B build/debug -G Ninja `
    -DCMAKE_BUILD_TYPE=Debug `
    -DCMAKE_PREFIX_PATH="$QtRoot" `
    -DBUILD_TESTING=ON `
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build/debug
ctest --test-dir build/debug --output-on-failure
```

## Release build

```powershell
cmake -S . -B build/release -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH="$QtRoot" `
    -DBUILD_TESTING=ON `
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build/release
ctest --test-dir build/release --output-on-failure
```

## Run the application

```powershell
$env:PATH = "$QtRoot\bin;$env:PATH"
.\build\debug\digital_signal_trace_explorer.exe
```

## Code quality checks

```powershell
clang-format -i `
    include/dste/AppInfo.h `
    src/main.cpp `
    src/ui/MainWindow.h `
    src/ui/MainWindow.cpp `
    tests/unit/AppInfoTests.cpp

clang-format --dry-run --Werror `
    include/dste/AppInfo.h `
    src/main.cpp `
    src/ui/MainWindow.h `
    src/ui/MainWindow.cpp `
    tests/unit/AppInfoTests.cpp

clang-tidy -p build/release `
    src/main.cpp `
    src/ui/MainWindow.cpp `
    tests/unit/AppInfoTests.cpp

cppcheck `
    --enable=warning,performance,portability `
    --std=c++17 `
    --error-exitcode=1 `
    --inline-suppr `
    -I include `
    -I src `
    src tests
```

## Repository layout

```text
include/dste/     Public project headers
src/              Application source code
src/ui/           Qt Widgets user interface
tests/            Automated tests
docs/             Project documentation
sample_data/      Sample input data
```

## License

See [LICENSE](LICENSE).
