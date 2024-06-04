#include "etage.h"
#include "salle.h"


etage::etage(std::string name, int number)
{
    itsName = name;
    itsNumber = number;
    itsSalles = new std::list<Salle*>;


    itsSalles->push_back(new Salle(1, false));
}

std::list<Salle *> *etage::getItsSalles()
{
    return itsSalles;
}
