#include "marchand.h"
#include <QVBoxLayout>
#include <QApplication>

Marchand::Marchand(QRect aRect, float aSpeed, int aHealth)
    :Avatar(aRect,aSpeed, aHealth)
{}

void Marchand::addASelling(Items anItem, int aPrice)
{
    itsSellings->push_back(make_pair(anItem, aPrice));
}

void Marchand::setItsEtage(int anEtage)
{
    itsEtage = anEtage;
}

void Marchand::setItsSalle(int aSalle)
{
    itsSalle = aSalle;
}

int Marchand::getItsEtage()
{
    return itsEtage;
}

int Marchand::getItsSalle()
{
    return itsSalle;
}
