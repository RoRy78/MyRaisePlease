#ifndef CAC_H
#define CAC_H

#include "include.h"
#include "armes.h"

/**
 * @class CaC
 * @brief Classe représentant une arme de corps à corps dans le jeu.
 * @author Wilson Maillard
 * La classe CaC hérite de la classe Armes et ajoute des fonctionnalités spécifiques
 * aux armes de corps à corps, telles que la portée de l'arme.
 */
class CaC : public Armes
{
private:
    int itsRange; /**< Portée de l'arme de corps à corps. */
public:
    /**
     * @brief Constructeur pour créer une arme de corps à corps avec un nom, un sprite, une portée et des dégâts.
     * @author Wilson Maillard
     * @param aName Le nom de l'arme.
     * @param aSprite Le sprite représentant l'arme.
     * @param aRange La portée de l'arme.
     * @param aDamage Les dégâts infligés par l'arme.
     * @param aType Le type de l'arme (par défaut "CaCWeapon").
     */
    CaC(std::string aName, QRect aSprite, int aRange, int aDamage, std::string aType = "CaCWeapon");

    /**
     * @brief Obtient la portée de l'arme de corps à corps.
     * @author Wilson Maillard
     * @return La portée de l'arme.
     */
    int getItsRange();
};

#endif // CAC_H
