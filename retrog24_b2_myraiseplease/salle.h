#ifndef SALLE_H
#define SALLE_H
#include "cell.h"
class Salle
{
    int itsNumber;
    bool StateOpen;
    Cell itsCells[7][12];
public:
    Salle(int number, bool enemiesClear, Cell cells);
    void Open();
    bool getItsState();
    int getItsNumber();
};

#endif // SALLE_H
