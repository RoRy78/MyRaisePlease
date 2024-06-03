#include "gui.h"
#include "game.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    GAME myRaise;
    GUI w(&myRaise);
    w.show();
    return a.exec();
}
