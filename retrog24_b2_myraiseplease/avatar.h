#ifndef AVATAR_H
#define AVATAR_H

#include "include.h"

/**
 * @enum dir
 * @brief Enumération représentant les directions possibles.
 */
enum dir {
    RIGHT, /**< Direction droite. */
    DOWN,  /**< Direction bas. */
    LEFT,  /**< Direction gauche. */
    UP     /**< Direction haut. */

};

/**
 * @class Avatar
 * @brief Classe représentant un avatar dans le jeu.
 *
 * La classe Avatar gère les attributs et comportements de base d'un avatar,
 * tels que sa position, sa vitesse et sa santé.
 */
class Avatar
{
protected:
    QRect itsAvatar; /**< Rectangle représentant la position et la taille de l'avatar. */
    float itsSpeed;  /**< Vitesse de déplacement de l'avatar. */
    int itsHealth;   /**< Points de santé de l'avatar. */
public:
    /**
     * @brief Constructeur pour créer un avatar avec une position, une vitesse et des points de santé.
     *
     * @param aAvatar Rectangle représentant la position et la taille de l'avatar.
     * @param aSpeed Vitesse de déplacement de l'avatar.
     * @param aHealth Points de santé de l'avatar.
     */
    Avatar(QRect aAvatar, float aSpeed, int aHealth);

    /**
     * @brief Obtient le rectangle représentant la position et la taille de l'avatar.
     *
     * @return Le rectangle de l'avatar.
     */
    QRect getItsAvatar();

    /**
     * @brief Obtient les points de santé de l'avatar.
     *
     * @return Les points de santé de l'avatar.
     */
    int getItsHealth();

    /**
     * @brief Inflige des dégâts à l'avatar.
     *
     * @param aDamage La quantité de dégâts à infliger.
     */
    void getHurt(int aDamage);

    /**
     * @brief Définit la vitesse de l'avatar avec un multiplicateur.
     *
     * @param aMultiplier Le multiplicateur pour la vitesse de l'avatar.
     */
    void setItsSpeed(int aMultiplier);
};

#endif // AVATAR_H
