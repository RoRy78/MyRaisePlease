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
     * @brief Constructeur de la classe Salle.
     * @author Awen Quillien
     * @param number Numéro de la salle.
     * @param enemiesClear Indique si tous les ennemis ont été éliminés dans la salle.
     * @param cells Matrice représentant les types de cellules dans la salle.
     * @param doors Map des portes de la salle avec leurs états.
     */
    Salle(int number, bool enemiesClear, std::vector<std::vector<CellType>> cells, std::map<std::string,int> doors);

    /**
     * @brief Obtient l'état des ennemis dans la salle.
     * @author Awen Quillien
     * @return true si tous les ennemis ont été éliminés, sinon false.
     */
    bool getItsState();

    /**
     * @brief Obtient le numéro de la salle.
     * @author Awen Quillien
     * @return Numéro de la salle.
     */
    int getItsNumber();

    /**
     * @brief Obtient la liste des obstacles dans la salle.
     * @author Awen Quillien
     * @return Liste des obstacles.
     */
    std::list<Obstacle *> * getItsObstacles();

    /**
     * @brief Obtient la matrice des types de cellules dans la salle.
     * @author Awen Quillien
     * @return Matrice des types de cellules.
     */
    std::vector<std::vector<CellType>> getItsCells();

    /**
     * @brief Obtient la liste des items dans la salle.
     * @author Awen Quillien
     * @return Liste des items.
     */
    std::vector<Items *> * getItsItems();

    /**
     * @brief Obtient la map des portes dans la salle.
     * @author Awen Quillien
     * @return Map des portes avec leurs états.
     */
    std::map<std::string, int> getItsDoors();

    /**
     * @brief Met à jour l'état des ennemis dans la salle.
     * @author Awen Quillien
     */
    void updateEnnemies();

    /**
     * @brief Obtient la liste des ennemis dans la salle.
     * @author Awen Quillien
     * @return Liste des ennemis.
     */
    std::list<Ennemi*> * getItsEnnemis();

    /**
     * @brief Obtient le marchand présent dans la salle.
     * @author Jules Lengronne
     * @return Pointeur vers le marchand (peut être nullptr si aucun marchand dans la salle).
     */
    Marchand * getItsMarchand();

    /**
     * @brief Définit la cinématique associée à la salle.
     * @author Awen Quillien
     * @param cinematique Pointeur vers l'objet cinematique associé à la salle.
     */
    void setItsCinematique(cinematique* cinematique);

    /**
     * @brief Obtient la cinématique associée à la salle.
     * @author Awen Quillien
     * @return Pointeur vers l'objet cinematique (peut être nullptr si aucune cinématique associée).
     */
    cinematique* getItsCinematique();

    /**
     * @brief Définit la liste des ennemis présents dans la salle.
     * @author Awen Quillien
     * @param ennemis Liste des ennemis à définir.
     */
    void setItsEnnemis(std::list<Ennemi*>* ennemis);

    /**
     * @brief Définit le marchand présent dans la salle.
     * @author Jules Lengronne
     * @param itsMarchand Pointeur vers le marchand à définir.
     */
    void setItsMarchand(Marchand * itsMarchand);

    /**
     * @brief Ajoute un item dans itsItems.
     * @author Awen Quillien
     * @param anItem
     */
    void setAnItem(Items * anItem);
    };

#endif // SALLE_H
