#include "salle.h"

#include <QDebug>

Salle::Salle(int number, bool enemiesClear, std::vector<vector<CellType>> cells, std::map<std::string, int> doors)
{
    int itsWidth = 1920;
    int itsHeight = 1056;
    int widthTile=itsWidth/20;
    int heightTile=itsHeight/11;

    itsNumber=number;
    itsEnemiesClear=enemiesClear;
    itsDoors=doors;
    itsCells = cells;

    itsEnnemis = new std::list<Ennemi*>;

    itsObstacles = new std::list<Obstacle *>;

    itsItems = new std::vector<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>>;

    if(itsNumber == 0)
    {
        QRect ennemi(1460,290,90,90);
        CaC_Ennemi * anEnnemi1 = new CaC_Ennemi(1,2,ennemi,1.5,2);
        itsEnnemis->push_back(anEnnemi1);

        QRect ennemi2(700,400,90,90);
        CaC_Ennemi * anEnnemi2 = new CaC_Ennemi(2,1,ennemi2,2,3);
        itsEnnemis->push_back(anEnnemi2);

    }
    else if(itsNumber == 1){
        QRect ennemi3(700,400,90,90);
        CaC_Ennemi * anEnnemi3 = new CaC_Ennemi(2,1,ennemi3,3.5,3);
        itsEnnemis->push_back(anEnnemi3);
    }
    else if(itsNumber == 2){
        QRect ennemi4(700,400,90,90);
        CaC_Ennemi * anEnnemi4 = new CaC_Ennemi(2,1,ennemi4,3.5,3);
        itsEnnemis->push_back(anEnnemi4);
    }
    else if(itsNumber == 5){
        QRect boss(700,650,180,180);
        Boss* Patrick = new Boss(3,2,boss,3,10);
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
                Obstacle * bookshelf= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(bookshelf);
            }
            if (myCell == PLANT)
            {
                Obstacle * plant= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(plant);
            }
            if (myCell == TABLE)
            {
                Obstacle * table= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(table);
            }
            if (myCell == CHAIR)
            {
                Obstacle * chair= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(chair);
            }
            if (myCell == FURNITURE)
            {
                Obstacle * furniture= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(furniture);
            }
            if (myCell == SOFA)
            {
                Obstacle * sofa= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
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

    Consommable * aConso = new Consommable(2, "GrossePuffDansLeCul", QRect(1000, 600, 10*6, 10*6));

    std::pair<std::pair<Items *, std::string>, std::pair<int, int>> anItem;
    anItem.first.first = aConso;
    qDebug() << typeid(aConso).name();
    anItem.first.second = typeid(aConso).name();
    anItem.second.first = aConso->getItsEffect();
    anItem.second.second = 2;
    itsItems->push_back(anItem);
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

std::vector<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>> * Salle::getItsItems()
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

void Salle::updateEnnemies()
{
    int nbOfDead = 0;
    for (Ennemi* ennemy : *itsEnnemis)
    {
        qDebug() << itsEnnemis->size();
        //if(ennemy->getItsEtat())
        //{
            //cout<<"vie de l'ennemy "<<ennemy->getItsID()<<" : "<<ennemy->getItsHealth()<<endl;
            if(ennemy->getItsHealth() <= 0)
            {
                ennemy->setItsEtat();
                nbOfDead++;
            }
        //}
            //itsEnnemis->remove(ennemy);
    }
    if (nbOfDead == itsEnnemis->size())
    {
        itsEnemiesClear=true;
    }
}
