cmake_minimum_required(VERSION 3.24)

# When building with Dreamcomp's Windows clang-cl toolchain, select LLVM's
# resource compiler before project() enables languages. This makes CMake use
# its Clang-aware llvm-rc preprocessing path and avoids Ninja's MSVC RC wrapper.
if(WIN32 AND CMAKE_C_COMPILER MATCHES "clang-cl")
  set(CMAKE_RC_COMPILER_INIT llvm-rc)
endif()

project(magic_the_gathering_recomp VERSION 0.9.13 LANGUAGES C CXX)

# Magic: The Gathering (Dreamcast) as a native PC port, built with dreamcomp.
# The framework checkout is local and is not vendored into this repository.
# tools/dc.py passes its own checkout through -DDREAMCOMP_DIR.
set(DREAMCOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dreamcomp" CACHE PATH "dreamcomp checkout")
if(NOT EXISTS "${DREAMCOMP_DIR}/cmake/DreamcompPort.cmake")
  message(FATAL_ERROR "dreamcomp not found at ${DREAMCOMP_DIR}; set -DDREAMCOMP_DIR to your dreamcomp checkout")
endif()

add_subdirectory("${DREAMCOMP_DIR}" dreamcomp)
add_subdirectory(game)
