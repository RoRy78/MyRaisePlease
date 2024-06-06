#ifndef ITEMS_H
#define ITEMS_H

#include <QRect>

#include "string"

class Items
{
protected:
    std::string itsName;
    QRect itsSprite;
public:
    Items(std::string aName, QRect aSprite);
    QRect getItsQRect();
};

#endif // ITEMS_H
