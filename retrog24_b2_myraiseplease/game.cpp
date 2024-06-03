#include "game.h"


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

const int GAME::getItsWidth()
{
    return itsWidth;
}

const int GAME::getItsHeight()
{
    return itsHeight;
}

const Hero *GAME::getItsHero()
{
    return itsHero;
}

const std::vector<etage *> *GAME::getItsEtages()
{
    return itsEtages;
}
