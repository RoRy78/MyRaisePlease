#ifndef ETAGE_H
#define ETAGE_H

#include "include.h"
#include "salle.h"
#include "hero.h"
#include <list>

/**
 * @class etage
 * @brief Classe représentant un étage dans le jeu.
 *
 * Cette classe gère les informations relatives à un étage, telles que son nom,
 * son numéro, ses salles, ainsi que les couleurs des murs et du sol.
 */
class etage
{
    std::string itsName;                /**< Nom de l'étage. */
    int itsNumber;                      /**< Numéro de l'étage. */
    std::vector<Salle*>* itsSalles;     /**< Liste des salles de l'étage. */
    QColor itsWallColor;                /**< Couleur des murs de l'étage. */
    QColor itsGroundColor;              /**< Couleur du sol de l'étage. */

public:
    /**
     * @brief Constructeur pour créer un nouvel étage avec un nom et un numéro.
     * @author Awen Quillien
     * @param name Nom de l'étage.
     * @param number Numéro de l'étage.
     */
    etage(std::string name, int number);

    /**
     * @brief Obtient la liste des salles de l'étage.
     * @author Awen Quillien
     * @return Pointeur vers la liste des salles.
     */
    std::vector<Salle*>* getItsSalles();

    /**
     * @brief Obtient la couleur des murs de l'étage.
     * @author Awen Quillien
     * @return Couleur des murs.
     */
    QColor getItsWallColor();

    /**
     * @brief Obtient la couleur du sol de l'étage.
     * @author Awen Quillien
     * @return Couleur du sol.
     */
    QColor getItsGroundColor();

    /**
     * @brief Crée le premier étage du jeu.
     * @author Awen Quillien
     * Cette méthode est spécifique à la création du premier étage.
     */
    void createEtage1();

    /**
     * @brief Crée le deuxième étage du jeu.
     * @author Awen Quillien
     * Cette méthode est spécifique à la création du deuxième étage.
     */
    void createEtage2();

    /**
     * @brief Crée le troisième étage du jeu.
     * @author Awen Quillien
     * Cette méthode est spécifique à la création du troisième étage.
     */
    void createEtage3();
};

#endif // ETAGE_H
