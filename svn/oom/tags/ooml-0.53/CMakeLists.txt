cmake_minimum_required (VERSION 2.6)

project (OOML)

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -ggdb")
SET(CMAKE_BUILD_TYPE "debugfull" )
#SET(CMAKE_BUILD_TYPE distribution)
#SET( CMAKE_BUILD_TYPE "Release")
	

SET(OOM_TRUNK_DIR ${CMAKE_CURRENT_SOURCE_DIR})

SET(LIBRARY_OUTPUT_PATH ${OOM_TRUNK_DIR}/lib)
SET(EXECUTABLE_OUTPUT_PATH ${OOM_TRUNK_DIR}/bin)


IF (WIN32)
	SET(CMAKE_INSTALL_PREFIX C:/usr/)
ELSE(WIN32)
	SET(CMAKE_INSTALL_PREFIX /usr/)
ENDIF(WIN32)



MESSAGE(STATUS "Configuring OOM project")
INCLUDE("${OOM_TRUNK_DIR}/build_tools/cmake/utils.cmake")

ADD_SUBDIRECTORY(src)


########### for uninstalling
# uninstall target
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake_uninstall.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake"
    IMMEDIATE @ONLY)

add_custom_target(uninstall
    COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake)

