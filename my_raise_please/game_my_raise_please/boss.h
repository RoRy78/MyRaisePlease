#ifndef BOSS_H
#define BOSS_H

#include "include.h"
#include "ennemi.h"

/**
 * @enum typeOfAttack
 * @brief Enumération représentant les types d'attaque possibles pour le boss.
 */
enum typeOfAttack {
    cac,  /**< Attaque de corps à corps. */
    dist, /**< Attaque à distance. */
    none  /**< Pas d'attaque. */
};

/**
 * @class Boss
 * @brief Classe représentant un boss dans le jeu.
 * @author Esteban Guy
 * La classe Boss hérite de la classe Ennemi et ajoute des fonctionnalités spécifiques aux boss,
 * telles que les attaques et la détection de héros.
 */
class Boss : public Ennemi
{
private:
    int direction; /**< Direction actuelle du boss. */
    bool isAttacking; /**< Indique si le boss est en train d'attaquer. */
    bool IsShooting = false; /**< Indique si le boss est en train de tirer. */
    QElapsedTimer attackCooldownTimer; /**< Timer pour le délai entre les attaques. */
    std::vector<QPoint> chemin; /**< Chemin que le boss suit. */
    int currentIndex; /**< Index actuel dans le chemin. */
    QElapsedTimer detectionTimer; /**< Timer pour la détection du héros. */
    QElapsedTimer detectionCooldownTimer; /**< Timer pour le délai entre les détections. */
    typeOfAttack itsAttack; /**< Type d'attaque actuel du boss. */

    int itsProjoDirection; /**< Direction actuelle du projectile du boss. */
    dir itsDirection = UP; /**< Direction actuelle du boss. */

public:
    /**
     * @brief Constructeur pour créer un boss avec des attributs spécifiques.
     * @author Esteban Guy
     * @param ID Identifiant du boss.
     * @param damage Dégâts infligés par le boss.
     * @param aAvatar Rectangle représentant la position et la taille du boss.
     * @param aSpeed Vitesse de déplacement du boss.
     * @param aHealth Points de santé du boss.
     * @param nbBadge Nombre de badges du boss.
     */
    Boss(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, int nbBadge);

    /**
     * @brief Ajoute un point au chemin du boss.
     *@author Esteban Guy
     * @param x Coordonnée x du point.
     * @param y Coordonnée y du point.
     */
    void add_point(int x, int y);

    /**
     * @brief Définit l'état actuel du boss.
     * @author Esteban Guy
     */
    void setItsEtat();

    /**
     * @brief Fait attaquer le boss sur un héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros à attaquer.
     * @param someObstacles Liste des obstacles présents.
     */
    void attack(Hero* aHero, std::list<Obstacle*> * someObstacles);

    /**
     * @brief Met à jour la position du boss en fonction du héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @param someObstacles Liste des obstacles présents.
     */
    void updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles);

    /**
     * @brief Détecte la présence d'un héros.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @return True si le héros est détecté, false sinon.
     */
    bool heroDetection(Hero* aHero);

    /**
     * @brief Définit si le boss est en train d'attaquer.
     * @author Esteban Guy
     * @param attacking True si le boss attaque, false sinon.
     */
    void setIsAttacking(bool attacking);

    /**
     * @brief Vérifie si le boss est en train d'attaquer.
     * @author Esteban Guy
     * @return True si le boss attaque, false sinon.
     */
    bool IsAttacking();

    /**
     * @brief Obtient la direction actuelle du boss.
     * @author Esteban Guy
     * @return La direction du boss.
     */
    int getItsDirection();

    /**
     * @brief Vérifie si le boss est en train de tirer.
     * @author Esteban Guy
     * @return True si le boss tire, false sinon.
     */
    bool isShooting();

    /**
     * @brief Obtient le type d'attaque actuel du boss.
     * @author Esteban Guy
     * @return Le type d'attaque du boss.
     */
    typeOfAttack getItsAttack();

    /**
     * @brief Met à jour les projectiles du boss en fonction du héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @param someObstacles Liste des obstacles présents.
     */
    void updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles);

    /**
     * @brief Obtient le rectangle représentant le projectile du boss.
     * @author Esteban Guy
     * @return Pointeur vers le rectangle du projectile.
     */
    QRect* getItsProjo();
};

#endif // BOSS_H
