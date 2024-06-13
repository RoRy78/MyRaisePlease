#ifndef ETAGE_H
#define ETAGE_H

#include "include.h"
#include "salle.h"
#include "hero.h"
#include <list>


class etage
{
    std::string itsName;
    int itsNumber;
    std::vector<Salle*>* itsSalles;
    QColor itsWallColor;
    QColor itsGroundColor;

public:
    etage(std::string name, int number);
    std::vector<Salle*>* getItsSalles();
    QColor getItsWallColor();
    QColor getItsGroundColor();

    void createEtage1();
    void createEtage2();
    void createEtage3();
};

#endif // ETAGE_H
