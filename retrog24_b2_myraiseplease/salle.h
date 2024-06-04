#ifndef SALLE_H
#define SALLE_H
#include "cell.h"
#include "ennemi.h"
#include <list>
#include "cac_ennemi.h"

class Salle
{
    int itsNumber;
    bool itsEnemiesClear;
    Cell itsCells[7][12];
    std::list<Ennemi*> * itsEnnemis;

public:
    Salle(int number, bool enemiesClear);
    void Open();
    bool getItsState();
    int getItsNumber();
    void updateEnnemies();
    std::list<Ennemi*> * getItsEnnemis();
};

#endif // SALLE_H
