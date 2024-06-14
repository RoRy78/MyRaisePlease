#ifndef DIST_H
#define DIST_H

#include "include.h"
#include "armes.h"
#include "munitions.h"

/**
 * @class Dist
 * @brief Classe représentant une arme à distance dans le jeu.
 * @author Esteban Guy
 * La classe Dist hérite de la classe Armes et ajoute des fonctionnalités spécifiques
 * aux armes à distance, telles que la vitesse et les munitions.
 */
class Dist : public Armes
{
private:
    float itsSpeed; /**< Vitesse de l'arme à distance. */
    Munitions * itsMunitions = nullptr; /**< Pointeur vers les munitions de l'arme à distance. */

public:
    /**
     * @brief Constructeur pour créer une arme à distance avec un nom, un sprite, une vitesse, des dégâts et un type.
     * @author Esteban Guy
     * @param aName Le nom de l'arme.
     * @param aSprite Le sprite représentant l'arme.
     * @param aSpeed La vitesse de l'arme.
     * @param aDamage Les dégâts infligés par l'arme.
     * @param aType Le type de l'arme (par défaut "DistWeapon").
     */
    Dist(std::string aName, QRect aSprite, float aSpeed, int aDamage, std::string aType = "DistWeapon");

    /**
     * @brief Destructeur de la classe Dist.
     * @author Esteban Guy
     * Libère la mémoire allouée pour les munitions de l'arme à distance.
     */
    ~Dist();

    /**
     * @brief Obtient la vitesse de l'arme à distance.
     * @author Esteban Guy
     * @return La vitesse de l'arme à distance.
     */
    float getItsSpeed();

    /**
     * @brief Obtient un pointeur vers les munitions de l'arme à distance.
     * @author Esteban Guy
     * @return Pointeur vers les munitions.
     */
    Munitions * getItsAmmo();

    /**
     * @brief Définit les munitions de l'arme à distance.
     * @author Esteban Guy
     * @param aAmmo Pointeur vers les munitions à définir.
     */
    void setItsAmmo(Munitions * aAmmo);
};

#endif // DIST_H
