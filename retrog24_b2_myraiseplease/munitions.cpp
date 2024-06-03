#include "munitions.h"

Munitions::Munitions(int aDamage, std::string aName, QRect aSprite):Items(aName, aSprite), itsDamage(aDamage) {}
