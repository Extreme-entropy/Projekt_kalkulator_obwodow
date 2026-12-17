cmake_minimum_required(VERSION 3.16)
project(kalkulator_obwodow_dc VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

add_library(obwody_lib STATIC
    src/rezystor.cpp
    src/polaczenia.cpp
    src/zrodlo_napiecia.cpp
    src/obwod_dc.cpp
    src/parser_obwodu.cpp
)

target_include_directories(obwody_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(obwody_lib PRIVATE /W4)
else()
    target_compile_options(obwody_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(kalkulator_obwodow src/main.cpp)
target_link_libraries(kalkulator_obwodow PRIVATE obwody_lib)

enable_testing()

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(testy_obwodu tests/testy_obwodu.cpp)
target_link_libraries(testy_obwodu PRIVATE obwody_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(testy_obwodu)