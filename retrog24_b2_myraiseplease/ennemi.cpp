#include "ennemi.h"

Ennemi::Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, int aNbBadge) : Avatar(aAvatar,aSpeed,aHealth),itsID(ID),  itsDamage(damage), itsEtat(ALIVE), itsBadge(aNbBadge), nbOfDrop(0)
{
    itsItemsList = new std::vector<Items *>;
}

void Ennemi::attack(Hero* aHero, std::list<Obstacle*> * someObstacles)
{

}

void Ennemi::updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles)
{

}

bool Ennemi::heroDetection(Hero* aHero)
{

}

Items * Ennemi::dropItems()
{
    if(itsID != 100 && itsID != 101)
    {
        if (!itsItemsList->empty() && !hasDropped) {

            uint32_t upper_bound = itsItemsList->size();
            uint32_t aRandom_number = arc4random_uniform(upper_bound);
            int randomNumber = static_cast<int>(aRandom_number);
            Items * item = itsItemsList->at(randomNumber);

            hasDropped = true;
            // Set the position of the item to the enemy's position
            item->setPosition(getItsAvatar().x(), getItsAvatar().y());
            return item;
        }

        hasDropped = true;
        return nullptr;
    }
    else
    {
        if (!itsItemsList->empty() && !hasDropped) {
            if(nbOfDrop == 0)
            {
                Items * item = itsItemsList->at(0);
                item->setPosition(getItsAvatar().x(), getItsAvatar().y()+ 96);
                nbOfDrop++;
                return item;
            }
            else
            {
                Items * item = itsItemsList->at(1);
                item->setPosition(getItsAvatar().x() + 96, getItsAvatar().y()+ 96);
                hasDropped = true;
                return item;
            }
        }




        return nullptr;
    }


    // Consommable * aConso = new Consommable(2, "GrossePuffDansLeCul", getItsAvatar()); // Position de l'ennemi

    // std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> * anItem = new std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool>;
    // anItem->first.first.first = aConso;
    // anItem->first.first.second = typeid(aConso).name();
    // anItem->first.second.first = aConso->getItsEffect();
    // anItem->first.second.second = 2;
    // anItem->second = true;

    // return anItem;
}

void Ennemi::setIsAttacking(bool attacking)
{

}

bool Ennemi::IsAttacking()
{

}

int Ennemi::getItsDirection()
{

}

int Ennemi::getItsBadge()
{
    return itsBadge;
}


void Ennemi::add_point(int x, int y)
{

}

QElapsedTimer Ennemi::getItsHurtTimer()
{
    return itsHurtTimer;
}

void Ennemi::startItsHurtTimer()
{
    itsHurtTimer.start();
}

qint64 Ennemi::itsTimeHurtElapsed()
{
   return itsHurtTimer.elapsed();
}

ennemiHurtState Ennemi::isHurt()
{
   return hurt;
}

int Ennemi::getItsDetectionTimer()
{

}

void Ennemi::setItsHurt(ennemiHurtState hurtState)
{
   hurt = hurtState;
}

etat Ennemi::getItsEtat()
{
    return itsEtat;
}

int Ennemi::getItsID()
{
    return itsID;
}

void Ennemi::setItsEtat()
{
    itsEtat = DEAD;
}

QRect *Ennemi::getItsProjo()
{

}

void Ennemi::updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles)
{

}

bool Ennemi::isShooting()
{

}

