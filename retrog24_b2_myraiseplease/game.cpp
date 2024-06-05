#include "game.h"
#include "hero.h"
#include "obstacle.h"
#include "ennemi.h"



GAME::GAME(QObject *anObject):QObject{anObject}
{
    itsWidth = 1920;
    itsHeight = 1056;
    int widthTile=itsWidth/20;
    int heightTile=itsHeight/11;

    itsHero = new Hero();

    itsEtages = new std::vector<etage*>;

    etage* anEtage = new etage("Bureaux", 1);
    itsEtages->push_back(anEtage);

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(gameLoop()));
    itsTimer->start(10);

    itsObstacles = new std::list<Obstacle *>;

    Obstacle *hg1 = new Obstacle(FIXED, 0, 0, 11.5*widthTile, 2*heightTile); //haut-gauche 1
    Obstacle *hg2 = new Obstacle(FIXED, 0, 2*heightTile, 6*widthTile, 3*heightTile); //haut-gauche 2

    Obstacle *bg1 = new Obstacle(FIXED, 0, 9*heightTile, 11.5*widthTile, 2*heightTile); //bas-gauche 1
    Obstacle *bg2 = new Obstacle(FIXED, 0, 6*heightTile, 6*widthTile, 3*heightTile); //bas-gauche 2

    Obstacle *hd1 = new Obstacle(FIXED, 12.5*widthTile, 0, 7.5*widthTile, 2*heightTile); //haut-doite 1
    Obstacle *hd2 = new Obstacle(FIXED, 18*widthTile, 2*heightTile, 2*widthTile, 3*heightTile); //haut-droite 2

    Obstacle *bd1 = new Obstacle(FIXED, 12.5*widthTile, 9*heightTile, 7.5*widthTile, 2*heightTile); //bas-doite 1
    Obstacle *bd2 = new Obstacle(FIXED, 18*widthTile, 6*heightTile, 2*widthTile, 3*heightTile); //bas-droite 2

    itsObstacles->push_back(hg1);
    itsObstacles->push_back(hg2);
    itsObstacles->push_back(bg1);
    itsObstacles->push_back(bg2);
    itsObstacles->push_back(hd1);
    itsObstacles->push_back(hd2);
    itsObstacles->push_back(bd1);
    itsObstacles->push_back(bd2);
    std::map<std::string, int> portes = itsEtages->at(0)->getItsSalles()->front()->getItsDoors();
    bool state = itsEtages->at(0)->getItsSalles()->front()->getItsState();
    if (portes["North"]==0 or state)
    {
        Obstacle *northDoor = new Obstacle(FIXED, 11.5*widthTile, 0, 1*widthTile, 2*heightTile);
        itsObstacles->push_back(northDoor);
    }
    if (portes["East"]==0 or state)
    {
        Obstacle *southDoor = new Obstacle(FIXED, 18*widthTile, 5*heightTile, 2*widthTile, 1*heightTile);
        itsObstacles->push_back(southDoor);
    }
    if (portes["South"]==0 or state)
    {
        Obstacle *southDoor = new Obstacle(FIXED, 11.5*widthTile, 9*heightTile, 1*widthTile, 2*heightTile);
        itsObstacles->push_back(southDoor);
    }
    if (portes["West"]==0 or state)
    {
        Obstacle *westDoor = new Obstacle(FIXED, 0, 5*heightTile, 6*widthTile, 1*heightTile);
        itsObstacles->push_back(westDoor);
    }
    std::vector<vector<CellType>> cellules = itsEtages->at(0)->getItsSalles()->front()->getItsCells();
    //Obstacle *bookshelf=new Obstacle(FIXED,6*16*8,6*16*2, 90, 90);
    //itsObstacles->push_back(bookshelf);
}

GAME::~GAME() {}

void GAME::gameLoop()
{


    

    //itsEtages->at(0)->getItsSalles()->front()->updateEnnemies();

    itsObstacles->insert(itsObstacles->end(), itsEtages->at(0)->getItsSalles()->front()->getItsObstacles()->begin(), itsEtages->at(0)->getItsSalles()->front()->getItsObstacles()->end());
    itsHero->updatePosition(itsObstacles);
    itsEtages->at(0)->getItsSalles()->front()->updateEnnemies();

    if (itsHero->isShooting())
    {
        itsHero->updateProjoPosition(itsObstacles, itsEtages->at(0)->getItsSalles()->front()->getItsEnnemis());
    }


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

