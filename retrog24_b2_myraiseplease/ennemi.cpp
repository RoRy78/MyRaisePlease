#include "ennemi.h"

void Ennemi::attack(Hero* aHero, std::list<Obstacle*> * someObstacles)
{

}

void Ennemi::updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles)
{

}

bool Ennemi::heroDetection(Hero* aHero)
{

}

std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> * Ennemi::dropItems()
{
    if (!itsItemsList->empty()) {
        uint32_t upper_bound = itsItemsList->size();
        uint32_t aRandom_number = arc4random_uniform(upper_bound);
        int randomNumber = static_cast<int>(aRandom_number);
        auto item = itsItemsList->at(randomNumber);

        // Set the position of the item to the enemy's position
        item->first.first.first->setPosition(getItsAvatar().x(), getItsAvatar().y());

        return item;
    }
    return nullptr;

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

Ennemi::Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, std::vector<std::pair<std::pair<std::pair<Items *, std::string>, std::pair<int, int>>, bool> *>* itsItemsList) : Avatar(aAvatar,aSpeed,aHealth), itsDamage(damage), itsID(ID), itsEtat(ALIVE), itsItemsList(itsItemsList)
{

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

