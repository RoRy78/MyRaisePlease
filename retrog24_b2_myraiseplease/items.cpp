#include "items.h"

Items::Items(std::string aName, QRect aSprite):itsName(aName), itsSprite(aSprite) {}

QRect Items::getItsQRect()
{
    return itsSprite;
}
