#include "gui.h"
#include "game.h"
#include "pause.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    GAME myRaise;
    Pause pause;

    GUI w(&myRaise);
    w.showFullScreen();
    return a.exec();
}
