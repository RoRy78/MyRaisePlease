#ifndef MARCHAND_H
#define MARCHAND_H

#include "items.h"
#include "avatar.h"
#include "include.h"

/**
 * @class Marchand
 * @brief Classe représentant un marchand dans le jeu.
 * @author Jules Lengronne
 * Cette classe hérite de la classe Avatar et encapsule les attributs et méthodes spécifiques au marchand.
 */
class Marchand : public Avatar
{
private:
    std::string itsName;                        /**< Nom du marchand. */
    int itsEtage;                               /**< Étage où se trouve le marchand. */
    int itsSalle;                               /**< Salle où se trouve le marchand. */
    std::vector<std::pair<Items, int>> * itsSellings; /**< Liste des articles vendus par le marchand avec leur prix. */

public:
    /**
     * @brief Constructeur de la classe Marchand.
     * @author Jules Lengronne
     * @param aRect Rectangle définissant l'avatar du marchand.
     * @param aSpeed Vitesse du marchand.
     * @param aHealth Points de vie du marchand.
     */
    Marchand(QRect aRect, float aSpeed, int aHealth);

    /**
     * @brief Ajoute un article à la liste des articles vendus par le marchand avec un prix associé.
     * @author Jules Lengronne
     * @param anItem Article à vendre.
     * @param aPrice Prix de l'article.
     */
    void addASelling(Items anItem, int aPrice);

    /**
     * @brief Setter pour définir l'étage où se trouve le marchand.
     * @author Jules Lengronne
     * @param anEtage Numéro de l'étage.
     */
    void setItsEtage(int anEtage);

    /**
     * @brief Setter pour définir la salle où se trouve le marchand.
     * @author Jules Lengronne
     * @param aSalle Numéro de la salle.
     */
    void setItsSalle(int aSalle);

    /**
     * @brief Getter pour récupérer le numéro de l'étage où se trouve le marchand.
     * @author Jules Lengronne
     * @return int Numéro de l'étage.
     */
    int getItsEtage();

    /**
     * @brief Getter pour récupérer le numéro de la salle où se trouve le marchand.
     * @author Jules Lengronne
     * @return int Numéro de la salle.
     */
    int getItsSalle();
};

#endif // MARCHAND_H
