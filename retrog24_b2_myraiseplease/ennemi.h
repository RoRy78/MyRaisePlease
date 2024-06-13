#ifndef ENNEMI_H
#define ENNEMI_H

#include "include.h"
#include "avatar.h"
#include "hero.h"
#include "obstacle.h"
#include "items.h"

/**
 * @enum etat
 * @brief Énumération représentant l'état d'un ennemi (mort ou vivant).
 */
enum etat {
    DEAD,   /**< Ennemi mort. */
    ALIVE   /**< Ennemi vivant. */
};

/**
 * @enum ennemiHurtState
 * @brief Énumération représentant l'état de blessure d'un ennemi.
 */
enum ennemiHurtState {
    E_SAFE,     /**< État sûr, pas blessé. */
    E_HURTING,  /**< En train de subir des dégâts. */
    E_HURT      /**< Blessé. */
};

/**
 * @class Ennemi
 * @brief Classe représentant un ennemi dans le jeu.
 *
 * La classe Ennemi hérite de la classe Avatar et définit les caractéristiques générales
 * d'un ennemi, telles que son identifiant, ses dégâts, sa santé, etc.
 */
    class Ennemi : public Avatar
    {
        protected:
            int itsID;                      /**< Identifiant unique de l'ennemi. */
        int itsDamage;                  /**< Dégâts infligés par l'ennemi. */
        int itsHealth;                  /**< Points de santé de l'ennemi. */
    etat itsEtat;                   /**< État actuel de l'ennemi (mort ou vivant). */
    int itsBadge;                   /**< Nombre de badges de l'ennemi. */
        int nbOfDrop;                   /**< Nombre d'objets à lâcher lors de la mort de l'ennemi. */
        bool hasDropped = false;        /**< Indique si l'ennemi a déjà lâché ses objets. */
        QElapsedTimer itsHurtTimer;     /**< Timer pour gérer l'état de blessure de l'ennemi. */
        ennemiHurtState hurt = E_SAFE;  /**< État de blessure de l'ennemi. */
    QRect * itsProjo = nullptr;     /**< Rectangle représentant le projectile de l'ennemi. */
    std::vector<Items *> * itsItemsList; /**< Liste des objets portés par l'ennemi. */

public:
    /**
     * @brief Constructeur pour créer un ennemi avec des attributs spécifiques.
     * @author Esteban Guy
     * @param ID Identifiant unique de l'ennemi.
     * @param damage Dégâts infligés par l'ennemi.
     * @param aAvatar Rectangle représentant la position et la taille de l'ennemi.
     * @param aSpeed Vitesse de déplacement de l'ennemi.
     * @param aHealth Points de santé de l'ennemi.
     * @param aNbBadge Nombre de badges de l'ennemi.
     */
        Ennemi(int ID, int damage, QRect aAvatar, float aSpeed, int aHealth, int aNbBadge = 10);

        /**
     * @brief Met à jour la position de l'ennemi en fonction du héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @param someObstacles Liste des obstacles présents.
     */
        virtual void updatePosition(Hero *aHero, std::list<Obstacle*> * someObstacles);

        /**
     * @brief Fait attaquer l'ennemi sur un héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros à attaquer.
     * @param someObstacles Liste des obstacles présents.
     */
        virtual void attack(Hero* aHero, std::list<Obstacle*> * someObstacles);

        /**
     * @brief Détecte la présence d'un héros.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @return True si le héros est détecté, false sinon.
     */
        virtual bool heroDetection(Hero* aHero);

        /**
     * @brief Lâche des objets lors de la mort de l'ennemi.
     *
     * @return Pointeur vers l'objet lâché.
     */
        Items * dropItems();

        /**
     * @brief Ajoute un point au chemin de l'ennemi.
     * @author Esteban Guy
     * @param x Coordonnée x du point.
     * @param y Coordonnée y du point.
     */
        virtual void add_point(int x, int y);

        /**
     * @brief Démarre le timer de blessure de l'ennemi.
     * @author Esteban Guy
     */
        virtual void startItsHurtTimer();

        /**
     * @brief Obtient le temps écoulé depuis que l'ennemi a été blessé.
     * @author Esteban Guy
     * @return Temps écoulé en millisecondes.
     */
        virtual qint64 itsTimeHurtElapsed();

        // Getters

        /**
     * @brief Obtient l'état actuel de l'ennemi (mort ou vivant).
     * @author Esteban Guy
     * @return L'état de l'ennemi.
     */
        etat getItsEtat();

        /**
     * @brief Obtient l'identifiant unique de l'ennemi.
     * @author Esteban Guy
     * @return L'identifiant de l'ennemi.
     */
        int getItsID();

        /**
     * @brief Obtient le nombre de badges de l'ennemi.
     * @author Esteban Guy
     * @return Le nombre de badges.
     */
        virtual int getItsBadge();

        /**
     * @brief Obtient la direction actuelle de l'ennemi.
     * @author Esteban Guy
     * @return La direction de l'ennemi.
     */
        virtual int getItsDirection();

        /**
     * @brief Vérifie si l'ennemi est en train d'attaquer.
     * @author Esteban Guy
     * @return True si l'ennemi attaque, false sinon.
     */
        virtual bool IsAttacking();

        /**
     * @brief Obtient le timer de blessure de l'ennemi.
     * @author Esteban Guy
     * @return Le timer de blessure.
     */
        virtual QElapsedTimer getItsHurtTimer();

        /**
     * @brief Obtient l'état de blessure de l'ennemi.
     * @author Esteban Guy
     * @return L'état de blessure de l'ennemi.
     */
        virtual ennemiHurtState isHurt();

        /**
     * @brief Obtient le timer de détection de l'ennemi.
     * @author Esteban Guy
     * @return Le timer de détection.
     */
        virtual int getItsDetectionTimer();

        // Setters

        /**
     * @brief Définit si l'ennemi est en train d'attaquer.
     * @author Esteban Guy
     * @param attacking True si l'ennemi attaque, false sinon.
     */
        virtual void setIsAttacking(bool attacking);

        /**
     * @brief Définit l'état de blessure de l'ennemi.
     * @author Esteban Guy
     * @param hurtState L'état de blessure de l'ennemi.
     */
        virtual void setItsHurt(ennemiHurtState hurtState);

        /**
     * @brief Définit l'état actuel de l'ennemi.
     * @author Esteban Guy
     */
        virtual void setItsEtat();

        /**
     * @brief Obtient le rectangle représentant le projectile de l'ennemi.
     * @author Esteban Guy
     * @return Pointeur vers le rectangle du projectile.
     */
        virtual QRect * getItsProjo();

        /**
     * @brief Met à jour les projectiles de l'ennemi en fonction du héros et des obstacles.
     * @author Esteban Guy
     * @param aHero Pointeur vers le héros.
     * @param someObstacles Liste des obstacles présents.
     */
        virtual void updateProjo(Hero *aHero, std::list<Obstacle *> *someObstacles);

        /**
     * @brief Vérifie si l'ennemi est en train de tirer.
     * @author Esteban Guy
     * @return True si l'ennemi tire, false sinon.
     */
        virtual bool isShooting();
    };

#endif // ENNEMI_H
