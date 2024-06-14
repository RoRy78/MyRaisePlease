#ifndef CONSOMMABLE_H
#define CONSOMMABLE_H

#include "include.h"
#include "items.h"

/**
 * @class Consommable
 * @brief Classe représentant un objet consommable dans le jeu.
 * @author Wilson Maillard
 * La classe Consommable hérite de la classe Items et ajoute des fonctionnalités spécifiques
 * aux objets consommables, telles que les effets qu'ils peuvent appliquer.
 */
class Consommable : public Items
{
private:
    int itsEffect; /**< L'effet du consommable. */

public:
    /**
     * @brief Constructeur pour créer un consommable avec un effet spécifique et un item de base.
     * @author Wilson Maillard
     * @param anEffect L'effet du consommable.
     * @param anItem L'objet item de base pour le consommable.
     */
    Consommable(int anEffect, Items anItem);

    /**
     * @brief Obtient l'effet du consommable.
     * @author Wilson Maillard
     * @return L'effet du consommable.
     */
    int getItsEffect();
};

#endif // CONSOMMABLE_H
