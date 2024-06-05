#include "salle.h"

Salle::Salle(int number, bool enemiesClear, std::vector<vector<Cell>> cells, std::map<std::string, int> doors)
{
    itsNumber=number;
    itsEnemiesClear=enemiesClear;
    itsDoors=doors;
    itsCells = cells;

    itsEnnemis = new std::list<Ennemi*>;

    QRect ennemi(1460,290,90,90);

    CaC_Ennemi * anEnnemi1 = new CaC_Ennemi(1,2,ennemi,2.5,10);

    anEnnemi1->add_point(1060, 290); // Point de départ
    anEnnemi1->add_point(1660, 290); // Droite
    anEnnemi1->add_point(1660, 490); // Bas
    anEnnemi1->add_point(1460, 490); // Gauche

    itsEnnemis->push_back(anEnnemi1);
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
