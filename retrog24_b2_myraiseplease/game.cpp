#include "game.h"
#include "hero.h"
#include "ennemi.h"

GAME::GAME(QObject *anObject):QObject{anObject}


{
    itsWidth = 1900;
    itsHeight = 1056;

    itsHero = new Hero();

    itsEtages = new std::vector<etage*>;

    etage* anEtage = new etage("Bureaux", 1);
    itsEtages->push_back(anEtage);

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

    for(etage* anEtage : *itsEtages)
    {
        for(Salle* aSalle: *anEtage->getItsSalles())
        {
            for(Ennemi * anEnnemi: *aSalle->getItsEnnemis() )
            {
                anEnnemi->updatePosition();
            }
        }
    }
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

QTimer *GAME::getItsTimer() const
{
    return itsTimer;
}

