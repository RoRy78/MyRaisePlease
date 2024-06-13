#ifndef HERO_H
#define HERO_H

#include "include.h"
#include "avatar.h"
#include "cac.h"
#include "ennemi.h"
#include "dist.h"
#include "consommable.h"
#include "marchand.h"
#include "munitions.h"
#include "items.h"
#include "buff.h"
#include "obstacle.h"

class Ennemi;

/**
 * @enum animation
 * @brief Enumération des états d'animation du héros.
 */
enum animation{
    IDLE,   /**< Animation par défaut. */
    POS1,   /**< Première animation. */
    POS2    /**< Deuxième animation. */
};

/**
 * @enum hurtState
 * @brief Enumération des états de blessure du héros.
 */
    enum hurtState
    {
     SAFE,       /**< État sûr. */
     HURTING,    /**< En train de subir des dégâts. */
     HURT        /**< Blessé. */
};

/**
 * @class Hero
 * @brief Représente le personnage principal du jeu.
 *
 * Cette classe gère les actions, les armes équipées, la santé et les interactions du héros.
 */
     class Hero : public Avatar
     {
      private:
    int itsMaxHealth;                       /**< Santé maximale du héros. */

    int itsHeroBadge;                       /**< Badges du héro. */
    int itsScore;                            /**< Score du héro. */

    int itsXSpeed;                          /**< Vitesse horizontale du héros. */
    int itsYSpeed;                          /**< Vitesse verticale du héros. */

    bool itsRight;                           /**< Indicateur de déplacement vers la droite. */
    bool itsLeft;                            /**< Indicateur de déplacement vers la gauche. */
    bool itsUp;                              /**< Indicateur de déplacement vers le haut. */
    bool itsDown;                            /**< Indicateur de déplacement vers le bas. */

    std::map<std::string, std::string> DistAmmo; /**< Cartographie des munitions à distance. */

    hurtState hurt=SAFE;                    /**< État de blessure actuel du héros. */
      QElapsedTimer itsTimer;                 /**< Timer pour mesurer le temps écoulé. */
      QElapsedTimer itsAttackTimer;           /**< Timer pour mesurer le temps écoulé depuis la dernière attaque. */

      animation itsAnimation;                 /**< Animation actuelle du héros. */
    dir itsDirection=DOWN;                  /**< Direction actuelle du héros. */
    bool itsAttacking = false;              /**< Indicateur d'attaque en cours. */

      bool closeToMerchant = false;           /**< Indicateur de proximité avec un marchand. */

    CaC* itsCaCWeaponEquipped = nullptr;    /**< Arme de corps à corps équipée. */
      Dist* itsDistWeaponEquipped = nullptr;  /**< Arme à distance équipée. */
      Consommable * itsConsoEquipped = nullptr; /**< Consommable équipé. */

      std::vector<Dist *> itsDistWeapons;     /**< Liste des armes à distance possédées. */
      std::vector<CaC *> itsCaCWeapons;       /**< Liste des armes de corps à corps possédées. */
      std::vector<Consommable *> itsConso;    /**< Liste des consommables possédés. */
      std::vector<Munitions *> itsAmmo;      /**< Liste des munitions possédées. */

      QRect * itsProjo = nullptr;             /**< Projectile du héros. */
    dir itsProjoDirection;                  /**< Direction du projectile du héros. */

public:
    /**
     * @brief Constructeur par défaut du héros.
     */
      Hero();

      /**
     * @brief Destructeur du héros pour nettoyer les ressources.
     */
      ~Hero();

      /**
     * @brief Met à jour la position du héros en fonction des obstacles, des objets et du marchand.
     *
     * @param someObstacles Liste des obstacles.
     * @param someItems Liste des objets.
     * @param aMarchand Marchand.
     * @param salleState État de la salle.
     */
      void updatePosition(std::list<Obstacle *>* someObstacles, std::vector<Items *> * someItems,  Marchand * aMarchand, bool salleState);

      /**
     * @brief Vérifie si un obstacle est déplaçable.
     *
     * @param someObstacles Liste des obstacles.
     * @param obstacle Obstacle à vérifier.
     */
      void isObstacleMoveable(std::list<Obstacle *>* someObstacles, Obstacle* obstacle);

      /**
     * @brief Met à jour la position du projectile du héros en fonction des obstacles et des ennemis.
     *
     * @param someObstacles Liste des obstacles.
     * @param someEnnemies Liste des ennemis.
     */
      void updateProjoPosition(std::list<Obstacle *>* someObstacles, std::list<Ennemi*> * someEnnemies);

      /**
     * @brief Déclenche une attaque au corps à corps contre les ennemis.
     *
     * @param someEnnemies Liste des ennemis.
     */
      void melee_attack(std::list<Ennemi*> * someEnnemies);

      /**
     * @brief Déclenche une attaque à distance.
     */
      void distance_attack();

      /**
     * @brief Active ou désactive le mouvement vers le haut.
     *
     * @param enable Vrai pour activer, faux pour désactiver.
     */
      void moveUp(bool enable);

      /**
     * @brief Active ou désactive le mouvement vers le bas.
     *
     * @param enable Vrai pour activer, faux pour désactiver.
     */
      void moveDown(bool enable);

      /**
     * @brief Active ou désactive le mouvement vers la droite.
     *
     * @param enable Vrai pour activer, faux pour désactiver.
     */
      void moveRight(bool enable);

      /**
     * @brief Active ou désactive le mouvement vers la gauche.
     *
     * @param enable Vrai pour activer, faux pour désactiver.
     */
      void moveLeft(bool enable);

      /**
     * @brief Définit l'animation actuelle du héros.
     *
     * @param animation Animation à définir.
     */
      void setItsAnimation(animation animation);

      /**
     * @brief Obtient la vitesse horizontale du héros.
     *
     * @return Vitesse horizontale du héros.
     */
      int getItsXSpeed();

      /**
     * @brief Obtient la vitesse verticale du héros.
     *
     * @return Vitesse verticale du héros.
     */
      int getItsYSpeed();

      /**
     * @brief Obtient la direction actuelle du héros.
     *
     * @return Direction actuelle du héros.
     */
      dir getItsDirection();

      /**
     * @brief Obtient l'animation actuelle du héros.
     *
     * @return Animation actuelle du héros.
     */
      animation getItsAnimation();

      /**
     * @brief Obtient la santé maximale du héros.
     *
     * @return Santé maximale du héros.
     */
      int getItsMaxHealth();

      /**
     * @brief Obtient les badges du héros.
     *
     * @return Badges du héros.
     */
      int getItsHeroBadge();

      /**
     * @brief Obtient le score du héro.
     *
     * @return score du héro.
     */
      int getItsScore();

      /**
     * @brief Obtient l'état de blessure du héros.
     *
     * @return État de blessure du héros.
     */
      hurtState isHurt();

      /**
     * @brief Obtient le consommable équipé par le héros.
     *
     * @return Consommable équipé par le héros.
     */
      Consommable * getItsConsoEquipped();

      /**
     * @brief Obtient le timer du héros.
     *
     * @return Timer du héros.
     */
      QElapsedTimer getItsTimer();

      /**
     * @brief Démarre le timer du héros.
     */
      void startItsTimer();

      /**
     * @brief Obtient le temps écoulé depuis le début du timer du héros.
     *
     * @return Temps écoulé depuis le début du timer du héros.
     */
      qint64 itsTimeElapsed();

      /**
     * @brief Définit l'état d'attaque du héros.
     *
     * @param isAttacking Vrai pour indiquer une attaque, faux sinon.
     */
      void setItsAttacking(bool isAttacking);

      /**
     * @brief Obtient le timer d'attaque du héros.
     *
     * @return Timer d'attaque du héros.
     */
      QElapsedTimer getItsAttackTimer();

      /**
     * @brief Obtient le temps écoulé depuis la dernière attaque du héros.
     *
     * @return Temps écoulé depuis la dernière attaque du héros.
     */
      qint64 itsAttackTimeElapsed();

      /**
     * @brief Invalide le timer d'attaque du héros.
     */
      void invalidateItsAttackTimer();

      /**
     * @brief Définit la direction du héros.
     *
     * @param direction La nouvelle direction du héros.
     */
      void setItsDirection(dir direction);

      /**
     * @brief Définit la santé du héros après avoir subi des dégâts.
     *
     * @param damage Les dégâts infligés au héros.
     */
      void setItsHealth(int damage);

      /**
     * @brief Définit l'état de blessure du héros.
     *
     * @param hurtState Le nouvel état de blessure du héros.
     */
      void setItsHurt(hurtState hurtState);

      /**
     * @brief Définit le badge du héros.
     *
     * @param amount La quantité de badges à définir.
     */
      void setItsHeroBadge(int amount);

      /**
     * @brief Utilise un consommable.
     */
      void useConsommable();

      /**
     * @brief Collecte un item (objet).
     *
     * @param item L'objet à collecter.
     */
      void collect(Items * item);

      /**
     * @brief Interagit avec l'environnement (par exemple, un marchand).
     */
      void interact();

      /**
     * @brief Achète des items auprès d'un marchand.
     */
      void buy();

      /**
     * @brief Vérifie si le héros est en train d'attaquer.
     *
     * @return true si le héros est en train d'attaquer, sinon false.
     */
      bool isAttacking();

      /**
     * @brief Vérifie si le héros est en train de tirer.
     *
     * @return true si le héros est en train de tirer, sinon false.
     */
      bool isShooting();

      /**
     * @brief Vérifie si le héros est en train de changer de salle.
     *
     * @return 0 si le héros ne change pas de salle, sinon le numéro de la salle.
     */
      int isChangingSalle();

      /**
     * @brief Récupère le projectile actuellement utilisé par le héros.
     *
     * @return Le rectangle représentant le projectile.
     */
      QRect * getItsProjo();

      /**
     * @brief Récupère la direction du projectile utilisé par le héros.
     *
     * @return La direction du projectile.
     */
      dir getItsProjoDir();

      /**
     * @brief Vérifie si le héros est proche d'un marchand.
     *
     * @return true si le héros est proche d'un marchand, sinon false.
     */
      bool isCloseToMerchant();

      /**
     * @brief Définit si le héros est proche d'un marchand.
     *
     * @param enable true pour indiquer que le héros est proche d'un marchand, sinon false.
     */
      void setItsCloseToMerchant(bool enable);

      /**
     * @brief Récupère l'arme de corps à corps équipée par le héros.
     *
     * @return L'arme de corps à corps équipée.
     */
      CaC * getItsCacWeapon();

      /**
     * @brief Récupère l'arme à distance équipée par le héros.
     *
     * @return L'arme à distance équipée.
     */
      Dist* getItsDistWeapon();

      /**
     * @brief Récupère la liste des armes à distance disponibles pour le héros.
     *
     * @return La liste des armes à distance.
     */
      std::vector<Dist *> getItsListOfDistWeapon();

      /**
     * @brief Récupère la liste des armes de corps à corps disponibles pour le héros.
     *
     * @return La liste des armes de corps à corps.
     */
      std::vector<CaC *>  getItsListOfCaCWeapons();

      /**
     * @brief Définit l'arme de corps à corps équipée par le héros.
     *
     * @param cacWeapon L'arme de corps à corps à équiper.
     */
      void setItsCaCWeaponEquipped(CaC* cacWeapon);

      /**
     * @brief Définit l'arme à distance équipée par le héros.
     *
     * @param distWeapon L'arme à distance à équiper.
     */
      void setItsDistWeaponEquipped(Dist* distWeapon);
};

#endif // HERO_H
