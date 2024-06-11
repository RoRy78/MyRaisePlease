#ifndef GAME_H
#define GAME_H
#include <QObject>
#include <vector>
#include <QTimer>
#include "etage.h"
#include "hero.h"
//#include "musicmanager.h"

enum GameState { Home, Playing, Paused, Inventory, Shopping };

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
    GameState currentState;
    //MusicManager *musicPlayer;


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
    void showInventory();
    void pauseGame();
    void resumeGame();
    void goToShop();
    void goToHomePage();
    void startGame();
    void togglePause();
    GameState getItsMenu();

private slots:

    void gameLoop();
};

#endif // GAME_H
