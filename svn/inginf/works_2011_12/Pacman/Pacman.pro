SOURCES += \
    main.cpp \
    objectgl.cpp \
    wall.cpp \
    pacman.cpp \
    coin.cpp \
    enemy.cpp \
    bonus.cpp \
    life.cpp \
    score.cpp \
    text.cpp

HEADERS += \
    objectgl.h \
    wall.h \
    pacman.h \
    coin.h \
    enemy.h \
    bonus.h \
    life.h \
    score.h \
    text.h

LIBS += -lGL \
    -lGLU \
    -lglut
