cmake_minimum_required(VERSION 2.8)
cmake_policy(SET CMP0011 NEW)

# Enable tests
enable_testing()

# Project ID.
project(OOML CXX C)

# Raw numeric version values.
set(OOML_VERSION_MAJOR "2")
set(OOML_VERSION_MINOR "0")
set(OOML_VERSION_PATCH "0")

# Directory definitions.
set(OOML_TRUNK_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(OOML_SRC_DIR "${OOML_TRUNK_DIR}/src")
set(OOML_LIB_DIR "${OOML_TRUNK_DIR}/lib")
set(OOML_BIN_DIR "${OOML_TRUNK_DIR}/bin")

# Include path.
set(CMAKE_MODULE_PATH "${OOML_TRUNK_DIR}/cmake")

set(LIBRARY_OUTPUT_PATH ${OOML_LIB_DIR})
set(EXECUTABLE_OUTPUT_PATH ${OOML_BIN_DIR})

# Include directories.
include_directories(${OOML_SRC_DIR})

# Link directories.
link_directories(${OOML_LIB_DIR})

# List of all project modules.
add_subdirectory("src")
add_subdirectory("test")
add_subdirectory("examples")

# Installation paths.
if (WIN32)
	set(CMAKE_INSTALL_PREFIX "${OOML_TRUNK_DIR}")
else(WIN32)
	set(CMAKE_INSTALL_PREFIX "/usr/")
endif(WIN32)

# Build flags.
if (NOT WIN32)
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -ggdb")
	set(COMPILATION_FLAGS "-W -Wall -O2 -ggdb" CACHE STRING "CMake compilation flags")
endif(NOT WIN32)

# Build type.
set(CMAKE_BUILD_TYPE "Debug")

########### for uninstalling
# uninstall target
# configure_file(
#     "${CMAKE_CURRENT_SOURCE_DIR}/cmake_uninstall.cmake.in"
#     "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake"
#     IMMEDIATE @ONLY)

# add_custom_target(uninstall
#     COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake)
