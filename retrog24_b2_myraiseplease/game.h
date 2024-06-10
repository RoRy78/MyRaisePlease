#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <vector>
#include <QTimer>
#include "etage.h"
#include "hero.h"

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

private slots:

    void gameLoop();
};

#endif // GAME_H
