#include "cac_ennemi.h"

// Constructeur de la classe CaC_Ennemi
CaC_Ennemi::CaC_Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth , int nbBadge)
    : Ennemi(ID, damage, aAvatar, aSpeed, aHealth, nbBadge), direction(0), isAttacking(false), currentIndex(0)
{
    detectionTimer.invalidate();
    attackCooldownTimer.invalidate();
    detectionCooldownTimer.invalidate();

    // Ajouter des points au chemin de l'ennemi
    add_point(itsAvatar.x() + 1, itsAvatar.y());
    add_point(itsAvatar.x() + 200, itsAvatar.y());
    add_point(itsAvatar.x() + 200, itsAvatar.y() + 190);
    add_point(itsAvatar.x(), itsAvatar.y() + 190);

    // Initialisation des items de l'ennemi
    Items * anItem = new Items("cafe", QRect(1000, 600, 10*6, 10*6), "Consommable", 2, 1, true);
    Items * anAmmo = new Items("agrafe", QRect(1000, 600, 10*6, 10*6), "Munitions", 1, 5, true);
    itsItemsList->push_back(anItem);
    itsItemsList->push_back(anAmmo);
}

// Méthode pour attaquer le héros
void CaC_Ennemi::attack(Hero* aHero, std::list<Obstacle*> * someObstacles)
{
    aHero->setItsHealth(itsDamage);
    isAttacking = false;
}

// Méthode pour détecter le héros
bool CaC_Ennemi::heroDetection(Hero* aHero)
{
    QRect detectionZone;
    int sizeOfDetection = 40;

    switch(direction)
    {
    case 0 ... 19: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() + sizeOfDetection, itsAvatar.width(), itsAvatar.height()); break;
    case 20 ... 39: detectionZone = QRect(itsAvatar.x() - sizeOfDetection, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    case 40 ... 59: detectionZone = QRect(itsAvatar.x(), itsAvatar.y() - sizeOfDetection, itsAvatar.width(), itsAvatar.height()); break;
    case 60 ... 79: detectionZone = QRect(itsAvatar.x() + sizeOfDetection, itsAvatar.y(), itsAvatar.width(), itsAvatar.height()); break;
    default: return false;
    }

    if (detectionZone.intersects(aHero->getItsAvatar()))
    {
        if (detectionTimer.elapsed() >= 100)
        {
            detectionCooldownTimer.start();
            detectionTimer.restart();
            isAttacking = true; // Commence l'attaque
            return true;
        }
    }
    else
    {
        isAttacking = false;
        detectionTimer.restart();  // Réinitialise le timer si le héros n'est pas dans la zone de détection
    }
    return false;
}

// Ajouter un point au chemin de l'ennemi
void CaC_Ennemi::add_point(int x, int y)
{
    chemin.push_back(QPoint(x, y));
}

// Définit l'état de l'ennemi comme mort
void CaC_Ennemi::setItsEtat()
{
    itsEtat = DEAD;
}

// Met à jour la position du projectile (inutile pour CaC_Ennemi)
void CaC_Ennemi::updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles)
{
    // Aucun projectile pour cet ennemi
}

// Indique si l'ennemi tire (toujours faux pour CaC_Ennemi)
bool CaC_Ennemi::isShooting()
{
    return false;
}

// Met à jour la position de l'ennemi
void CaC_Ennemi::updatePosition(Hero* aHero, std::list<Obstacle*> * someObstacles)
{
    if(itsEtat == ALIVE)
    {
        if(itsID != 0)
        {
            if (isAttacking)
            {
                if (attackCooldownTimer.isValid() && attackCooldownTimer.elapsed() >= 1000) // 1 seconde de cooldown
                {
                    isAttacking = false;
                    attackCooldownTimer.invalidate();
                }
            }
            else if (detectionCooldownTimer.isValid() && detectionCooldownTimer.elapsed() < 1000) // 2 secondes de cooldown entre les détections
            {
                // Ne rien faire, juste attendre la fin du cooldown
            }
            else
            {
                if (currentIndex >= chemin.size())
                {
                    currentIndex = 0; // Réinitialiser au début du chemin
                }
                // Calculer le vecteur directionnel vers le prochain point
                QPoint nextPoint = chemin[currentIndex];
                QPoint directionVector = nextPoint - itsAvatar.topLeft();

                // Normaliser le vecteur directionnel
                double length = std::sqrt(directionVector.x() * directionVector.x() + directionVector.y() * directionVector.y());
                QPointF normalizedDirection(directionVector.x() / length, directionVector.y() / length);

                // Calculer la nouvelle position
                int newX = itsAvatar.left() + static_cast<int>(normalizedDirection.x() * itsSpeed);
                int newY = itsAvatar.top() + static_cast<int>(normalizedDirection.y() * itsSpeed);

                // Déplacer le QRect à la nouvelle position
                itsAvatar.moveTo(newX, newY);

                // Vérifier si nous avons atteint (ou sommes très proches de) le prochain point du chemin
                if (std::abs(newX - nextPoint.x()) < itsSpeed && std::abs(newY - nextPoint.y()) < itsSpeed)
                {
                    currentIndex++;
                }

                direction = (direction + 1) % 80;

                if (heroDetection(aHero))
                {
                    attack(aHero, someObstacles);
                }
            }
        }
    }
}

// Définit si l'ennemi est en train d'attaquer
void CaC_Ennemi::setIsAttacking(bool attacking)
{
    isAttacking = attacking;
}

// Vérifie si l'ennemi est en train d'attaquer
bool CaC_Ennemi::IsAttacking()
{
    return isAttacking;
}

// Récupère la direction de l'ennemi
int CaC_Ennemi::getItsDirection()
{
    return direction;
}

// Récupère le timer de blessure de l'ennemi
QElapsedTimer CaC_Ennemi::getItsHurtTimer()
{
    return itsHurtTimer;
}

// Démarre le timer de blessure de l'ennemi
void CaC_Ennemi::startItsHurtTimer()
{
    itsHurtTimer.start();
}

// Récupère le temps écoulé depuis que l'ennemi a été blessé
qint64 CaC_Ennemi::itsTimeHurtElapsed()
{
    return itsHurtTimer.elapsed();
}

// Définit l'état de blessure de l'ennemi
void CaC_Ennemi::setItsHurt(ennemiHurtState hurtState)
{
    hurt = hurtState;
}

// Récupère l'état de blessure de l'ennemi
ennemiHurtState CaC_Ennemi::isHurt()
{
    return hurt;
}

// Récupère le temps écoulé depuis le début du timer de détection
int CaC_Ennemi::getItsDetectionTimer()
{
    return detectionTimer.elapsed();
}
