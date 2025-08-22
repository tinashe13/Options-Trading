cmake_minimum_required(VERSION 3.20)

project(OptionsTrading LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(${CMAKE_SOURCE_DIR}/cmake/Options.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/Warnings.cmake)

option(ENABLE_LTO "Enable Link Time Optimization" ON)
option(ENABLE_ASAN "Enable AddressSanitizer (Debug only)" OFF)
option(ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer (Debug only)" OFF)
option(ENABLE_FIX "Enable FIX connectivity (QuickFIX)" OFF)

if (CMAKE_BUILD_TYPE STREQUAL "")
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Global compile options
if (MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wdouble-promotion -Wformat=2)
  add_compile_options("$<$<CONFIG:Release>:-O3;-march=native;-ffast-math;-fno-omit-frame-pointer;-fno-exceptions;-fno-rtti>")
  add_link_options("$<$<CONFIG:Release>:-Wl,--as-needed>")
endif()

if(ENABLE_LTO AND NOT MSVC)
  include(CheckIPOSupported)
  check_ipo_supported(RESULT ipo_supported OUTPUT ipo_output)
  if(ipo_supported)
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
  endif()
endif()

if(ENABLE_ASAN AND CMAKE_BUILD_TYPE MATCHES "Debug|RelWithDebInfo")
  add_compile_options(-fsanitize=address)
  add_link_options(-fsanitize=address)
endif()

if(ENABLE_UBSAN AND CMAKE_BUILD_TYPE MATCHES "Debug|RelWithDebInfo")
  add_compile_options(-fsanitize=undefined)
  add_link_options(-fsanitize=undefined)
endif()

include_directories(${CMAKE_SOURCE_DIR}/include)

enable_testing()

add_subdirectory(src)
add_subdirectory(tests)

