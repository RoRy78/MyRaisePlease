QT       += core gui\
            multimedia
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    armes.cpp \
    avatar.cpp \
    boss.cpp \
    buff.cpp \
    cac.cpp \
    cac_ennemi.cpp \
    cell.cpp \
    cinematique.cpp \
    consommable.cpp \
    dist.cpp \
    dist_ennemi.cpp \
    ennemi.cpp \
    etage.cpp \
    game.cpp \
    hero.cpp \
    inventaire.cpp \
    items.cpp \
    main.cpp \
    gui.cpp \
    marchand.cpp \
    menu.cpp \
    munitions.cpp \
    musicmanager.cpp \
    obstacle.cpp \
    pause.cpp \
    salle.cpp \
    shop.cpp

HEADERS += \
    armes.h \
    avatar.h \
    boss.h \
    buff.h \
    cac.h \
    cac_ennemi.h \
    cell.h \
    cinematique.h \
    consommable.h \
    dist.h \
    dist_ennemi.h \
    ennemi.h \
    etage.h \
    game.h \
    gui.h \
    hero.h \
    include.h \
    inventaire.h \
    items.h \
    marchand.h \
    menu.h \
    munitions.h \
    musicmanager.h \
    obstacle.h \
    pause.h \
    salle.h \
    shop.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
