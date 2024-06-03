#include "game.h"
#include "hero.h"

GAME::GAME(QObject *anObject):QObject{anObject}


{
    itsWidth = 1920;
    itsHeight = 1056;

    itsHero = new Hero();

    itsEtages = new std::vector<etage*>;

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(gameLoop()));
    itsTimer->start(10);


}

GAME::~GAME()
{

}

void GAME::gameLoop()
{
    itsHero->updatePosition();
}

int GAME::getItsWidth() const
{
    return itsWidth;
}

int GAME::getItsHeight() const
{
    return itsHeight;
}

Hero* GAME::getItsHero() const
{
    return itsHero;
}

std::vector<etage *> *GAME::getItsEtages() const
{
    return itsEtages;
}

