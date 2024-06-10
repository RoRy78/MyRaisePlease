#ifndef SALLE_H
#define SALLE_H
//#include "cell.h"
#include "ennemi.h"
#include <list>
#include <map>
#include "obstacle.h"
#include "cac_ennemi.h"

#include "items.h"

#include "boss.h"
#include "cinematique.h"

enum CellType {
    NONE,
    BOOKSHELF,
    TABLE,
    PLANT,
    CHAIR,
    FURNITURE,
    SOFA
};

class Salle
{
private:
    int itsNumber;
    bool itsEnemiesClear=false;
    std::list<Obstacle *>* itsObstacles;
    std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *> * itsItems;

    std::vector<vector<CellType>> itsCells;

    //std::map<CellType,State,string> Cell;

    std::list<Ennemi*> * itsEnnemis;
    std::map<std::string, int> itsDoors;
    cinematique* itsCinematique=nullptr;
public:
    Salle(int number, bool enemiesClear, std::vector<vector<CellType>> cells, std::map<std::string,int> doors);
    bool getItsState();
    int getItsNumber();
    std::list<Obstacle *>* getItsObstacles();
    std::vector<vector<CellType>> getItsCells();
    std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *> * getItsItems();
    std::map<std::string, int> getItsDoors();
    void updateEnnemies();
    std::list<Ennemi*> * getItsEnnemis();
    void setItsCinematique(cinematique* cinematique);
    cinematique* getItsCinematique();
};

#endif // SALLE_H
