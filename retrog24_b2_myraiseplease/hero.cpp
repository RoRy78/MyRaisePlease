#include "hero.h"

const int TILE = 96;

Hero::Hero()
    : Avatar(QRect(1110, 750, 80, 80), 15, 6),
    itsMaxHealth(6),
    itsXSpeed(false),
    itsYSpeed(false),
    itsRight(false),
    itsLeft(false),
    itsUp(false),
    itsDown(false),
    itsAnimation(POS1),
    itsCaCWeaponEquipped(new CaC("poing", QRect(0, 0, 0, 0), 1, 10))
{
    itsAttackTimer.invalidate();
    DistAmmo.insert(std::pair<std::string, std::string>("agrafeuse", "agrafe"));
    DistAmmo.insert(std::pair<std::string, std::string>("agrafe", "agrafeuse"));
    DistAmmo.insert(std::pair<std::string, std::string>("pistoletAColle", "batonDeColle"));
    DistAmmo.insert(std::pair<std::string, std::string>("batonDeColle", "pistoletAColle"));

    //itsDistWeapons.push_back(itsDistWeaponEquipped);
    itsCaCWeapons.push_back(itsCaCWeaponEquipped);
    itsCaCWeapons.push_back(new CaC("Stylo bic", QRect(0, 0, 0, 0), 1, 1));
    itsDistWeapons.push_back(new Dist("pistoletAColle", QRect(0, 0, 0, 0), 10, 1));
    qDebug() << itsCaCWeapons.size();

    itsHeroBadge = 10;
}

Hero::~Hero()
{
    delete itsCaCWeaponEquipped;
    delete itsDistWeaponEquipped;
    delete itsConsoEquipped;
}

void Hero::updatePosition(std::list<Obstacle *> * someObstacles, std::vector<Items *> * someItems, Marchand * aMarchand, bool salleState)
{
    // Update horizontal speed based on movement flags
    itsXSpeed = itsSpeed * (itsRight - itsLeft);
    itsYSpeed = itsSpeed * (itsDown - itsUp);

    for (Items * item : *someItems)
    {

        // Create a fictive avatar to predict collisions
        QRect fictive_item = itsAvatar;
        fictive_item.translate(itsXSpeed, itsYSpeed);

        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection_item = fictive_item.intersected(item->getItsQRect());

        // Continue adjusting position until no collision is detected
        if (!intersection_item.isEmpty())
        {
            collect(item);
            item->setItsOnTheFloor(false);
        }
    }

    if (aMarchand != nullptr)
    {
        QRect rectMarchand = aMarchand->getItsAvatar();

        QRect fictive_marchand = itsAvatar;
        fictive_marchand.translate(itsXSpeed, itsYSpeed);
        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection_marchand = fictive_marchand.intersected(rectMarchand);

        // Continue adjusting position until no collision is detected
        if (!intersection_marchand.isEmpty())
        {
            setItsCloseToMerchant(true);
        }
        else
        {
            setItsCloseToMerchant(false);
        }
    }

    // Check for collisions with obstacles
    for (Obstacle* obstacle : *someObstacles)
    {
        // Create a fictive avatar to predict collisions
        QRect fictiveAvatar = itsAvatar;
        fictiveAvatar.translate(itsXSpeed, itsYSpeed);

        // Find the intersection between the fictive avatar and the obstacle
        QRect intersection = fictiveAvatar.intersected(obstacle->getRect());
        // Continue adjusting position until no collision is detected
        while (!intersection.isEmpty() and !(obstacle->getItsState()==DETECTION and salleState))
        {
            // If vertical speed dominates or both are equal, adjust vertical speed
            if (abs(itsYSpeed / intersection.height()) >= abs(itsXSpeed / intersection.width()))
            {
                // Adjust vertical speed based on collision direction
                if (itsYSpeed > 0)
                    itsYSpeed -= intersection.height();
                else if (itsYSpeed < 0)
                    itsYSpeed += intersection.height();
            }
            else
            {
                // Adjust horizontal speed based on collision direction
                if (itsXSpeed > 0)
                    itsXSpeed -= intersection.width();
                else if (itsXSpeed < 0)
                    itsXSpeed += intersection.width();
            }
            // Recalculate intersection to check for new collisions after adjustment
            fictiveAvatar = itsAvatar;
            fictiveAvatar.translate(itsXSpeed, itsYSpeed);

            intersection = fictiveAvatar.intersected(obstacle->getRect());
            isObstacleMoveable(someObstacles,obstacle);
        }
    }
    // Move the avatar by the adjusted speeds
    itsAvatar.translate(itsXSpeed, itsYSpeed);
}

void Hero::isObstacleMoveable(std::list<Obstacle *> *someObstacles, Obstacle* obstacle)
{
    if (obstacle->getItsState()==MOVEABLE)
    {
        int aX = 0;
        int aY = 0;

        if (itsRight)
        {
            aX = 96;
        }
        else if (itsLeft)
        {
            aX = -96;
        }

        else if (itsDown)
        {
            aY = 96;
        }
        else if (itsUp)
        {
            aY = -96;
        }

        // Déplacer l'obstacle
        for (Obstacle* obstacle : *someObstacles)
        {
            // Create a fictive avatar to predict collisions
            QRect fictiveAvatar = itsAvatar;
            fictiveAvatar.translate(itsXSpeed, itsYSpeed);

            // Find the intersection between the fictive avatar and the obstacle
            QRect intersection = fictiveAvatar.intersected(obstacle->getRect());
            // Continue adjusting position until no collision is detected
            while (!intersection.isEmpty() and obstacle->getItsState()!=DETECTION)
            {
                // If vertical speed dominates or both are equal, adjust vertical speed
                if (abs(itsYSpeed / intersection.height()) >= abs(itsXSpeed / intersection.width()))
                {
                    // Adjust vertical speed based on collision direction
                    if (itsYSpeed > 0)
                        itsYSpeed -= intersection.height();
                    else if (itsYSpeed < 0)
                        itsYSpeed += intersection.height();
                }
                else
                {
                    // Adjust horizontal speed based on collision direction
                    if (itsXSpeed > 0)
                        itsXSpeed -= intersection.width();
                    else if (itsXSpeed < 0)
                        itsXSpeed += intersection.width();
                }
                // Recalculate intersection to check for new collisions after adjustment
                fictiveAvatar = itsAvatar;
                fictiveAvatar.translate(itsXSpeed, itsYSpeed);

                intersection = fictiveAvatar.intersected(obstacle->getRect());
                isObstacleMoveable(someObstacles,obstacle);
            }
        }
        obstacle->moveObstacle(aX, aY);

        qDebug()<<"x : "<<(obstacle->getRect().x()-576)<<"y : "<<(obstacle->getRect().y()-192);
    }
}

void Hero::updateProjoPosition(std::list<Obstacle *>* someObstacles, std::list<Ennemi*> * someEnnemies)
{
    for (Obstacle *obstacle : *someObstacles) {
        if (obstacle->getItsState() != THROUGH)
        {
            // Create a fictive avatar to predict collisions
            QRect fictiveAvatar = *itsProjo;

            switch(itsProjoDirection)
            {
            case 0: fictiveAvatar.translate(+itsDistWeaponEquipped->getItsSpeed(), 0); break;
            case 1: fictiveAvatar.translate(0, +itsDistWeaponEquipped->getItsSpeed()); break;
            case 2: fictiveAvatar.translate(-itsDistWeaponEquipped->getItsSpeed(), 0); break;
            case 3: fictiveAvatar.translate(0, -itsDistWeaponEquipped->getItsSpeed()); break;
            }

            // Find the intersection between the fictive avatar and the obstacle
            QRect intersection = fictiveAvatar.intersected(obstacle->getRect());
            // Continue adjusting position until no collision is detected
            if(!intersection.isEmpty())
            {
                delete itsProjo;
                itsProjo = nullptr;
                isShooting();
                break;
            }
        }

    }

    if (isShooting())
    {
        for (Ennemi* ennemi : *someEnnemies)
        {
            if(ennemi->getItsEtat() == ALIVE)
            {
                QRect fictiveAvatar = *itsProjo;

                switch(itsProjoDirection)
                {
                case 0: fictiveAvatar.translate(+itsDistWeaponEquipped->getItsSpeed(), 0); break;
                case 1: fictiveAvatar.translate(0, +itsDistWeaponEquipped->getItsSpeed()); break;
                case 2: fictiveAvatar.translate(-itsDistWeaponEquipped->getItsSpeed(), 0); break;
                case 3: fictiveAvatar.translate(0, -itsDistWeaponEquipped->getItsSpeed()); break;
                }

                // Find the intersection between the fictive avatar and the obstacle
                QRect intersection = fictiveAvatar.intersected(ennemi->getItsAvatar());

                // Continue adjusting position until no collision is detected
                if(!intersection.isEmpty())
                {
                    delete itsProjo;
                    itsProjo = nullptr;
                    ennemi->getHurt(itsDistWeaponEquipped->getItsDamage());
                    ennemi->setItsSpeed(itsDistWeaponEquipped->getItsAmmo()->getItsCapacity());
                    ennemi->setItsHurt(E_HURTING);
                    if(ennemi->getItsHealth() <= 0)
                    {
                        itsHeroBadge+=ennemi->getItsBadge();
                        ennemi->setItsEtat();
                    }
                    break;
                }
            }
        }
    }

    if (isShooting())
    {
        switch(itsProjoDirection)
        {
        case 0: itsProjo->translate(+itsDistWeaponEquipped->getItsSpeed(), 0); break;
        case 1: itsProjo->translate(0, +itsDistWeaponEquipped->getItsSpeed()); break;
        case 2: itsProjo->translate(-itsDistWeaponEquipped->getItsSpeed(), 0); break;
        case 3: itsProjo->translate(0, -itsDistWeaponEquipped->getItsSpeed()); break;
        }
    }
}

void Hero::distance_attack()
{
    if (!isShooting() && itsDistWeaponEquipped != nullptr && itsDistWeaponEquipped->getItsAmmo() != nullptr && itsDistWeaponEquipped->getItsAmmo()->getItsQuantity()>0)
    {
        itsDistWeaponEquipped->getItsAmmo()->setItsQuantity(-1);
        itsProjoDirection = itsDirection;
        itsProjo = new QRect(itsAvatar.x()+20, itsAvatar.y()+20, 40, 40);
    }
}

/**
 * @function moveUp
 * @brief Activer le mouvement vers le haut
 */

void Hero::moveUp(bool enable)
{
    itsUp = enable;
}

void Hero::moveDown(bool enable)
{
    itsDown = enable;
}

void Hero::moveRight(bool enable)
{
    itsRight = enable;
}

void Hero::moveLeft(bool enable)
{
    itsLeft = enable;
}

void Hero::setItsAnimation(animation animation)
{
    itsAnimation = animation;
}

int Hero::getItsXSpeed()
{
    return itsXSpeed;
}

int Hero::getItsYSpeed()
{
    return itsYSpeed;
}

void Hero::setItsHealth(int damage)
{
    itsHealth -= damage;
    hurt = HURTING;
}

void Hero::setItsHurt(hurtState hurtstate)
{
    hurt = hurtstate;
}

void Hero::setItsHeroBadge(int amount)
{
    itsHeroBadge += amount;
}

dir Hero::getItsDirection()
{
    return itsDirection;
}

animation Hero::getItsAnimation()
{
    return itsAnimation;
}

int Hero::getItsMaxHealth()
{
    return itsMaxHealth;
}

int Hero::getItsHeroBadge()
{
    return itsHeroBadge;
}

hurtState Hero::isHurt()
{
    return hurt;
}

Consommable * Hero::getItsConsoEquipped()
{
    return itsConsoEquipped;
}

QElapsedTimer Hero::getItsTimer()
{
    return itsTimer;
}

void Hero::startItsTimer()
{
    itsTimer.start();
}

qint64 Hero::itsTimeElapsed()
{
    return itsTimer.elapsed();
}

QElapsedTimer Hero::getItsAttackTimer()
{
    return itsAttackTimer;
}

void Hero::invalidateItsAttackTimer()
{
    itsAttackTimer.invalidate();
}

qint64 Hero::itsAttackTimeElapsed()
{
    return itsAttackTimer.elapsed();
}

void Hero::setItsDirection(dir dir)
{
    itsDirection = dir;
}

void Hero::setItsAttacking(bool isAttacking)
{
    itsAttacking = isAttacking;
}

void Hero::melee_attack(std::list<Ennemi*> * someEnnemies)
{
    if (!itsAttackTimer.isValid())
    {
        for (Ennemi* ennemy : *someEnnemies)
        {
            std::vector<QRect> vect;
            vect.push_back(QRect(itsAvatar.x()+80, itsAvatar.y()-8, TILE, TILE));
            vect.push_back(QRect(itsAvatar.x()-8, itsAvatar.y()+80, TILE, TILE));
            vect.push_back(QRect(itsAvatar.x()-TILE, itsAvatar.y()-8, TILE, TILE));
            vect.push_back(QRect(itsAvatar.x()-8, itsAvatar.y()-TILE, TILE, TILE));

            // Create a fictive avatar to simulate the range
            QRect fictiveAvatar = vect.at(itsDirection);

            itsAttacking = true;
            itsAttackTimer.start();
            // Find the intersection between the fictive avatar and the obstacle
            QRect intersection = fictiveAvatar.intersected(ennemy->getItsAvatar());
            // Continue adjusting position until no collision is detected
            if(!intersection.isEmpty())
            {
                ennemy->getHurt(itsCaCWeaponEquipped->getItsDamage());
                ennemy->setItsHurt(E_HURTING);
                if(ennemy->getItsHealth() <= 0)
                {
                    itsHeroBadge+=ennemy->getItsBadge();
                    ennemy->setItsEtat();
                }
            }
        }
    }
}

bool Hero::isAttacking()
{
    return itsAttacking;
}

bool Hero::isShooting()
{
    return (itsProjo != nullptr)?true : false;
}

int Hero::isChangingSalle()
{
    if(itsAvatar.x()<6*96)
    {
        itsAvatar.moveTo(17*96,5*96);
        return 4;
    }
    else if (itsAvatar.x() > 18*96)
    {
        itsAvatar.moveTo(6*96,5*96);
        return 2;
    }
    else if (itsAvatar.y() < 2*96)
    {
        itsAvatar.moveTo(11.5*96,8*96);
        return 1;

    }
    else if (itsAvatar.y() > 9*96)
    {
        itsAvatar.moveTo(11.5*96,2*96);
        return 3;
    }
    else
    {
        return 0;
    }
}

QRect * Hero::getItsProjo()
{
    return itsProjo;
}

bool Hero::isCloseToMerchant()
{
    return closeToMerchant;
}

void Hero::setItsCloseToMerchant(bool enable)
{
    closeToMerchant = enable;
}

CaC * Hero::getItsCaCWeapon()
{
    return itsCaCWeaponEquipped;
}

Dist * Hero::getItsDistWeapon()
{
    return itsDistWeaponEquipped;
}

CaC *Hero::getItsCacWeapon()
{
    return itsCaCWeaponEquipped;
}

std::vector<Dist *> Hero::getItsListOfDistWeapon()
{
    return itsDistWeapons;
}

std::vector<CaC *> Hero::getItsListOfCaCWeapons()
{
    return itsCaCWeapons;
}

void Hero::setItsCaCWeaponEquipped(CaC *cacWeapon)
{
    itsCaCWeaponEquipped = cacWeapon;
}

void Hero::setItsDistWeaponEquipped(Dist *distWeapon)
{
    itsDistWeaponEquipped = distWeapon;
}

void Hero::useConsommable()
{
    if (itsConsoEquipped != nullptr and itsHealth > 0)
    {
        if (itsConsoEquipped->getItsQuantity() > 0)
        {
            if (itsHealth == itsMaxHealth)
            {
                return;
            }

            itsHealth+=itsConsoEquipped->getItsEffect();
            itsConsoEquipped->setItsQuantity(-1);

            if (itsHealth >= itsMaxHealth)
            {
                itsHealth = itsMaxHealth;
            }

            if (itsConsoEquipped->getItsQuantity() == 0)
            {
                for (Consommable * item : itsConso)
                {
                    if (item->getItsCapacity() != 0)
                    {
                        itsConsoEquipped = item;
                    }
                }
            }
        }
    }
}

void Hero::collect(Items * item)
{
    if (item->isOnTheFloor())
    {
        if (item->getItsType() == "Consommable")
        {
            for (Consommable * heroItem : itsConso)
            {
                if(item->getItsName() == heroItem->getItsName())
                {
                    heroItem->setItsQuantity(item->getItsQuantity());
                    return ;
                }
            }

            Consommable * aConso = new Consommable(item->getItsCapacity(), *item);
            itsConso.push_back(aConso);

            if (itsConsoEquipped == nullptr)
            {
                itsConsoEquipped = itsConso.at(0);
            }
        }

        else if (item->getItsType() == "Munitions")
        {
            for (Munitions * heroAmmo : itsAmmo)
            {
                if(item->getItsName() == heroAmmo->getItsName())
                {
                    heroAmmo->setItsQuantity(item->getItsQuantity());
                    return ;
                }
            }

            Munitions * anAmmo = new Munitions(item->getItsCapacity(), *item);
            itsAmmo.push_back(anAmmo);

            for (Dist * aDistWeapon : itsDistWeapons)
            {
                if (aDistWeapon->getItsName() == DistAmmo.find(anAmmo->getItsName())->second)
                {
                    aDistWeapon->setItsAmmo(anAmmo);
                }
            }
        }

        else if (item->getItsType() == "Buff")
        {
            itsMaxHealth += item->getItsCapacity();
        }

        else if (item->getItsType() == "CaCWeapon")
        {
            CaC * aCaCWeapon = new CaC(item->getItsName(), item->getItsQRect(), item->getItsCapacity(), item->getItsQuantity());
            itsCaCWeapons.push_back(aCaCWeapon);
        }

        else
        {
            Dist * aDistWeapon = new Dist(item->getItsName(), item->getItsQRect(), item->getItsCapacity(), item->getItsQuantity());
            itsDistWeapons.push_back(aDistWeapon);

            for (Munitions * anAmmo :itsAmmo)
            {
                if (anAmmo->getItsName() == DistAmmo.find(aDistWeapon->getItsName())->second)
                {
                    aDistWeapon->setItsAmmo(anAmmo);
                }
            }

            if (itsDistWeaponEquipped == nullptr && aDistWeapon->getItsType() == "DistWeapon")
            {
                itsDistWeaponEquipped = aDistWeapon;
            }
        }
    }
}

void Hero::interact()
{

}

void Hero::buy()
{

}

dir Hero::getItsProjoDir()
{
    return itsProjoDirection;
}

