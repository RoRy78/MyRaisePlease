#ifndef ARMES_H
#define ARMES_H

#include "include.h"
#include "items.h"

/**
 * @class Armes
 * @brief Classe représentant une arme dans le jeu.
 * @author Wilson Maillard
 * La classe Armes hérite de la classe Items et ajoute des fonctionnalités spécifiques aux armes,
 * telles que les dégâts qu'elles peuvent infliger.
 */
class Armes : public Items
{
protected:
    int itsDamage; /**< Les dégâts que l'arme peut infliger. */
public:
    /**
     * @brief Constructeur pour créer une arme avec un nom, un sprite, des dégâts et un type.
     * @author Wilson Maillard
     * @param aName Le nom de l'arme.
     * @param aSprite Le sprite représentant l'arme.
     * @param aDamage Les dégâts infligés par l'arme.
     * @param aType Le type de l'arme.
     */
    Armes(std::string aName, QRect aSprite, int aDamage, std::string aType);

    /**
     * @brief Constructeur pour créer une arme à partir des dégâts et d'un objet item.
     * @author Wilson Maillard
     * @param aDamage Les dégâts infligés par l'arme.
     * @param anItem L'objet item à partir duquel créer l'arme.
     */
    Armes(int aDamage, Items anItem);

    /**
     * @brief Obtient les dégâts infligés par l'arme.
     * @author Wilson Maillard
     * @return Les dégâts de l'arme.
     */
    int getItsDamage();
};

#endif // ARMES_H
