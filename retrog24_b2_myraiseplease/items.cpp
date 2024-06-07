#include "items.h"

Items::Items(std::string aName, QRect aSprite):itsName(aName), itsSprite(aSprite) {}

QRect Items::getItsQRect()
{
    return itsSprite;
}

void Items::setPosition(int x, int y) {
    itsSprite.moveTo(x, y);
}
