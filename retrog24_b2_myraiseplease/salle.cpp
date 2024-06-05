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

    itsEnnemis = new std::list<Ennemi*>;
    QRect ennemi(1460,290,90,90);
    //CaC_Ennemi * anEnnemi = new CaC_Ennemi(2,ennemi,2.5,2);
    CaC_Ennemi * anEnnemi = new CaC_Ennemi(1,1,ennemi,2.5,2);


    anEnnemi->add_point(1460, 290); // Point de départ
    anEnnemi->add_point(1660, 290); // Droite
    anEnnemi->add_point(1660, 490); // Bas
    anEnnemi->add_point(1460, 490); // Gauche
    anEnnemi->add_point(1460, 290);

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

void Salle::updateEnnemies()
{
    for (Ennemi* ennemy : *itsEnnemis)
    {
        if(ennemy->getItsHealth() <= 0)
            itsEnnemis->remove(ennemy);
    }
}
