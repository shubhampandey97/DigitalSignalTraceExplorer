cmake_minimum_required(VERSION 3.24)

project(DigitalSignalTraceExplorer
    VERSION 0.1.0
    DESCRIPTION "A desktop application for exploring digital signal traces"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTORCC OFF)

include(CTest)

find_package(Qt6 6.12 REQUIRED COMPONENTS Widgets)

add_executable(digital_signal_trace_explorer
    src/main.cpp
    src/core/Logging.cpp
    src/core/AppSettings.cpp
    src/core/RecentFileHistory.cpp
    include/dste/core/Logging.h
    include/dste/core/AppSettings.h
    include/dste/core/RecentFileHistory.h
    src/ui/MainWindow.cpp
    src/ui/MainWindow.h
)

target_include_directories(digital_signal_trace_explorer
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(digital_signal_trace_explorer
    PRIVATE
        Qt6::Widgets
)

target_compile_features(digital_signal_trace_explorer PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(digital_signal_trace_explorer PRIVATE /W4 /permissive-)
else()
    target_compile_options(digital_signal_trace_explorer PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
    )
endif()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
