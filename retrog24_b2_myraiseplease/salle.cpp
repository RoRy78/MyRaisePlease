#include "salle.h"

Salle::Salle(int number, bool enemiesClear)
{
    itsNumber=number;
    itsEnemiesClear=enemiesClear;
    switch (itsNumber)
    {
    case(1) : for (int i=0;i<7;i++)
        {
            for (int j=0;j<12;j++)
            {
                Cell myCell;
                itsCells[i][j]=myCell;
            }
        }
    }

}

void Salle::Open()
{

}

bool Salle::getItsState()
{
    return itsEnemiesClear;
}

int Salle::getItsNumber()
{
    return itsNumber;
}
