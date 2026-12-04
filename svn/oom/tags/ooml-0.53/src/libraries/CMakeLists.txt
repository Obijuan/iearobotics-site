ADD_SUBDIRECTORY(core)
ADD_SUBDIRECTORY(parts)
ADD_SUBDIRECTORY(packages)

AUX_SOURCE_DIRECTORY(core core_sources)
AUX_SOURCE_DIRECTORY(packages packages_sources)
AUX_SOURCE_DIRECTORY(parts parts_sources)

FILE(GLOB core_headers 		core/*.h)
FILE(GLOB parts_headers 	parts/*.h)
FILE(GLOB packages_headers	packages/*.h)
FILE(GLOB base_headers	*.h)

SET(HEADERS ${base_headers}
				${core_headers} 
				${parts_headers}
				${packages_headers}
				)

SOURCE_GROUP(base FILES ${base_headers})
SOURCE_GROUP(core FILES ${core_sources} ${core_headers})
SOURCE_GROUP(parts FILES ${parts_sources} ${parts_headers})
SOURCE_GROUP(packages FILES ${packages_sources} ${packages_headers})



####################################################################################################
#
#			INSTALL
#
####################################################################################################
INSTALL(FILES ${base_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/include/ooml)
INSTALL(FILES ${core_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/include/ooml/core)
INSTALL(FILES ${packages_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/include/ooml/packages)
INSTALL(FILES ${parts_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/include/ooml/parts)


INSTALL(FILES ${base_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/share/ooml/src/libraries)
INSTALL(FILES ${core_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/share/ooml/src/libraries/core)
INSTALL(FILES ${packages_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/share/ooml/src/libraries/packages)
INSTALL(FILES ${parts_headers} DESTINATION		${CMAKE_INSTALL_PREFIX}/share/ooml/src/libraries/parts)

INSTALL(FILES ${core_sources} DESTINATION		${CMAKE_INSTALL_PREFIX}/share/ooml/src/libraries/core)
INSTALL(FILES ${parts_sources} DESTINATION		${CMAKE_INSTALL_PREFIX}/share/ooml/src/libraries/parts)
INSTALL(FILES ${packages_sources} DESTINATION		${CMAKE_INSTALL_PREFIX}/share/ooml/src/libraries/packages)
