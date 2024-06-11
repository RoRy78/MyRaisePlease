#ifndef MARCHAND_H
#define MARCHAND_H

#include "items.h"
#include "avatar.h"
#include "include.h"



class Marchand : public Avatar
{
private:
    std::string itsName;
    int itsEtage;
    int itsSalle;

    vector<pair<Items, int>> * itsSellings = nullptr;

public:
    Marchand(QRect aRect, float aSpeed, int aHealth);

    Items * sell();

    void addASelling(Items anItem, int aPrice);

    void setItsEtage(int anEtage);
    void setItsSalle(int aSalle);

    int getItsEtage();
    int getItsSalle();


};

#endif // MARCHAND_H
