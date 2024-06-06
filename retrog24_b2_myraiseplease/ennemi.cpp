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

void Ennemi::dropItems()
{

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

void Ennemi::setItsHurt(ennemiHurtState hurtState)
{
   hurt = hurtState;
}

Ennemi::Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth) : Avatar(aAvatar,aSpeed,aHealth), itsDamage(damage), itsID(ID), itsEtat(ALIVE)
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

