#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <vector>
#include <QTimer>
#include "etage.h"
#include "hero.h"
#include <QWidget>
#include "inventaire.h"
#include "pause.h"
#include "menu.h"

enum GameState { Home, Playing, Paused, Inventory };

class GAME : public QObject
{


    Q_OBJECT

private:
    int itsWidth;
    int itsHeight;
    std::vector<etage*> * itsEtages;
    Hero * itsHero;
    std::list<Obstacle *>* itsObstacles;
    QTimer* itsTimer;
    int itsCurrentEtage;
    int itsCurrentSalle;
    QWidget * widget;
    GameState currentState;

    Inventaire* inventoryMenu;
    Pause* pauseMenu;
    Menu* homePage;

public:
    GAME(QObject* anObject = nullptr);
    ~GAME();
    int getItsWidth() const;
    int getItsHeight() const;
    int getItsCurrentEtage();
    int getItsCurrentSalle();
    Hero* getItsHero() const;
    std::vector<etage*> * getItsEtages() const;
    QTimer* getItsTimer() const;

    QWidget *getWidget();

    void showInventory();
    void pauseGame();
    void resumeGame();
    void goToHomePage();
    void startGame();

    GameState getItsMenu();
private slots:

    void gameLoop();
};

#endif // GAME_H
