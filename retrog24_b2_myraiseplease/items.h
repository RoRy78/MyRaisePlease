#ifndef ITEMS_H
#define ITEMS_H

#include <QRect>

#include "string"

class Items
{
protected:
    std::string itsName;
    QRect itsSprite;
    std::string itsType;
    int itsCapacity;
    int itsQuantity;
    bool itsOnTheFloor;
public:
    Items(std::string aName, QRect aSprite);
    Items(std::string aName, QRect aSprite, std::string aType, int aCapacity, int aQuantity, bool isOnTheFloor);
    QRect getItsQRect();
    std::string getItsName();
    std::string getItsType();
    int getItsQuantity();
    int getItsCapacity();
    void setItsQuantity(int aQuantity);
    void setPosition(int x, int y);
    bool isOnTheFloor();
    void setItsOnTheFloor(bool aState);
};

#endif // ITEMS_H
