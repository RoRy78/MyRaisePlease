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


    Obstacle *hg1 = new Obstacle(FIXED, 0, 0, 11.5*itsWidth/20, 2*itsHeight/11); //haut-gauche 1
    Obstacle *hg2 = new Obstacle(FIXED, 0, 2*itsHeight/11, 6*itsWidth/20, 3*itsHeight/11); //haut-gauche 2

    Obstacle *bg1 = new Obstacle(FIXED, 0, 9*itsHeight/11, 11.5*itsWidth/20, 2*itsHeight/11); //bas-gauche 1
    Obstacle *bg2 = new Obstacle(FIXED, 0, 6*itsHeight/11, 6*itsWidth/20, 3*itsHeight/11); //bas-gauche 2

    Obstacle *hd1 = new Obstacle(FIXED, 12.5*itsWidth/20, 0, 7.5*itsWidth/20, 2*itsHeight/11); //haut-doite 1
    Obstacle *hd2 = new Obstacle(FIXED, 18*itsWidth/20, 2*itsHeight/11, 2*itsWidth/20, 3*itsHeight/11); //haut-droite 2

    Obstacle *bd1 = new Obstacle(FIXED, 12.5*itsWidth/20, 9*itsHeight/11, 7.5*itsWidth/20, 2*itsHeight/11); //bas-doite 1
    Obstacle *bd2 = new Obstacle(FIXED, 18*itsWidth/20, 6*itsHeight/11, 2*itsWidth/20, 3*itsHeight/11); //bas-droite 2

    someObstacles->push_back(hg1);
    someObstacles->push_back(hg2);
    someObstacles->push_back(bg1);
    someObstacles->push_back(bg2);
    someObstacles->push_back(hd1);
    someObstacles->push_back(hd2);
    someObstacles->push_back(bd1);
    someObstacles->push_back(bd2);
}

GAME::~GAME() {}

void GAME::gameLoop()
{
    itsHero->updatePosition(someObstacles);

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

