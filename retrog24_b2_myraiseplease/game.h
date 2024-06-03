#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <vector>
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


public:
    GAME(QObject* anObject = nullptr);
    ~GAME();
    int getItsWidth() const;
    int getItsHeight() const;
    Hero* getItsHero() const;
    std::vector<etage*> * getItsEtages() const;

private slots:

    void GameLoop();
};

#endif // GAME_H
