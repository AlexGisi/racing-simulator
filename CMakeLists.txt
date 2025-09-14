cmake_minimum_required(VERSION 3.24)

project(racing LANGUAGES C CXX)

# ---------- Options ----------
option(BUILD_SERVER         "Build server"                      OFF)
option(BUILD_GUI            "Build GUI client"                  OFF)
option(BUILD_TESTS          "Build tests"                       ON)
option(ENABLE_LTO           "Enable IPO/LTO for Release builds" OFF)
option(ENABLE_SANITIZERS    "Enable ASan/UBSan in Debug"        OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ---------- Global compile/link tuning ----------
add_library(racing_warnings INTERFACE)
if(MSVC)
    target_compile_options(racing_warnings INTERFACE /W4 /permissive- /Zc:preprocessor /wd4324)
else()
    target_compile_options(racing_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wno-psabi)
endif()

add_library(racing_options INTERFACE)
target_compile_features(racing_options INTERFACE cxx_std_20)
if(MSVC)
    target_compile_options(racing_options INTERFACE /EHsc /bigobj)
else()
    target_compile_options(racing_options INTERFACE -fno-omit-frame-pointer)
endif()

if(ENABLE_SANITIZERS AND CMAKE_BUILD_TYPE MATCHES Debug AND NOT MSVC)
    add_link_options(-fsanitize=address,undefined)
    target_compile_options(racing_options INTERFACE -fsanitize=address,undefined)
endif()

if(ENABLE_LTO)
    include(CheckIPOSupported)
    check_ipo_supported(RESULT ipo_supported OUTPUT ipo_error)
    if(ipo_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELWITHDEBINFO ON)
    endif()
endif()

# Helper to apply defaults to targets in subdirs
function(racing_apply_defaults tgt)
    target_link_libraries(${tgt} PRIVATE racing_warnings racing_options)
endfunction()

# ---------- Dependencies (use vcpkg manifest or equivalent) ----------
# find_package(box2d CONFIG REQUIRED)
# find_package(raylib CONFIG REQUIRED)
# find_package(raylib-cpp CONFIG REQUIRED)
# find_package(gRPC CONFIG REQUIRED)
# find_package(protobuf CONFIG REQUIRED)
# find_package(enet CONFIG QUIET)                 # vcpkg name: enet
# if(NOT enet_FOUND)
#     find_package(unofficial-enet CONFIG REQUIRED) # alt vcpkg port name
# endif()
# find_package(zstd CONFIG QUIET)
#
# # Normalize imported target names across package managers
# if(TARGET box2d::box2d AND NOT TARGET box2d)
#     add_library(box2d ALIAS box2d::box2d)
# endif()
# if(TARGET raylib::raylib AND NOT TARGET raylib)
#     add_library(raylib ALIAS raylib::raylib)
# endif()
# if(TARGET raylib-cpp::raylib-cpp AND NOT TARGET raylib_cpp)
#     add_library(raylib_cpp ALIAS raylib-cpp::raylib-cpp)
# endif()
# if(TARGET enet::enet AND NOT TARGET ENet::enet)
#     add_library(ENet::enet ALIAS enet::enet)
# endif()
# if(TARGET unofficial::enet AND NOT TARGET ENet::enet)
#     add_library(ENet::enet ALIAS unofficial::enet)
# endif()

# ---------- Subdirectories ----------
# add_subdirectory(proto)                     # generates proto_racing (gRPC + Protobuf)

add_subdirectory(sim_core)
# add_subdirectory(sim_core/serialization)

if(BUILD_SERVER)
    add_subdirectory(sim_server)
endif()

if(BUILD_GUI)
    add_subdirectory(client_gui)
endif()

# ---------- Tests ----------

if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_subdirectory(sim_core/tests)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/sim_server/tests/CMakeLists.txt")
        add_subdirectory(sim_server/tests)
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/client_gui/tests/CMakeLists.txt")
        add_subdirectory(client_gui/tests)
    endif()
endif()
