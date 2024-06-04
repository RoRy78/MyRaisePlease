#include "cac_ennemi.h"



CaC_Ennemi::CaC_Ennemi(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth) : Ennemi(ID,damage, aAvatar, aSpeed, aHealth), direction(0), isAttacking(false)
{

}

void CaC_Ennemi::attack(Hero* aHero)
{
    QRect detectionZone;
    switch(direction)
    {
    case 0: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 90, itsAvatar.width(), itsAvatar.height()); break;
    case 20: detectionZone = QRect(itsAvatar.x() - 90, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    case 40: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() - 90, itsAvatar.width(), itsAvatar.height()); break;
    case 60: detectionZone = QRect(itsAvatar.x() + 90, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    default: return;
    }

    if (detectionZone.intersects(aHero->getItsAvatar())) {
        aHero->setItsHealth(itsDamage);
        isAttacking = true;
        attackTimer.start();  // Démarrer le timer d'attaque
    }
}

void CaC_Ennemi::updatePosition(Hero* aHero)
{
    switch(direction)
    {
    case 0 ... 19: itsAvatar.translate(0, 9); break;
    case 20 ... 39: itsAvatar.translate(-9, 0); break;
    case 40 ... 59: itsAvatar.translate(0, -9); break;
    case 60 ... 79: itsAvatar.translate(9, 0); break;
    }

    direction = (direction + 1) % 80;

    if(heroDetection(aHero)) {
        attack(aHero);
    }
}

bool CaC_Ennemi::heroDetection(Hero* aHero)
{
    QRect detectionZone;
    switch(direction)
    {
    case 0: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 90, itsAvatar.width(), itsAvatar.height()); break;
    case 20: detectionZone = QRect(itsAvatar.x() - 90, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    case 40: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() - 90, itsAvatar.width(), itsAvatar.height()); break;
    case 60: detectionZone = QRect(itsAvatar.x() + 90, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    default: return false;
    }

    if (detectionZone.intersects(aHero->getItsAvatar())) {
        isAttacking = true;
        attackTimer.start();  // Démarrer le timer d'attaque
        return true;
    } else {
        isAttacking = false;
        return false;
    }
}

void CaC_Ennemi::setIsAttacking(bool attacking)
{
    isAttacking = attacking;
}

bool CaC_Ennemi::IsAttacking()
{
    // Vérifier si le temps d'attaque est écoulé (disons 1 seconde)
    return isAttacking && attackTimer.elapsed() < 5000;
}

int CaC_Ennemi::getItsDirection()
{
    return direction;
}

void CaC_Ennemi::dropItems()
{
    // Implémentation de la fonction de drop d'objets
}

