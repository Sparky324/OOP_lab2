cmake_minimum_required(VERSION 3.10)
project(Hex)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

add_executable(hex
        lab/main.cpp
        lab/src/Hex.cpp
)

include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
)

if(WIN32)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(hex_tests
        lab/tests/Hex_tests.cpp
        lab/src/Hex.cpp
)

target_link_libraries(hex_tests
        GTest::gtest_main
)

target_include_directories(hex_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/lab/src
)

include(GoogleTest)
gtest_discover_tests(hex_tests)