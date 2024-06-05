#include "etage.h"
#include "salle.h"


etage::etage(std::string name, int number)
{
    itsName = name;
    itsNumber = number;
    itsSalles = new std::list<Salle*>;
    std::vector<vector<Cell>> aCells;
    std::map<std::string, int> aDoors{{"North", 4}, {"East", 0}, {"South", 0}, {"West", 2}};

    itsSalles->push_back(new Salle(1, false,aCells,aDoors));
}

std::list<Salle *> *etage::getItsSalles()
{
    return itsSalles;
}
