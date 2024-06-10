#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <QWidget>
#include <QObject>
#include "menu.h"
#include "game.h"
#include <QStackedWidget>

class GameManager : public QWidget
{

    Q_OBJECT

public:
    GameManager(QWidget *parent = nullptr);
    GAME* getItsGame();

private:
    QStackedWidget *stackedWidget;
    Menu *menu;
    GAME *game;

public slots:
    void showMenu();
    void showGame();


};

#endif // GAMEMANAGER_H
