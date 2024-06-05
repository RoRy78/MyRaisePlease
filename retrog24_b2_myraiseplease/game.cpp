#include "game.h"
#include "hero.h"
#include "obstacle.h"
#include "ennemi.h"

std::list<Obstacle *>* someObstacles = new std::list<Obstacle *>;

GAME::GAME(QObject *anObject):QObject{anObject}
{
    itsWidth = 1920;
    itsHeight = 1056;

    itsHero = new Hero();

    itsEtages = new std::vector<etage*>;

    etage* anEtage = new etage("Bureaux", 1);
    itsEtages->push_back(anEtage);

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(gameLoop()));
    itsTimer->start(10);

    Obstacle *rect1 = new Obstacle(FIXED, 0, 0, 20*16*6, 2*16*6);
    Obstacle *rect2 = new Obstacle(FIXED, 0, 9*16*6, 20*16*6, 2*16*6);
    Obstacle *rect3 = new Obstacle(FIXED, 0, 2*16*6, 6*16*6, 7*16*6);
    Obstacle *rect4 = new Obstacle(FIXED, 18*16*6, 2*16*6, 2*16*6, 7*16*6);
    Obstacle *bookshelf=new Obstacle(FIXED,6*16*8,6*16*2, 90, 90);
    someObstacles->push_back(rect1);
    someObstacles->push_back(rect2);
    someObstacles->push_back(rect3);
    someObstacles->push_back(rect4);
    someObstacles->push_back(bookshelf);
}
GAME::~GAME() {}

void GAME::gameLoop()
{
    itsHero->updatePosition(someObstacles);
    itsEtages->at(0)->getItsSalles()->front()->updateEnnemies();

    for(etage* anEtage : *itsEtages)
    {
        for(Salle* aSalle: *anEtage->getItsSalles())
        {
            for(Ennemi * anEnnemi: *aSalle->getItsEnnemis() )
            {
                anEnnemi->updatePosition(itsHero);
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

