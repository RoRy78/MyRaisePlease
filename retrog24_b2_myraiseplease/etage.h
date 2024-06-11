#ifndef ETAGE_H
#define ETAGE_H

#include "include.h"
#include "salle.h"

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
