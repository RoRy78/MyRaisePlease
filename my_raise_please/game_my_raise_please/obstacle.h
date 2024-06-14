#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "include.h"

/**
 * @enum State
 * @brief Énumération des états possibles pour un obstacle.
 *
 * Les états possibles sont : FIXE, MOBILE, TRAVERSABLE, MARCHAND et DÉTECTION.
 */
enum State{
    FIXED,       /**< Obstacle fixe. */
    MOVEABLE,    /**< Obstacle mobile. */
    THROUGH,     /**< Obstacle traversable. */
    MERCHANT,    /**< Obstacle marchand. */
    DETECTION    /**< Obstacle de détection. */
};

/**
 * @class Obstacle
 * @brief Classe représentant un obstacle dans le jeu.
 *
 * Un obstacle est défini par un rectangle (avatar) et un état.
 */
class Obstacle
{
private:
    QRect itsAvatar; /**< Rectangle définissant l'avatar de l'obstacle. */
    State itsState;  /**< État de l'obstacle. */

public:
    /**
     * @brief Constructeur de la classe Obstacle.
     *
     * @param aState État initial de l'obstacle.
     * @param aX Position horizontale de l'obstacle.
     * @param aY Position verticale de l'obstacle.
     * @param aWidth Largeur de l'obstacle.
     * @param aHeight Hauteur de l'obstacle.
     */
        Obstacle(State aState, int aX, int aY, int aWidth, int aHeight);

        /**
     * @brief Getter pour récupérer le rectangle définissant l'avatar de l'obstacle.
     * @author Jules Lengronne
     * @return QRect Rectangle représentant l'avatar de l'obstacle.
     */
        QRect getRect();

        /**
     * @brief Getter pour récupérer l'état actuel de l'obstacle.
     * @author Awen Quillien
     * @return State État actuel de l'obstacle.
     */
        State getItsState();

        /**
     * @brief Déplace l'obstacle aux coordonnées spécifiées.
     * @author Arthur Promis
     * @param aX Nouvelle position horizontale de l'obstacle.
     * @param aY Nouvelle position verticale de l'obstacle.
     */
        void moveObstacle(int aX, int aY);
    };

#endif // OBSTACLE_H
