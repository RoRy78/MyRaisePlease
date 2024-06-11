#ifndef ETAGE_H
#define ETAGE_H

#include <string>
#include "salle.h"
#include "hero.h"
#include <list>


class etage
{
    std::string itsName;
    int itsNumber;
    std::vector<Salle*>* itsSalles;

public:
    etage(std::string name, int number);
    std::vector<Salle*>* getItsSalles();
};

#endif // ETAGE_H
