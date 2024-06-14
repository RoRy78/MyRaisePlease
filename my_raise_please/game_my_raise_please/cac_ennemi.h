#ifndef CAC_ENNEMI_H
#define CAC_ENNEMI_H

#include "include.h"
#include "ennemi.h"

/**
 * @class CaC_Ennemi
 * @brief Classe représentant un ennemi de corps à corps dans le jeu.
 *
 * La classe CaC_Ennemi hérite de la classe Ennemi et ajoute des fonctionnalités spécifiques
 * aux ennemis de corps à corps, telles que les attaques rapprochées et la détection de héros.
 */
class CaC_Ennemi : public Ennemi
{
private:
    int direction; /**< Direction actuelle de l'ennemi. */
    bool isAttacking; /**< Indique si l'ennemi est en train d'attaquer. */
    std::vector<QPoint> chemin; /**< Chemin que l'ennemi suit. */
    int currentIndex; /**< Index actuel dans le chemin. */
    QElapsedTimer attackCooldownTimer; /**< Timer pour le délai entre les attaques. */
    QElapsedTimer detectionTimer; /**< Timer pour la détection du héros. */
    QElapsedTimer detectionCooldownTimer; /**< Timer pour le délai entre les détections. */
    QElapsedTimer itsHurtTimer; /**< Timer pour gérer l'état de blessure de l'ennemi. */
    ennemiHurtState hurt = E_SAFE; /**< État de blessure de l'ennemi. */

public:
    /**
     * @brief Constructeur pour créer un ennemi de corps à corps avec des attributs spécifiques.
     * @author Esteban Guy
     * @param ID Identifiant de l'ennemi.
     * @param damage Dégâts infligés par l'ennemi.
     * @param aAvatar Rectangle représentant la position et la taille de l'ennemi.
     * @param aSpeed Vitesse de déplacement de l'ennemi.
     * @param aHealth Points de santé de l'ennemi.
     * @param nbBadge Nombre de badges de l'ennemi.
     */
    CaC_Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, int nbBadge);

    /**
     * @brief Met à jour la position de l'ennemi en fonction du héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @param someObstacles Liste des obstacles présents.
     */
    void updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles);

    /**
     * @brief Fait attaquer l'ennemi sur un héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros à attaquer.
     * @param someObstacles Liste des obstacles présents.
     */
    void attack(Hero* aHero, std::list<Obstacle*> * someObstacles);

    /**
     * @brief Détecte la présence d'un héros.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @return True si le héros est détecté, false sinon.
     */
    bool heroDetection(Hero* aHero);

    /**
     * @brief Ajoute un point au chemin de l'ennemi.
     * @author Esteban Guy
     * @param x Coordonnée x du point.
     * @param y Coordonnée y du point.
     */
    void add_point(int x, int y);

    /**
     * @brief Démarre le timer de blessure de l'ennemi.
     * @author Esteban Guy
     */
    void startItsHurtTimer();

    /**
     * @brief Obtient le temps écoulé depuis que l'ennemi a été blessé.
     * @author Esteban Guy
     * @return Temps écoulé en millisecondes.
     */
    qint64 itsTimeHurtElapsed();

    // Getters

    /**
     * @brief Obtient la direction actuelle de l'ennemi.
     * @author Esteban Guy
     * @return La direction de l'ennemi.
     */
    int getItsDirection();

    /**
     * @brief Vérifie si l'ennemi est en train d'attaquer.
     * @author Esteban Guy
     * @return True si l'ennemi attaque, false sinon.
     */
    bool IsAttacking();

    /**
     * @brief Obtient le timer de blessure de l'ennemi.
     * @author Esteban Guy
     * @return Le timer de blessure.
     */
    QElapsedTimer getItsHurtTimer();

    /**
     * @brief Obtient l'état de blessure de l'ennemi.
     * @author Esteban Guy
     * @return L'état de blessure de l'ennemi.
     */
    ennemiHurtState isHurt();

    /**
     * @brief Obtient le timer de détection de l'ennemi.
     * @author Esteban Guy
     * @return Le timer de détection.
     */
    int getItsDetectionTimer();

    // Setters

    /**
     * @brief Définit si l'ennemi est en train d'attaquer.
     * @author Esteban Guy
     * @param attacking True si l'ennemi attaque, false sinon.
     */
    void setIsAttacking(bool attacking);

    /**
     * @brief Définit l'état de blessure de l'ennemi.
     * @author Esteban Guy
     * @param hurtState L'état de blessure de l'ennemi.
     */
    void setItsHurt(ennemiHurtState hurtState);

    /**
     * @brief Définit l'état actuel de l'ennemi.
     * @author Esteban Guy
     */
    void setItsEtat();

    /**
     * @brief Met à jour les projectiles de l'ennemi en fonction du héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @param someObstacles Liste des obstacles présents.
     */
    void updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles);

    /**
     * @brief Vérifie si l'ennemi est en train de tirer.
     * @author Esteban Guy
     * @return True si l'ennemi tire, false sinon.
     */
    bool isShooting();
};

#endif // CAC_ENNEMI_H
