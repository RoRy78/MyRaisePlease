QT += testlib
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

SOURCES +=  test_my_raise_please.cpp

SOURCES += \
../game_my_raise_please/avatar.cpp \
../game_my_raise_please/boss.cpp \
../game_my_raise_please/cac.cpp \
../game_my_raise_please/cac_ennemi.cpp \
../game_my_raise_please/cinematique.cpp \
../game_my_raise_please/consommable.cpp \
../game_my_raise_please/dist.cpp \
../game_my_raise_please/dist_ennemi.cpp \
../game_my_raise_please/main.cpp \
../game_my_raise_please/musicmanager.cpp \
../game_my_raise_please/obstacle.cpp \
../game_my_raise_please/pause.cpp \
../game_my_raise_please/salle.cpp \

HEADERS += \
../game_my_raise_please/avatar.h \
../game_my_raise_please/boss.h \
../game_my_raise_please/cac.h \
../game_my_raise_please/cac_ennemi.h \
../game_my_raise_please/cinematique.h \
../game_my_raise_please/consommable.h \
../game_my_raise_please/dist.h \
../game_my_raise_please/dist_ennemi.h \
../game_my_raise_please/musicmanager.h \
../game_my_raise_please/obstacle.h \
../game_my_raise_please/pause.h \
../game_my_raise_please/salle.h \

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
../game_my_raise_please/resources.qrc
