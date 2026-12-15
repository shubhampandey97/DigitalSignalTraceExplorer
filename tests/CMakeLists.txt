include(FetchContent)

if(MSVC)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

add_executable(dste_tests
    unit/AppInfoTests.cpp
    unit/ProjectErrorTests.cpp
    unit/LoggingTests.cpp
    unit/AppSettingsTests.cpp
    unit/OwnershipTests.cpp
    unit/RecentFileHistoryTests.cpp
    ../src/core/Logging.cpp
    ../src/core/AppSettings.cpp
    ../src/core/RecentFileHistory.cpp
)

target_include_directories(dste_tests
    PRIVATE
        "${PROJECT_SOURCE_DIR}/include"
)

target_link_libraries(dste_tests
    PRIVATE
        GTest::gtest_main
        Qt6::Core
)

target_compile_features(dste_tests PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(dste_tests PRIVATE /W4 /permissive-)
else()
    target_compile_options(dste_tests PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
    )
endif()

include(GoogleTest)
gtest_discover_tests(dste_tests)
