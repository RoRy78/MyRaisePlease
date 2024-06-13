#ifndef CINEMATIQUE_H
#define CINEMATIQUE_H

#include "include.h"

/**
 * @class cinematique
 * @brief Classe représentant une cinématique dans le jeu.
 *
 * @author Awen Quillien
 * @author Jules Lengronne
 * La classe cinematique gère les dialogues et interactions cinématiques entre les personnages.
 */
class cinematique
{
private:
    bool itsBool; /**< État booléen pour gérer la cinématique. */
    std::vector<std::string> itsReplicas; /**< Liste des répliques de la cinématique. */
    std::string itsCharacter; /**< Nom du personnage actuel dans la cinématique. */
    int itsCurrentReplica; /**< Index de la réplique actuelle. */

public:
    /**
     * @brief Constructeur par défaut de la classe cinematique.
     * @author Awen Quillien
     * @author Jules Lengronne
     */
    cinematique();

    /**
     * @brief Définit le personnage actuel de la cinématique.
     * @author Awen Quillien
     * @author Jules Lengronne
     * @param character Nom du personnage.
     */
    void setCharacter(std::string character);

    /**
     * @brief Ajoute une réplique à la cinématique.
     * @author Awen Quillien
     * @author Jules Lengronne
     * @param replica Texte de la réplique.
     */
    void addReplica(std::string replica);

    /**
     * @brief Obtient l'état booléen de la cinématique.
     * @author Awen Quillien
     * @author Jules Lengronne
     * @return L'état booléen de la cinématique.
     */
    bool getItsBool();

    /**
     * @brief Obtient la réplique actuelle de la cinématique.
     * @author Awen Quillien
     * @author Jules Lengronne
     * @return La réplique actuelle.
     */
    std::string getItsReplica();

    /**
     * @brief Obtient le nom du personnage actuel de la cinématique.
     * @author Awen Quillien
     * @author Jules Lengronne
     * @return Le nom du personnage.
     */
    std::string getItsCharacter();

    /**
     * @brief Passe à la réplique suivante dans la cinématique.
     * @author Awen Quillien
     * @author Jules Lengronne
     */
    void nextReplica();
};

#endif // CINEMATIQUE_H
