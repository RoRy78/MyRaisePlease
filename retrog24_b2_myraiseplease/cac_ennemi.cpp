#include "cac_ennemi.h"
#include <QDebug>
CaC_Ennemi::CaC_Ennemi(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth) : Ennemi(ID,damage, aAvatar, aSpeed, aHealth), direction(0), isAttacking(false), currentIndex(0)
{
   detectionTimer.invalidate();
    attackCooldownTimer.invalidate();
   add_point(itsAvatar.x()+1,itsAvatar.y());
   add_point(itsAvatar.x() + 200,itsAvatar.y());
   add_point(itsAvatar.x() + 200,itsAvatar.y() + 200);
   add_point(itsAvatar.x(),itsAvatar.y() + 200);
}

void CaC_Ennemi::attack(Hero* aHero, std::list<Obstacle*> * someObstacles)
{

        QRect detectionZone;
        switch(direction)
        {
        case 0: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 96, itsAvatar.width(), itsAvatar.height()); break;
        case 20: detectionZone = QRect(itsAvatar.x() - 96, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
        case 40: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() - 96, itsAvatar.width(), itsAvatar.height()); break;
        case 60: detectionZone = QRect(itsAvatar.x() + 96, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
        default: return;
        }

        if (detectionZone.intersects(aHero->getItsAvatar())) {
            aHero->setItsHealth(itsDamage);
            isAttacking = true;
            attackCooldownTimer.start();
            detectionTimer.invalidate();
            qDebug()<<aHero->getItsHealth();
            // Reset the timer after the attack
        }




}


void CaC_Ennemi::add_point(int x, int y)
{
    chemin.push_back(QPoint(x,y));
}

void CaC_Ennemi::setItsEtat()
{
    itsEtat = DEAD;
}

void CaC_Ennemi::updatePosition(Hero* aHero, std::list<Obstacle*> * someObstacles)
{
    if(itsEtat == ALIVE)
    {
        if (!isAttacking) {
            /*switch(direction)
        {
        case 0 ... 19: itsAvatar.translate(0, 10); break;
        case 20 ... 39: itsAvatar.translate(-10, 0); break;
        case 40 ... 59: itsAvatar.translate(0, -10); break;
        case 60 ... 79: itsAvatar.translate(10, 0); break;
        }*/

            if (currentIndex >= chemin.size()) {
                currentIndex = 0; // Reset to the start of the path
            }
            // Calculate the direction vector to the next point
            QPoint nextPoint = chemin[currentIndex];
            QPoint directionVector = nextPoint - itsAvatar.topLeft();

            // Normalize the direction vector
            double length = std::sqrt(directionVector.x() * directionVector.x() + directionVector.y() * directionVector.y());
            QPointF normalizedDirection(directionVector.x() / length, directionVector.y() / length);

            // Calculate the new position
            int newX = itsAvatar.left() + static_cast<int>(normalizedDirection.x() * itsSpeed);
            int newY = itsAvatar.top() + static_cast<int>(normalizedDirection.y() * itsSpeed);

            // Move the QRect to the new position
            itsAvatar.moveTo(newX, newY);

            // Check if we reached (or are very close to) the next point in the path
            if (std::abs(newX - nextPoint.x()) < itsSpeed && std::abs(newY - nextPoint.y()) < itsSpeed) {
                currentIndex++;
            }
        }

        direction = (direction + 1) % 80;

        if (heroDetection(aHero)) {
            attack(aHero, someObstacles);
        }
    } else {
        if (attackCooldownTimer.isValid() && attackCooldownTimer.elapsed() >= 1000) {
            isAttacking = false;
            attackCooldownTimer.invalidate();
        }
    }

}


bool CaC_Ennemi::heroDetection(Hero* aHero)
{
    QRect detectionZone;
    switch(direction)
    {
    case 0 ... 19: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + 90, itsAvatar.width(), itsAvatar.height()); break;
    case 20 ... 39: detectionZone = QRect(itsAvatar.x() - 90, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    case 40 ... 59: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() - 90, itsAvatar.width(), itsAvatar.height()); break;
    case 60 ... 79: detectionZone = QRect(itsAvatar.x() + 90, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    default: return false;
    }

    if (detectionZone.intersects(aHero->getItsAvatar())) {
        /*if()
        isAttacking = true;
        attackTimer.start();
        attackDelayTimer.start(1000);        // Démarrer le timer d'attaque
        return true;
    } else {
        isAttacking = false;
        return false;*/
        if (!detectionTimer.isValid() || detectionTimer.elapsed() >= 5000) {
            detectionTimer.start();  // Start the timer
            return true;
        }
    }
    else {
        detectionTimer.invalidate();  // Invalidate the timer if hero is not in detection zone
    }
    return false;

}

void CaC_Ennemi::setIsAttacking(bool attacking)
{
    isAttacking = attacking;
}


bool CaC_Ennemi::IsAttacking()
{
    // Vérifier si le temps d'attaque est écoulé (disons 1 seconde)
   return detectionTimer.isValid() && detectionTimer.elapsed() < 5000;

}

int CaC_Ennemi::getItsDirection()
{
   return direction;
}

QElapsedTimer CaC_Ennemi::getItsHurtTimer()
{
   return itsHurtTimer;
}

void CaC_Ennemi::startItsHurtTimer()
{
   itsHurtTimer.start();
}

qint64 CaC_Ennemi::itsTimeHurtElapsed()
{
   return itsHurtTimer.elapsed();
}

void CaC_Ennemi::setItsHurt(ennemiHurtState hurtState)
{
   hurt = hurtState;
}

ennemiHurtState CaC_Ennemi::isHurt()
{
   return hurt;
}

void CaC_Ennemi::dropItems()
{
    // Implémentation de la fonction de drop d'objets
}

