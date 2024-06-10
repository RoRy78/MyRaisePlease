#ifndef ETAGE_H
#define ETAGE_H

#include <string>
#include "salle.h"
#include <list>
#include <fstream>

class etage
{
    std::string itsName;
    int itsNumber;
    std::vector<Salle*>* itsSalles;

public:
    etage(std::string name, int number);
    std::vector<Salle*>* getItsSalles();
    void createEtage1();
    void createEtage2();

};

#endif // ETAGE_H
