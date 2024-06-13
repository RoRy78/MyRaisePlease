#ifndef SALLE_H
#define SALLE_H

#include "marchand.h"
#include "dist_ennemi.h"
#include "boss.h"
#include "include.h"
#include "cinematique.h"
#include "obstacle.h"
#include "cac_ennemi.h"

/**
 * @author Awen Quillien
 * @brief Enumération des types de cellules dans une salle.
 */
enum CellType {
    NONE,       /**< Aucun type spécifié. */
    BOOKSHELF,  /**< Bibliothèque. */
    TABLE,      /**< Table. */
    PLANT,      /**< Plante. */
    CHAIR,      /**< Chaise. */
    FURNITURE,  /**< Meuble. */
    SOFA,       /**< Canapé. */
    FOUNTAIN,   /**< Fontaine. */
    STAIRS      /**< Escaliers. */
};

/**
 * @class Salle
 * @brief Classe représentant une salle dans le jeu.
 *
 * Une salle contient des obstacles, des ennemis, des items, des cellules avec des types spécifiques, des portes,
 * et peut éventuellement inclure une cinématique et un marchand.
 */
class Salle
{
private:
    int itsNumber;                           /**< Numéro de la salle. */
    bool itsEnemiesClear = false;             /**< Indique si tous les ennemis ont été éliminés dans la salle. */
    std::list<Obstacle *> * itsObstacles;    /**< Liste des obstacles dans la salle. */
    std::vector<Items *> * itsItems;         /**< Liste des items présents dans la salle. */
    std::vector<std::vector<CellType>> itsCells; /**< Matrice représentant les cellules de la salle avec des types spécifiques. */
    std::list<Ennemi*> * itsEnnemis;         /**< Liste des ennemis présents dans la salle. */
    Marchand * itsMarchand = nullptr;        /**< Pointeur vers le marchand présent dans la salle (peut être nul). */
    std::map<std::string, int> itsDoors;     /**< Map des portes de la salle avec leurs états. */
    cinematique* itsCinematique = nullptr;  /**< Pointeur vers la cinématique associée à la salle (peut être nul). */

public:
    /**
     * @author Awen Quillien
     * @brief Constructeur de la classe Salle.
     *
     * @param number Numéro de la salle.
     * @param enemiesClear Indique si tous les ennemis ont été éliminés dans la salle.
     * @param cells Matrice représentant les types de cellules dans la salle.
     * @param doors Map des portes de la salle avec leurs états.
     */
    Salle(int number, bool enemiesClear, std::vector<std::vector<CellType>> cells, std::map<std::string,int> doors);

    /**
     * @author Awen Quillien
     * @brief Obtient l'état des ennemis dans la salle.
     *
     * @return true si tous les ennemis ont été éliminés, sinon false.
     */
    bool getItsState();

    /**
     * @author Awen Quillien
     * @brief Obtient le numéro de la salle.
     *
     * @return Numéro de la salle.
     */
    int getItsNumber();

    /**
     * @author Awen Quillien
     * @brief Obtient la liste des obstacles dans la salle.
     *
     * @return Liste des obstacles.
     */
    std::list<Obstacle *> * getItsObstacles();

    /**
     * @author Awen Quillien
     * @brief Obtient la matrice des types de cellules dans la salle.
     *
     * @return Matrice des types de cellules.
     */
    std::vector<std::vector<CellType>> getItsCells();

    /**
     * @brief Obtient la liste des items dans la salle.
     *
     * @return Liste des items.
     */
    std::vector<Items *> * getItsItems();

    /**
     * @author Awen Quillien
     * @brief Obtient la map des portes dans la salle.
     *
     * @return Map des portes avec leurs états.
     */
    std::map<std::string, int> getItsDoors();

    /**
     * @brief Met à jour l'état des ennemis dans la salle, itsEnemiesClear est mis a true si tous les ennemis sont mort.
     */
    void updateEnnemies();

    /**
     * @brief Obtient la liste des ennemis dans la salle.
     *
     * @return Liste des ennemis.
     */
    std::list<Ennemi*> * getItsEnnemis();

    /**
     * @brief Obtient le marchand présent dans la salle.
     *
     * @return Pointeur vers le marchand (peut être nullptr si aucun marchand dans la salle).
     */
    Marchand * getItsMarchand();

    /**
     * @author Awen Quillien
     * @author Jules Lengronne
     * @brief Définit la cinématique associée à la salle.
     *
     * @param cinematique Pointeur vers l'objet cinematique associé à la salle.
     */
    void setItsCinematique(cinematique* cinematique);

    /**
     * @author Awen Quillien
     * @author Jules Lengronne
     * @brief Obtient la cinématique associée à la salle.
     *
     * @return Pointeur vers l'objet cinematique (peut être nullptr si aucune cinématique associée).
     */
    cinematique* getItsCinematique();

    /**
     * @brief Définit la liste des ennemis présents dans la salle.
     *
     * @param ennemis Liste des ennemis à définir.
     */
    void setItsEnnemis(std::list<Ennemi*>* ennemis);

    /**
     * @brief Définit le marchand présent dans la salle.
     *
     * @param itsMarchand Pointeur vers le marchand à définir.
     */
    void setItsMarchand(Marchand * itsMarchand);

    /**
     * @brief Rajoute un item dans itsItems.
     * @author Awen Quillien
     * @param anItem Pointeur vers l'item a rajouter a la liste d'item de la salle.
     */
    void setAnItem(Items * anItem);
};

#endif // SALLE_H
