#include "game.h"
#include "hero.h"

GAME::GAME(QObject *anObject):QObject{anObject}


{
    itsWidth = 800;
    itsHeight = 800;

    itsHero = new Hero();

    itsEtages = new std::vector<etage*>;

}

GAME::~GAME()
{

}

void GAME::GameLoop()
{
    //itsHero->updatePosition();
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

