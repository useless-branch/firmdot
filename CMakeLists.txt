cmake_minimum_required(VERSION 3.28)

if(NOT KVASIR_ROOT)
    if(DEFINED ENV{KVASIR_ROOT})
        set(KVASIR_ROOT $ENV{KVASIR_ROOT})
    else()
        message(
            FATAL_ERROR
                "KVASIR_ROOT is not set. Please set it as a CMake variable (-DKVASIR_ROOT=<path>) or environment variable (export KVASIR_ROOT=<path>)"
        )
    endif()
endif()

include(${KVASIR_ROOT}/cmake/kvasir.cmake)

project("FlipDot Matrix" VERSION 0.1.0)

include(${KVASIR_ROOT}/cmake/util.cmake)

FetchContent_Declare(
    aglio
    GIT_REPOSITORY https://github.com/dominicpoeschko/aglio.git
    GIT_TAG master)

FetchContent_MakeAvailable(aglio)

kvasir_executable_variants(
    ""
    SOURCES
    src/main.cpp
    LIBRARIES
    aglio::aglio
    OPTIMIZATION
    size)

