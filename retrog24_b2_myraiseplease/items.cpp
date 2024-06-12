#include "items.h"

Items::Items(const Items &anItem)
    :itsName(anItem.itsName),
    itsSprite(anItem.itsSprite),
    itsType(anItem.itsType),
    itsCapacity(anItem.itsCapacity),
    itsQuantity(anItem.itsQuantity),
    itsOnTheFloor(anItem.itsOnTheFloor)
{
    string lien = ":/images/"+itsName+".png";
    if(!itsModel.load(QString::fromStdString(lien))) exit(EXIT_FAILURE);
}

Items::Items(std::string aName, QRect aSprite, std::string aType)
    :itsName(aName),
    itsSprite(aSprite),
    itsType(aType)
{
    string lien = ":/images/"+itsName+".png";
    if(!itsModel.load(QString::fromStdString(lien))) exit(EXIT_FAILURE);
}

Items::Items(std::string aName, QRect aSprite, std::string aType, int aCapacity, int aQuantity, bool isOnTheFloor)
    :itsName(aName),
    itsSprite(aSprite),
    itsType(aType),
    itsCapacity(aCapacity),
    itsQuantity(aQuantity),
    itsOnTheFloor(isOnTheFloor)
{
    string lien = ":/images/"+itsName+".png";
    if(!itsModel.load(QString::fromStdString(lien))) exit(EXIT_FAILURE);
}

QRect Items::getItsQRect()
{
    return itsSprite;
}

QPixmap Items::getItsModel()
{
    qDebug() << itsName;
    return itsModel;
}

std::string Items::getItsName()
{
    return itsName;
}

std::string Items::getItsType()
{
    return itsType;
}

int Items::getItsQuantity()
{
    return itsQuantity;
}

int Items::getItsCapacity()
{
    return itsCapacity;
}

void Items::setItsQuantity(int aQuantity)
{
    itsQuantity+=aQuantity;
}

void Items::setPosition(int x, int y) {
    itsSprite.moveTo(x, y);
}

bool Items::isOnTheFloor()
{
    return itsOnTheFloor;
}

void Items::setItsOnTheFloor(bool aState)
{
    itsOnTheFloor = aState;
}
