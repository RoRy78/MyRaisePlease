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

int GAME::getItsWidth()
{
    return itsWidth;
}

int GAME::getItsHeight()
{
    return itsHeight;
}

Hero* GAME::getItsHero()
{
    return itsHero;
}

std::vector<etage *> *GAME::getItsEtages()
{
    return itsEtages;
}
