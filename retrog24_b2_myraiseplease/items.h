#ifndef ITEMS_H
#define ITEMS_H

#include "include.h"

/**
 * @class Items
 * @brief Classe de base représentant un objet du jeu.
 *
 * Cette classe encapsule les attributs communs des objets du jeu.
 */
class Items
{
protected:
    std::string itsName;        /**< Nom de l'objet. */
    QRect itsSprite;            /**< Rectangle délimitant le sprite de l'objet. */
    std::string itsType;        /**< Type de l'objet. */
    int itsCapacity = 1;        /**< Capacité maximale de l'objet. */
    int itsQuantity = 1;        /**< Quantité actuelle de l'objet. */
    bool itsOnTheFloor = false; /**< Indique si l'objet est sur le sol. */
    QPixmap itsModel;           /**< Modèle graphique de l'objet. */

public:
    /**
     * @brief Constructeur par copie de la classe Items.
     * @author Wilson Maillard
     * @param anItem Objet à copier.
     */
    Items(const Items &anItem);

    /**
     * @brief Constructeur de la classe Items.
     * @author Wilson Maillard
     * @param aName Nom de l'objet.
     * @param aSprite Rectangle délimitant le sprite de l'objet.
     * @param aType Type de l'objet.
     */
    Items(std::string aName, QRect aSprite, std::string aType);

    /**
     * @brief Constructeur de la classe Items.
     * @author Wilson Maillard
     * @param aName Nom de l'objet.
     * @param aSprite Rectangle délimitant le sprite de l'objet.
     * @param aType Type de l'objet.
     * @param aCapacity Capacité maximale de l'objet.
     * @param aQuantity Quantité initiale de l'objet.
     * @param isOnTheFloor Indique si l'objet est sur le sol (par défaut false).
     */
    Items(std::string aName, QRect aSprite, std::string aType, int aCapacity, int aQuantity, bool isOnTheFloor = false);

    /**
     * @brief Getter pour récupérer le rectangle délimitant le sprite de l'objet.
     * @author Wilson Maillard
     * @return QRect Rectangle délimitant le sprite de l'objet.
     */
    QRect getItsQRect();

    /**
     * @brief Getter pour récupérer le nom de l'objet.
     * @author Wilson Maillard
     * @return std::string Nom de l'objet.
     */
    std::string getItsName();

    /**
     * @brief Getter pour récupérer le type de l'objet.
     * @author Wilson Maillard
     * @return std::string Type de l'objet.
     */
    std::string getItsType();

    /**
     * @brief Getter pour récupérer la quantité actuelle de l'objet.
     * @author Wilson Maillard
     * @return int Quantité actuelle de l'objet.
     */
    int getItsQuantity();

    /**
     * @brief Getter pour récupérer la capacité maximale de l'objet.
     * @author Wilson Maillard
     * @return int Capacité maximale de l'objet.
     */
    int getItsCapacity();

    /**
     * @brief Setter pour définir la quantité actuelle de l'objet.
     * @author Wilson Maillard
     * @param aQuantity Nouvelle quantité de l'objet.
     */
    void setItsQuantity(int aQuantity);

    /**
     * @brief Définit la position de l'objet.
     * @author Jules Lengronne
     * @param x Coordonnée en x.
     * @param y Coordonnée en y.
     */
    void setPosition(int x, int y);

    /**
     * @brief Indique si l'objet est sur le sol.
     * @author Wilson Maillard
     * @return true si l'objet est sur le sol, false sinon.
     */
    bool isOnTheFloor();

    /**
     * @brief Setter pour définir si l'objet est sur le sol.
     * @author Wilson Maillard
     * @param aState true pour indiquer que l'objet est sur le sol, false sinon.
     */
    void setItsOnTheFloor(bool aState);

    /**
     * @brief Getter pour récupérer le modèle graphique de l'objet.
     * @author Wilson Maillard
     * @return QPixmap Modèle graphique de l'objet.
     */
    QPixmap getItsModel();
};

#endif // ITEMS_H
