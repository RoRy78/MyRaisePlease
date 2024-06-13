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

    //Double boucle pour parcourir itsCells (un vecteur de vecteur de CellType)
    for(int i=0; i<12; ++i)
    {
        for(int j=0; j<7; ++j)
        {
            CellType myCell;
            myCell=itsCells.at(i).at(j);
            //Si la cell est une bibliothèque, un obstacle mouvable est créé
            if (myCell == BOOKSHELF)
            {
                Obstacle * moveable= new Obstacle(MOVEABLE,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(moveable);
            }
            //Si la cell est une plante, une table, une chaise ou un sofa, un obstacle fixe traversable par les balles est créé
            if (myCell == PLANT or myCell == TABLE or myCell == CHAIR or myCell == SOFA)
            {
                Obstacle * through= new Obstacle(THROUGH,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(through);
            }
            //Si la cell est une commode ou une fontaine, un obstacle fixe est créé
            if (myCell == FURNITURE or myCell == FOUNTAIN)
            {
                Obstacle * fixed= new Obstacle(FIXED,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(fixed);
            }
            //Si la cell est un escalier, un obstacle de type detection est créé
            if (myCell == STAIRS)
            {
                Obstacle * detection= new Obstacle(DETECTION,(6+i)*widthTile,(2+j)*heightTile, 96, 96);
                itsObstacles->push_back(detection);
            }
        }
    }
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
        delete itsEnnemis;
    }
    itsEnnemis = ennemis;
}

void Salle::setItsMarchand(Marchand *marchand)
{
    itsMarchand=marchand;
}

void Salle::setAnItem(Items * anItem)
{
    itsItems->push_back(anItem);
}

void Salle::updateEnnemies()
{
    int nbOfDead = 0;
    //Boucle qui parcours les ennemis de la pièce
    for (Ennemi * ennemy : * itsEnnemis) {
        //Tuer le stagiaire n’est pas nécessaire pour quitter la pièce
        if(ennemy->getItsID() != 0)
        {
            if (ennemy->getItsHealth() <= 0)
            {
                //Mettre l’état de l’ennemi à mort
                ennemy->setItsEtat();
                auto droppedItem = ennemy->dropItems();
                if (droppedItem != nullptr)
                {
                    itsItems->push_back(droppedItem);
                }
                nbOfDead++;
            }
        }
        else
        {
            nbOfDead++;
        }
    }
    //S’il y a autant d’ennemis morts que d’ennemis, alors tous les ennemis sont morts
    if (nbOfDead == itsEnnemis->size())
    {
        itsEnemiesClear = true;
    }
}
