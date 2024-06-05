#include "salle.h"

Salle::Salle(int number, bool enemiesClear, std::vector<vector<Cell>> cells, std::map<std::string, int> doors)
{
    itsNumber=number;
    itsEnemiesClear=enemiesClear;
    itsDoors=doors;
    itsCells = cells;
    itsEnnemis = new std::list<Ennemi*>;
    QRect ennemi(1460,290,90,90);
    //CaC_Ennemi * anEnnemi = new CaC_Ennemi(2,ennemi,2.5,2);
    CaC_Ennemi * anEnnemi = new CaC_Ennemi(1,1,ennemi,2.5,2);

    QRect ennemi2(700,400,90,90);
    //CaC_Ennemi * anEnnemi = new CaC_Ennemi(2,ennemi,2.5,2);
    CaC_Ennemi * anEnnemi2 = new CaC_Ennemi(2,1,ennemi2,3.5,3);

    anEnnemi->add_point(1460, 290); // Point de départ
    anEnnemi->add_point(1660, 290); // Droite
    anEnnemi->add_point(1660, 490); // Bas
    anEnnemi->add_point(1460, 490); // Gauche
    anEnnemi->add_point(1460, 290);

    anEnnemi2->add_point(700,400);
    anEnnemi2->add_point(900,400);
    anEnnemi2->add_point(900,600);
    anEnnemi2->add_point(700,600);
    anEnnemi2->add_point(700,400);


    itsEnnemis->push_back(anEnnemi);
    itsEnnemis->push_back(anEnnemi2);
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
