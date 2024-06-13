#ifndef SALLE_H
#define SALLE_H


#include "marchand.h"
#include "dist_ennemi.h"
#include "boss.h"
#include "include.h"
#include "cinematique.h"
#include "obstacle.h"
#include "cac_ennemi.h"


enum CellType {
    NONE,
    BOOKSHELF,
    TABLE,
    PLANT,
    CHAIR,
    FURNITURE,
    SOFA,
    FOUNTAIN,
    STAIRS
};

class Salle
{
private:
    int itsNumber;
    bool itsEnemiesClear=false;
    std::list<Obstacle *> * itsObstacles;
    std::vector<Items *> * itsItems;
    std::vector<std::vector<CellType>> itsCells;
    std::list<Ennemi*> * itsEnnemis;
    Marchand * itsMarchand = nullptr;
    std::map<std::string, int> itsDoors;
    cinematique* itsCinematique=nullptr;
public:
    Salle(int number, bool enemiesClear, std::vector<std::vector<CellType>> cells, std::map<std::string,int> doors);
    bool getItsState();
    int getItsNumber();
    std::list<Obstacle *> * getItsObstacles();
    std::vector<std::vector<CellType>> getItsCells();
    std::vector<Items *> * getItsItems();
    std::map<std::string, int> getItsDoors();
    void updateEnnemies();
    std::list<Ennemi*> * getItsEnnemis();
    Marchand * getItsMarchand();
    void setItsCinematique(cinematique* cinematique);
    cinematique* getItsCinematique();
    void setItsEnnemis(std::list<Ennemi*>* ennemis);
    void setItsMarchand(Marchand * itsMarchand);
    void setAnItem(Items *);
};

#endif // SALLE_H
