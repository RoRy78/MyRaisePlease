#include "salle.h"

Salle::Salle(int number, bool enemiesClear, std::vector<vector<CellType>> cells, std::map<std::string,int> doors)
{
    int itsWidth = 1920;
    int itsHeight = 1056;
    int widthTile=itsWidth/20;
    int heightTile=itsHeight/11;

    itsNumber=number;
    itsEnemiesClear=enemiesClear;
    itsDoors=doors;
    itsCells = cells;
    itsCinematique=nullptr;
    itsEnnemis = new std::list<Ennemi*>;

    itsObstacles = new std::list<Obstacle *>;

    itsItems = new std::vector<Items *>;

    std::vector<Items *> itsEnnemyItemList;
    Items anItem("cafe", QRect(1000, 600, 10*6, 10*6), "Consommable", 2, 1, true);

    /*string agraphe="Agraphe";
    QRect agrapheSprite(0,0,55,55);
    Items * myItem = new Items(agraphe,agrapheSprite);*/

    for(int i=0; i<12; ++i)
    {
        for(int j=0; j<7; ++j)
        {
            CellType myCell;
            myCell=itsCells.at(i).at(j);
            if (myCell == BOOKSHELF)
            {
                Obstacle * bookshelf= new Obstacle(MOVEABLE,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(bookshelf);
            }
            if (myCell == PLANT)
            {
                Obstacle * plant= new Obstacle(THROUGH,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(plant);
            }
            if (myCell == TABLE)
            {
                Obstacle * table= new Obstacle(THROUGH,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(table);
            }
            if (myCell == CHAIR)
            {
                Obstacle * chair= new Obstacle(THROUGH,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(chair);
            }
            if (myCell == FURNITURE)
            {
                Obstacle * furniture= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(furniture);
            }
            if (myCell == SOFA)
            {
                Obstacle * sofa= new Obstacle(THROUGH,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(sofa);
            }
            if (myCell == STAIRS)
            {
                Obstacle * stairs= new Obstacle(DETECTION,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(stairs);
            }
            if (myCell == FOUNTAIN)
            {
                Obstacle * fountain= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(fountain);
            }
        }
    }

//    if (itsDoors["North"]==-1)
//    {
//        Obstacle *northDoor = new Obstacle(FIXED, 11.5*96, 0, 1*96, 2*96);
//        itsObstacles->push_back(northDoor);
//    }
//    if (itsDoors["East"]==-1)
//    {
//        Obstacle *eastDoor = new Obstacle(FIXED, 18*96, 5*96, 2*96, 1*96);
//        itsObstacles->push_back(eastDoor);
//    }
//    if (itsDoors["South"]==-1)
//    {
//        Obstacle *southDoor = new Obstacle(FIXED, 11.5*96, 9*96, 1*96, 2*96);
//        itsObstacles->push_back(southDoor);
//    }
//    if (itsDoors["West"]==-1)
//    {
//        Obstacle *westDoor = new Obstacle(FIXED, 0, 5*96, 6*96, 1*96);
//        itsObstacles->push_back(westDoor);
//    }

}

bool Salle::getItsState()
{
    return itsEnemiesClear;
}

int Salle::getItsNumber()
{
    return itsNumber;
}

std::list<Obstacle *> *Salle::getItsObstacles()
{
    return itsObstacles;
}

std::vector<vector<CellType> > Salle::getItsCells()
{
    return itsCells;
}

std::vector<Items *> * Salle::getItsItems()
{
    return itsItems;
}

std::map<string, int> Salle::getItsDoors()
{
    return itsDoors;
}

std::list<Ennemi *> *Salle::getItsEnnemis()
{
    return itsEnnemis;
}

Marchand *Salle::getItsMarchand()
{
    return itsMarchand;
}

void Salle::setItsCinematique(cinematique* cinematique)
{
    itsCinematique=cinematique;
}

cinematique* Salle::getItsCinematique()
{
    return itsCinematique;
}

void Salle::setItsEnnemis(std::list<Ennemi*>* ennemis) {
    if (itsEnnemis != nullptr) {
        delete itsEnnemis;  // Libérer l'ancienne liste si nécessaire
    }
    itsEnnemis = ennemis;
}

void Salle::setItsMarchand(Marchand *marchand)
{
    itsMarchand=marchand;
}

void Salle::updateEnnemies()
{
    // int nbOfDead = 0;
    // for (Ennemi* ennemy : *itsEnnemis)
    // {
    //     //if(ennemy->getItsEtat())
    //     //{
    //         //cout<<"vie de l'ennemy "<<ennemy->getItsID()<<" : "<<ennemy->getItsHealth()<<endl;
    //         if(ennemy->getItsHealth() <= 0)
    //         {
    //             ennemy->setItsEtat();
    //             itsItems->push_back(ennemy->dropItems());
    //             nbOfDead++;
    //         }
    //     //}
    //         //itsEnnemis->remove(ennemy);
    // }
    // if (nbOfDead == itsEnnemis->size())
    // {
    //     itsEnemiesClear=true;
    // }

    // int nbOfDead = 0;
    // for (auto it = itsEnnemis->begin(); it != itsEnnemis->end();) {
    //     Ennemi* ennemy = *it;
    //     if (ennemy->getItsHealth() <= 0) {
    //         ennemy->setItsEtat();
    //         auto droppedItem = ennemy->dropItems();
    //         if (droppedItem != nullptr) {
    //             itsItems->push_back(droppedItem);
    //         }
    //         it = itsEnnemis->erase(it);  // Remove dead enemy from the list
    //         nbOfDead++;
    //     } else {
    //         ++it;
    //     }
    // }
    // if (nbOfDead == itsEnnemis->size()) {
    //     itsEnemiesClear = true;
    // }

    int nbOfDead = 0;
    for (Ennemi * ennemy : * itsEnnemis/*auto it = itsEnnemis->begin(); it != itsEnnemis->end();*/) {
        if(ennemy->getItsID() != 0)
        {
            if (ennemy->getItsHealth() <= 0) {
                ennemy->setItsEtat();
                auto droppedItem = ennemy->dropItems();
                if (droppedItem != nullptr) {
                    itsItems->push_back(droppedItem);
                }  // Remove dead enemy from the list
                nbOfDead++;
            }
        }
        else
        {
            nbOfDead++;
        }

    }
    if (nbOfDead == itsEnnemis->size()) {
        itsEnemiesClear = true;
    }
}
