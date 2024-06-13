#ifndef BUFF_H
#define BUFF_H

#include "include.h"
#include "items.h"

/**
 * @class Buff
 * @brief Classe représentant un buff dans le jeu.
 *
 * La classe Buff hérite de la classe Items et ajoute des fonctionnalités spécifiques aux buffs,
 * telles que les effets qu'ils peuvent appliquer.
 */
class Buff : public Items
{
private:
    int itsEffect; /**< L'effet du buff. */
public:
    /**
     * @brief Constructeur pour créer un buff avec un effet spécifique et un item de base.
     *
     * @param anEffect L'effet du buff.
     * @param anItem L'objet item de base pour le buff.
     */
    Buff(int anEffect, Items anItem);

    /**
     * @brief Obtient l'effet du buff.
     *
     * @return L'effet du buff.
     */
    int getItsEffect();
};

#endif // BUFF_H
