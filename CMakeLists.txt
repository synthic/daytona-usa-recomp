# Daytona - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(Daytona LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(DAYTONA_SOURCES
    src/main.cpp
    src/overrides.cpp
    src/settings.cpp
)

if(WIN32)
    add_executable(Daytona WIN32 ${DAYTONA_SOURCES})
else()
    add_executable(Daytona ${DAYTONA_SOURCES})
endif()

rexglue_setup_target(Daytona)
