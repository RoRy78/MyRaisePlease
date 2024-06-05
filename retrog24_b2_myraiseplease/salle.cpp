#include "salle.h"

Salle::Salle(int number, bool enemiesClear, std::vector<vector<Cell>> cells, std::map<std::string, int> doors)
{
    itsNumber=number;
    itsEnemiesClear=enemiesClear;
    itsDoors=doors;
    itsCells = cells;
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
        std::map<std::string, int> itsDoors{{"North", 4}, {"East", 0}, {"South", 0}, {"West", 2}};
    }
    itsEnnemis = new std::list<Ennemi*>;
    QRect ennemi(1460,290,90,90);
    //CaC_Ennemi * anEnnemi = new CaC_Ennemi(2,ennemi,2.5,2);
    CaC_Ennemi * anEnnemi = new CaC_Ennemi(1,2,ennemi,2.5,2);
    itsEnnemis->push_back(anEnnemi);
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



std::list<Ennemi *> *Salle::getItsEnnemis()
{
    return itsEnnemis;
}
