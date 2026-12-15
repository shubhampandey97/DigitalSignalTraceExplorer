# Digital Signal Trace Explorer

A C++17 and Qt 6 desktop application for exploring digital signal traces.

## Project status

**Current milestone:** Milestone 02 — C++ Engineering Foundation

**Implemented in Milestone 02:**
- `dste::ProjectError` for application-level exceptional failures.
- Qt logging categories for core and UI components.
- Application startup, main-window initialization, and shutdown logging.
- Persistent application preferences using `QSettings`.
- Theme and recent-file-limit configuration with input validation.
- RAII and smart-pointer ownership examples covered by unit tests.
- Recent-file history using `std::vector`, `std::unordered_map`, `std::filesystem`, `std::chrono`, `std::optional`, and `std::string_view`.
- Automated GoogleTest coverage for the new core components.

**Milestone 02 validation:** Debug and Release builds completed, and both GoogleTest suites passed 35/35 tests. clang-format and clang-tidy checks completed. Cppcheck completed without findings on the five production source files. See `docs/PROJECT_PROGRESS.md` for details.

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

Open **x64 Native Tools Command Prompt for VS 2022**.

Set the Qt installation and runtime paths:

```bat
set "QtRoot=C:\Qt\6.12.1\msvc2022_64"
set "PATH=%QtRoot%\bin;%PATH%"
```

Run the remaining commands from the repository root.

## Debug build

```bat
cmake -S . -B build/debug -G Ninja ^
  -DCMAKE_BUILD_TYPE=Debug ^
  -DCMAKE_PREFIX_PATH="%QtRoot%" ^
  -DBUILD_TESTING=ON ^
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build/debug

ctest --test-dir build/debug --output-on-failure
```

## Release build

```bat
cmake -S . -B build/release -G Ninja ^
  -DCMAKE_BUILD_TYPE=Release ^
  -DCMAKE_PREFIX_PATH="%QtRoot%" ^
  -DBUILD_TESTING=ON ^
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build/release

ctest --test-dir build/release --output-on-failure
```

## Run the application

After building the Debug configuration:

```bat
set "PATH=%QtRoot%\bin;%PATH%"
build\debug\digital_signal_trace_explorer.exe
```

## Code quality checks

Run clang-format verification on project headers and source files:

```bat
for /R include %f in (*.h) do @clang-format --dry-run --Werror "%f"
for /R src %f in (*.h) do @clang-format --dry-run --Werror "%f"
for /R src %f in (*.cpp) do @clang-format --dry-run --Werror "%f"
for /R tests %f in (*.h) do @clang-format --dry-run --Werror "%f"
for /R tests %f in (*.cpp) do @clang-format --dry-run --Werror "%f"
```

Run clang-tidy using the Debug compilation database:

```bat
for /R src %f in (*.cpp) do @clang-tidy -p build/debug "%f"
for /R tests %f in (*.cpp) do @clang-tidy -p build/debug "%f"
```

Run Cppcheck on production source files:

```bat
cppcheck ^
  --enable=warning,performance,portability ^
  --std=c++17 ^
  --error-exitcode=1 ^
  --suppress=unknownMacro:include/dste/core/Logging.h ^
  -I include ^
  src
```

The narrowly scoped suppression is needed because Cppcheck does not resolve Qt's `Q_DECLARE_LOGGING_CATEGORY` macro in this configuration. The scan covers the production source tree and does not include generated build files or third-party GoogleTest sources.

## Repository layout

```text
include/
  dste/
    AppInfo.h
    core/
      AppSettings.h
      Logging.h
      ProjectError.h
      RecentFileHistory.h

src/
  core/
    AppSettings.cpp
    Logging.cpp
    RecentFileHistory.cpp
  ui/
    MainWindow.cpp
    MainWindow.h
  main.cpp

tests/
  unit/
  CMakeLists.txt

docs/
  PROJECT_PROGRESS.md

sample_data/
```

## License

See [LICENSE](LICENSE).
