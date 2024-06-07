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
    std::string getItsName();
    void setPosition(int x, int y);
};

#endif // ITEMS_H
