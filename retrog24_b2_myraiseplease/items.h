#ifndef ITEMS_H
#define ITEMS_H

#include "include.h"

class Items
{
protected:
    std::string itsName;
    QRect itsSprite;
    std::string itsType;
    int itsCapacity = 1;
    int itsQuantity = 1;
    bool itsOnTheFloor = false;
    QPixmap itsModel;
public:
    Items(const Items &anItem);
    Items(std::string aName, QRect aSprite, std::string aType);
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
    QPixmap getItsModel();
};

#endif // ITEMS_H
