#ifndef SALLE_H
#define SALLE_H
#include "cell.h"
class Salle
{
    int itsNumber;
    bool itsEnemiesClear;
    Cell itsCells[7][12];
public:
    Salle(int number, bool enemiesClear);
    void Open();
    bool getItsState();
    int getItsNumber();
};

#endif // SALLE_H
