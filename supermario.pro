QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = supermario

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Block.cpp \
    GameState.cpp \
    enemy.cpp \
    game.cpp \
    guimanager.cpp \
    level.cpp \
    main.cpp \
    player.cpp

HEADERS += \
    Block.h \
    GameState.h \
    character.h \
    enemy.h \
    game.h \
    guimanager.h \
    level.h \
    player.h



# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

