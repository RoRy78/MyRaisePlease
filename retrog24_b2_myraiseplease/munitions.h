#ifndef MUNITIONS_H
#define MUNITIONS_H

#include "include.h"
#include "items.h"

/**
 * @class Munitions
 * @brief Classe représentant les munitions dans le jeu.
 *
 * Cette classe hérite de la classe Items et encapsule les attributs spécifiques aux munitions.
 */
class Munitions : public Items
{
private:
    int itsDamage;   /**< Dommage infligé par les munitions. */

public:
    /**
     * @brief Constructeur de la classe Munitions.
     * @author Wilson Maillard
     * @param aDamage Dommage infligé par les munitions.
     * @param anItem Objet de base auquel les munitions sont associées.
     */
    Munitions(int aDamage, Items anItem);
};

#endif // MUNITIONS_H
