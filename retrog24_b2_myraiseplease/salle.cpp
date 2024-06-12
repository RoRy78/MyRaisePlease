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

    int hp_ennemi = 4;
    int hp_ennemi_premiere_classe = 6;

    if(itsNumber == 0)
    {
        itsItems->push_back(new Items(anItem));

        // QRect ennemi(1445,480,90,90);
        // CaC_Ennemi * anEnnemi1 = new CaC_Ennemi(0,0,ennemi,5,10000);
        // itsEnnemis->push_back(anEnnemi1);

        // QRect ennemi2(1000,400,90,90);
        // Dist_Ennemi * anEnnemi2 = new Dist_Ennemi(0,1,ennemi2,5,hp_ennemi);
        // itsEnnemis->push_back(anEnnemi2);

    }
    else if(itsNumber == 1){

        QRect ennemi(960,200,90,90);
        CaC_Ennemi * anEnnemi1 = new CaC_Ennemi(1,1,ennemi,5,hp_ennemi);
        itsEnnemis->push_back(anEnnemi1);


    }
    else if(itsNumber == 2){

        QRect ennemi(770,200,90,90);
        CaC_Ennemi * anEnnemi1 = new CaC_Ennemi(1,1,ennemi,5,hp_ennemi);
        itsEnnemis->push_back(anEnnemi1);

        QRect ennemi2(1250,200,90,90);
        CaC_Ennemi * anEnnemi2 = new CaC_Ennemi(1,1,ennemi2,5,hp_ennemi);
        itsEnnemis->push_back(anEnnemi2);
    }
    else if(itsNumber == 3){

        QRect ennemi(770,295,90,90);
        CaC_Ennemi * anEnnemi1 = new CaC_Ennemi(1,1,ennemi,5,hp_ennemi);
        itsEnnemis->push_back(anEnnemi1);


        QRect ennemi2(1150,295,90,90);
        CaC_Ennemi * anEnnemi2 = new CaC_Ennemi(2,1,ennemi2,5,hp_ennemi_premiere_classe);
        itsEnnemis->push_back(anEnnemi2);



    }
    else if(itsNumber == 4){

        QRect ennemi(650,395,90,90);
        CaC_Ennemi * anEnnemi1 = new CaC_Ennemi(2,1,ennemi,5,hp_ennemi_premiere_classe);
        itsEnnemis->push_back(anEnnemi1);

        QRect ennemi2(960,395,90,90);
        CaC_Ennemi * anEnnemi2 = new CaC_Ennemi(1,1,ennemi2,5,hp_ennemi);
        itsEnnemis->push_back(anEnnemi2);


        QRect ennemi3(1250,395,90,90);
        CaC_Ennemi * anEnnemi3 = new CaC_Ennemi(2,1,ennemi3,5,hp_ennemi_premiere_classe);
        itsEnnemis->push_back(anEnnemi3);

        QRect qmarchand(7*96,2*96,90,90);
        Marchand * aMarchand = new Marchand(qmarchand, 0, 99999);
        itsMarchand = aMarchand;

    }
    else if(itsNumber == 5)
    {
        QRect boss(800,295,180,180);
        Boss* Patrick = new Boss(3,2,boss,10,20);
        itsEnnemis->push_back(Patrick);
    }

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
                Obstacle * sofa= new Obstacle(DETECTION,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(sofa);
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
