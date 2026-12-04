ADD_SUBDIRECTORY(octahedron)
ADD_SUBDIRECTORY(cylinder)
ADD_SUBDIRECTORY(cube)
ADD_SUBDIRECTORY(senoids)
ADD_SUBDIRECTORY(lamppost)
ADD_SUBDIRECTORY(cross)
ADD_SUBDIRECTORY(table)
ADD_SUBDIRECTORY(forest)
ADD_SUBDIRECTORY(cart)
ADD_SUBDIRECTORY(sphere)

AUX_SOURCE_DIRECTORY(octahedron octahedron_sources)
AUX_SOURCE_DIRECTORY(cylinder cylinder_sources)
AUX_SOURCE_DIRECTORY(cube cube_sources)
AUX_SOURCE_DIRECTORY(senoids senoids_sources)
AUX_SOURCE_DIRECTORY(lamppost lampost_sources)
AUX_SOURCE_DIRECTORY(cross cross_sources)
AUX_SOURCE_DIRECTORY(table table_sources)
AUX_SOURCE_DIRECTORY(forest forest_sources)
AUX_SOURCE_DIRECTORY(cart cart_sources)
AUX_SOURCE_DIRECTORY(sphere sphere_sources)


FILE(GLOB octahedron_headers octahedrom/*.h)
FILE(GLOB cylinder_headers cylinder/*.h)
FILE(GLOB cube_headers cube/*.h)
FILE(GLOB senoids_headers senoids/*.h)
FILE(GLOB lampost_headers lampost/*.h)
FILE(GLOB cross_headers cross/*.h)
FILE(GLOB table_headers table/*.h)
FILE(GLOB forest_headers forest/*.h)
FILE(GLOB cart_headers cart/*.h)
FILE(GLOB sphere_headers sphere/*.h)

SET(HEADERS	${octahedrom_headers} 
				${cylinder_headers}
				${cube_headers}
				${senoids_headers}
				${lampost_headers}
				${cross_headers}
				${table_headers}
				${forest_headers}
				${cart_headers}
				${sphere_headers}
)

SOURCE_GROUP(octahedrom FILES ${octahedrom_sources} ${octahedrom_headers})
SOURCE_GROUP(cylinder FILES ${cylinder_sources} ${cylinder_headers})
SOURCE_GROUP(cube FILES ${cube_sources} ${cube_headers})
SOURCE_GROUP(senoids FILES ${senoids_sources} ${senoids_headers})
SOURCE_GROUP(lampost FILES ${lampost_sources} ${lampost_headers})
SOURCE_GROUP(cross FILES ${cross_sources} ${cross_headers})
SOURCE_GROUP(table FILES ${table_sources} ${table_headers})
SOURCE_GROUP(forest FILES ${forest_sources} ${forest_headers})
SOURCE_GROUP(cart FILES ${cart_sources} ${cart_headers})
SOURCE_GROUP(sphere FILES ${sphere_sources} ${sphere_headers})


####################################################################################################
#
#			INSTALL
#
####################################################################################################
INSTALL(FILES ${octahedron_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/octahedrom/)
INSTALL(FILES ${cylinder_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cylinder/)
INSTALL(FILES ${cube_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cube/)
INSTALL(FILES ${senoids_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/senoids/)
INSTALL(FILES ${lampost_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/lampost/)
INSTALL(FILES ${cross_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cross/)
INSTALL(FILES ${table_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/table/)
INSTALL(FILES ${forest_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/forest/)
INSTALL(FILES ${cart_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cart/)
INSTALL(FILES ${sphere_headers} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/sphere/)

INSTALL(FILES ${octahedron_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/octahedrom/)
INSTALL(FILES ${cylinder_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cylinder/)
INSTALL(FILES ${cube_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cube/)
INSTALL(FILES ${senoids_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/senoids/)
INSTALL(FILES ${lampost_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/lampost/)
INSTALL(FILES ${cross_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cross/)
INSTALL(FILES ${table_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/table/)
INSTALL(FILES ${forest_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/forest/)
INSTALL(FILES ${cart_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/cart/)
INSTALL(FILES ${sphere_sources} DESTINATION ${CMAKE_INSTALL_PREFIX}/share/ooml/src/apps/examples/sphere/)
