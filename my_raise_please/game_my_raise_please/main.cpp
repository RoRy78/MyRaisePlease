#include "include.h"
#include "game.h"
#include "gui.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    GAME myRaise;
    GUI w(&myRaise);
    w.showFullScreen();
    return a.exec();
}
