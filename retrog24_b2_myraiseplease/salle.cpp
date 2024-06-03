#include "salle.h"

Salle::Salle(int number, bool enemiesClear, Cell cells)
{
    int itsNumber=number;
    bool itsEnemiesClear=enemiesClear;
    Cell itsCells=cells;
}

void Salle::Open()
{

}

bool Salle::getItsState()
{
    return StateOpen;
}

int Salle::getItsNumber()
{
    return itsNumber;
}
