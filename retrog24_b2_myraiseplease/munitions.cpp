#include "munitions.h"

Munitions::Munitions(int aDamage, std::string aName, QRect aSprite):Items(aName, aSprite), itsDamage(aDamage) {}

Munitions::Munitions(int aDamage, Items * anItem):Items( * anItem), itsDamage(aDamage) {}
