#ifndef SALLE_H
#define SALLE_H
#include "cell.h"
#include "ennemi.h"
#include <list>
#include <map>
#include "cac_ennemi.h"

class Salle
{
    int itsNumber;
    bool itsEnemiesClear;
    //Cell itsCells[7][12];
    std::vector<vector<Cell *>> itsCells;
    std::list<Ennemi*> * itsEnnemis;
    std::map<std::string, int> itsDoors;

public:
    Salle(int number, bool enemiesClear, std::vector<vector<Cell *>> cells, std::map<std::string,int> doors);
    void Open();
    bool getItsState();
    int getItsNumber();
    std::map<std::string, int> getItsDoors();
    void updateEnnemies();
    std::list<Ennemi*> * getItsEnnemis();
};

#endif // SALLE_H
