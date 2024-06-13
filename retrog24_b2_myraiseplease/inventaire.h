#ifndef INVENTAIRE_H
#define INVENTAIRE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QKeyEvent>
#include "include.h"
#include "gui.h"

class GAME;

/**
 * @class Inventaire
 * @brief Classe représentant l'interface graphique de l'inventaire du joueur.
 *
 * Cette classe hérite de QWidget et gère l'affichage et l'interaction avec l'inventaire du joueur.
 */
class Inventaire : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Constructeur de la classe Inventaire.
     * @author Esteban Guy
     * @param aGame Pointeur vers l'objet GAME principal.
     * @param parent Widget parent de l'inventaire (par défaut nullptr).
     */
    Inventaire(GAME * aGame, QWidget *parent = nullptr);

    /**
     * @brief Méthode pour récupérer l'état de fermeture de l'inventaire.
     * @author Esteban Guy
     * @return true si l'inventaire est fermé, false sinon.
     */
    bool getQuit();

    /**
     * @brief Récupère le label représentant l'arme à distance dans l'inventaire.
     * @author Esteban Guy
     * @return Pointeur vers le QLabel de l'arme à distance.
     */
    QLabel* getDistArme();

    /**
     * @brief Récupère le label représentant les dégâts à distance dans l'inventaire.
     * @author Esteban Guy
     * @return Pointeur vers le QLabel des dégâts à distance.
     */
    QLabel* getDegDist();

    /**
     * @brief Récupère le label représentant les dégâts au corps à corps dans l'inventaire.
     * @author Esteban Guy
     * @return Pointeur vers le QLabel des dégâts au corps à corps.
     */
    QLabel* getDegCac();

signals:
         // void resumeGameSignal(); // Exemple de signal commenté

private slots:
    /**
     * @brief Slot pour changer l'arme de corps à corps vers le haut.
     * @author Esteban Guy
     */
    void changeCacUp();

    /**
     * @brief Slot pour changer l'arme de corps à corps vers le bas.
     * @author Esteban Guy
     */
    void changeCacDown();

    /**
     * @brief Slot pour changer l'arme à distance vers le haut.
     * @author Esteban Guy
     */
    void changeDistUp();

    /**
     * @brief Slot pour changer l'arme à distance vers le bas.
     * @author Esteban Guy
     */
    void changeDistDown();

protected:
    /**
     * @brief Surcharge de la méthode pour gérer les événements de pression de touche.
     * @author Esteban Guy
     * @param event L'événement de pression de touche.
     */
    void keyPressEvent(QKeyEvent *event) override;

private:
    QLabel * Titre;             /**< Label pour le titre de l'inventaire. */
    QLabel * cacArme;           /**< Label pour l'arme de corps à corps dans l'inventaire. */
    QLabel * distArme;          /**< Label pour l'arme à distance dans l'inventaire. */
    QLabel * degDist;           /**< Label pour les dégâts à distance dans l'inventaire. */
    QLabel * degCac;            /**< Label pour les dégâts au corps à corps dans l'inventaire. */
    QPushButton *CacUp;         /**< Bouton pour changer l'arme de corps à corps vers le haut. */
    QPushButton *CacDown;       /**< Bouton pour changer l'arme de corps à corps vers le bas. */
    QPushButton *DistUp;        /**< Bouton pour changer l'arme à distance vers le haut. */
    QPushButton *DistDown;      /**< Bouton pour changer l'arme à distance vers le bas. */
    bool quit = true;           /**< Flag indiquant si l'inventaire est fermé. */
    GAME *itsGame;              /**< Pointeur vers l'objet GAME principal. */
};

#endif // INVENTAIRE_H
