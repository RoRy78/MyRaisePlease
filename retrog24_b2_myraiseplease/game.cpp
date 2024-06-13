#include "game.h"

GAME::GAME(QObject *anObject):QObject{anObject}
{
    itsCurrentEtage=0;
    itsCurrentSalle=0;

    itsWidth = 1920;
    itsHeight = 1056;
    int widthTile=itsWidth/20;
    int heightTile=itsHeight/11;
    //musicPlayer = new MusicManager();

    itsHero = new Hero();
    //musicPlayer->playBackgroundMusic();
    itsEtages = new std::vector<etage*>;

    etage* anEtage = new etage("Bureaux", 0);
    itsEtages->push_back(anEtage);

    anEtage = new etage("Réunions", 1);
    itsEtages->push_back(anEtage);

    anEtage = new etage("Boss Final", 2);
    itsEtages->push_back(anEtage);

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(gameLoop()));
    itsTimer->start(10);

    itsObstacles = new std::list<Obstacle *>;

    Obstacle *hg1 = new Obstacle(FIXED, 0, 0, 11*widthTile, 2*heightTile); //haut-gauche 1
    Obstacle *hg2 = new Obstacle(FIXED, 0, 2*heightTile, 6*widthTile, 2.5*heightTile); //haut-gauche 2

    Obstacle *bg1 = new Obstacle(FIXED, 0, 9*heightTile, 11*widthTile, 2*heightTile); //bas-gauche 1
    Obstacle *bg2 = new Obstacle(FIXED, 0, 6.5*heightTile, 6*widthTile, 2.5*heightTile); //bas-gauche 2

    Obstacle *hd1 = new Obstacle(FIXED, 13*widthTile, 0, 7*widthTile, 2*heightTile); //haut-droite 1
    Obstacle *hd2 = new Obstacle(FIXED, 18*widthTile, 2*heightTile, 2*widthTile, 2.5*heightTile); //haut-droite 2

    Obstacle *bd1 = new Obstacle(FIXED, 13*widthTile, 9*heightTile, 7*widthTile, 2*heightTile); //bas-droite 1
    Obstacle *bd2 = new Obstacle(FIXED, 18*widthTile, 6.5*heightTile, 2*widthTile, 2.5*heightTile); //bas-droite 2

    Obstacle *northBack = new Obstacle(FIXED, 11*widthTile, 0, 2*widthTile, 1*heightTile);
    Obstacle *eastBack = new Obstacle(FIXED, 19*widthTile, 4.5*heightTile, 1*widthTile, 2*heightTile);
    Obstacle *southBack = new Obstacle(FIXED, 11*widthTile, 10*heightTile, 2*widthTile, 1*heightTile);
    Obstacle *westBack = new Obstacle(FIXED, 4*widthTile, 4.5*heightTile, 1*widthTile, 2*heightTile);

    itsObstacles->push_back(hg1);
    itsObstacles->push_back(hg2);
    itsObstacles->push_back(bg1);
    itsObstacles->push_back(bg2);
    itsObstacles->push_back(hd1);
    itsObstacles->push_back(hd2);
    itsObstacles->push_back(bd1);
    itsObstacles->push_back(bd2);

    itsObstacles->push_back(northBack);
    itsObstacles->push_back(southBack);
    itsObstacles->push_back(eastBack);
    itsObstacles->push_back(westBack);

    Obstacle *northDoor = new Obstacle(FIXED, 11.5*widthTile, 0, 1*widthTile, 2*heightTile);
    itsObstacles->push_back(northDoor);
    Obstacle *southDoor = new Obstacle(FIXED, 18*widthTile, 5*heightTile, 2*widthTile, 1*heightTile);
    itsObstacles->push_back(southDoor);
    Obstacle *eastDoor = new Obstacle(FIXED, 11.5*widthTile, 9*heightTile, 1*widthTile, 2*heightTile);
    itsObstacles->push_back(eastDoor);
    Obstacle *westDoor = new Obstacle(FIXED, 0, 5*heightTile, 6*widthTile, 1*heightTile);
    itsObstacles->push_back(westDoor);

    currentState = Playing;
}

GAME::~GAME() {}

void GAME::gameLoop()
{
    if(currentState == Paused) return;
    if(currentState == Playing)
    {
        //itsEtages->at(0)->getItsSalles()->front()->updateEnnemies();
        std::map<std::string, int> portes = itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsDoors();
        std::map<std::string, int> roomsDoors = itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsDoors();
        if (itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsState())
        {
            auto it = itsObstacles->begin();
            std::advance(it, 12);
            itsObstacles->erase(it, itsObstacles->end());
            if (roomsDoors["North"]==-1)
            {
                Obstacle *northDoor = new Obstacle(FIXED, 11.5*96, 0, 1*96, 2*96);
                itsObstacles->push_back(northDoor);
            }
            if (roomsDoors["East"]==-1)
            {
                Obstacle *eastDoor = new Obstacle(FIXED, 18*96, 5*96, 2*96, 1*96);
                itsObstacles->push_back(eastDoor);
            }
            if (roomsDoors["South"]==-1)
            {
                Obstacle *southDoor = new Obstacle(FIXED, 11.5*96, 9*96, 1*96, 2*96);
                itsObstacles->push_back(southDoor);
            }
            if (roomsDoors["West"]==-1)
            {
                Obstacle *westDoor = new Obstacle(FIXED, 0, 5*96, 6*96, 1*96);
                itsObstacles->push_back(westDoor);
            }
        }
        else
        {
            Obstacle *northDoor = new Obstacle(FIXED, 11.5*96, 0, 1*96, 2*96);
            itsObstacles->push_back(northDoor);
            Obstacle *southDoor = new Obstacle(FIXED, 18*96, 5*96, 2*96, 1*96);
            itsObstacles->push_back(southDoor);
            Obstacle *eastDoor = new Obstacle(FIXED, 11.5*96, 9*96, 1*96, 2*96);
            itsObstacles->push_back(eastDoor);
            Obstacle *westDoor = new Obstacle(FIXED, 0, 5*96, 6*96, 1*96);
            itsObstacles->push_back(westDoor);
        }
        std::list<Obstacle *> Obstacles(itsObstacles->begin(), itsObstacles->end());
        Obstacles.insert(Obstacles.end(), itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsObstacles()->begin(), itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsObstacles()->end());

        int changing = itsHero->isChangingSalle();
        if (changing != 0)
        {
            switch(changing)
            {
            case 1:
                itsCurrentSalle=portes["North"];
                break;
            case 2:
                itsCurrentSalle=portes["East"];
                break;
            case 3:
                itsCurrentSalle=portes["South"];
                break;
            case 4:
                itsCurrentSalle=portes["West"];
                break;
            default:
                qDebug() << "Erreur";

            }
        }

        itsHero->updatePosition(&Obstacles, itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsItems(), itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsMarchand(), itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsState());
        for (Obstacle* obstacle : Obstacles)
        {
            if (itsHero->getItsAvatar().intersects(obstacle->getRect()) and obstacle->getItsState()==DETECTION)
            {
                itsCurrentEtage++;
                itsCurrentSalle=0;
            }
        }
        itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->updateEnnemies();

        if (itsHero->isShooting())
        {
            itsHero->updateProjoPosition(&Obstacles, itsEtages->at(itsCurrentEtage)->getItsSalles()->at(itsCurrentSalle)->getItsEnnemis());
        }
        if (itsHero->itsAttackTimeElapsed() > 500 && itsHero->getItsAttackTimer().isValid())
        {
            itsHero->invalidateItsAttackTimer();
        }

        Salle * aSalle = getItsEtages()->at(getItsCurrentEtage())->getItsSalles()->at(getItsCurrentSalle());
        if ((aSalle->getItsCinematique() != nullptr and !(aSalle->getItsCinematique()->getItsBool())) or aSalle->getItsCinematique() == nullptr)
        {
            for(Ennemi * anEnnemi: *aSalle->getItsEnnemis())
            {
                anEnnemi->updatePosition(itsHero, itsObstacles);
                if(anEnnemi->isShooting())
                {
                    anEnnemi->updateProjo(itsHero, itsObstacles);
                }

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

int GAME::getItsCurrentEtage()
{
    return itsCurrentEtage;
}

int GAME::getItsCurrentSalle()
{
    return itsCurrentSalle;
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

void GAME::showInventory()
{
    currentState = Inventory;
}

void GAME::pauseGame()
{
    currentState = Paused;
    itsTimer->stop();
}

void GAME::resumeGame()
{
    currentState = Playing;
    itsTimer->start(10);
}

void GAME::goToShop()
{
    currentState = Shopping;
}

void GAME::goToHomePage()
{
    currentState = Home;
}

void GAME::startGame()
{
    currentState = Playing;
}

GameState GAME::getItsMenu()
{
    return currentState;
}

void GAME::resetGame()
{
    // Reset the current stage and room
    itsCurrentEtage = 0;
    itsCurrentSalle = 0;

    // Reset hero state
    delete itsHero;
    itsHero = new Hero();

    // Clear existing obstacles
    for (auto obstacle : *itsObstacles) {
        delete obstacle;
    }
    itsObstacles->clear();

    for (auto etage : *itsEtages) {
        delete etage;
    }
    itsEtages->clear();
    etage* anEtage = new etage("Bureaux", 0);
    itsEtages->push_back(anEtage);

    anEtage = new etage("Réunions", 1);
              itsEtages->push_back(anEtage);

    anEtage = new etage("Boss Final", 2);
    itsEtages->push_back(anEtage);



    // Re-initialize obstacles
    int widthTile = itsWidth / 20;
    int heightTile = itsHeight / 11;

    Obstacle *hg1 = new Obstacle(FIXED, 0, 0, 11 * widthTile, 2 * heightTile); //haut-gauche 1
    Obstacle *hg2 = new Obstacle(FIXED, 0, 2 * heightTile, 6 * widthTile, 2.5 * heightTile); //haut-gauche 2

    Obstacle *bg1 = new Obstacle(FIXED, 0, 9 * heightTile, 11 * widthTile, 2 * heightTile); //bas-gauche 1
    Obstacle *bg2 = new Obstacle(FIXED, 0, 6.5 * heightTile, 6 * widthTile, 2.5 * heightTile); //bas-gauche 2

    Obstacle *hd1 = new Obstacle(FIXED, 13 * widthTile, 0, 7 * widthTile, 2 * heightTile); //haut-droite 1
    Obstacle *hd2 = new Obstacle(FIXED, 18 * widthTile, 2 * heightTile, 2 * widthTile, 2.5 * heightTile); //haut-droite 2

    Obstacle *bd1 = new Obstacle(FIXED, 13 * widthTile, 9 * heightTile, 7 * widthTile, 2 * heightTile); //bas-droite 1
    Obstacle *bd2 = new Obstacle(FIXED, 18 * widthTile, 6.5 * heightTile, 2 * widthTile, 2.5 * heightTile); //bas-droite 2

    Obstacle *northBack = new Obstacle(FIXED, 11 * widthTile, 0, 2 * widthTile, 1 * heightTile);
    Obstacle *eastBack = new Obstacle(FIXED, 19 * widthTile, 4.5 * heightTile, 1 * widthTile, 2 * heightTile);
    Obstacle *southBack = new Obstacle(FIXED, 11 * widthTile, 10 * heightTile, 2 * widthTile, 1 * heightTile);
    Obstacle *westBack = new Obstacle(FIXED, 4 * widthTile, 4.5 * heightTile, 1 * widthTile, 2 * heightTile);

    itsObstacles->push_back(hg1);
    itsObstacles->push_back(hg2);
    itsObstacles->push_back(bg1);
    itsObstacles->push_back(bg2);
    itsObstacles->push_back(hd1);
    itsObstacles->push_back(hd2);
    itsObstacles->push_back(bd1);
    itsObstacles->push_back(bd2);

    itsObstacles->push_back(northBack);
    itsObstacles->push_back(southBack);
    itsObstacles->push_back(eastBack);
    itsObstacles->push_back(westBack);

    Obstacle *northDoor = new Obstacle(FIXED, 11.5 * widthTile, 0, 1 * widthTile, 2 * heightTile);
    itsObstacles->push_back(northDoor);
    Obstacle *southDoor = new Obstacle(FIXED, 18 * widthTile, 5 * heightTile, 2 * widthTile, 1 * heightTile);
    itsObstacles->push_back(southDoor);
    Obstacle *eastDoor = new Obstacle(FIXED, 11.5 * widthTile, 9 * heightTile, 1 * widthTile, 2 * heightTile);
    itsObstacles->push_back(eastDoor);
    Obstacle *westDoor = new Obstacle(FIXED, 0, 5 * heightTile, 6 * widthTile, 1 * heightTile);
    itsObstacles->push_back(westDoor);

    currentState = Playing;
}

