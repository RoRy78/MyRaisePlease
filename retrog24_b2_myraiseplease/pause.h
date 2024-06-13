#ifndef PAUSE_H
#define PAUSE_H

#include "include.h"


/**
 * @class Pause
 * @brief Classe représentant le menu de pause dans le jeu.
 *
 * Ce menu permet de mettre en pause le jeu et offre plusieurs options comme reprendre le jeu, sauvegarder,
 * accéder aux options ou quitter vers le menu principal.
 */
class Pause : public QWidget
{

public:
    /**
     * @brief Constructeur de la classe Pause.
     * @author Esteban Guy
     * @param parent Widget parent (par défaut nullptr).
     */
    Pause(QWidget *parent = nullptr);


    /**
     * @brief Obtient l'état de quitter du menu de pause.
     * @author Esteban Guy
     * @return true si le menu de pause est en cours de fermeture, sinon false.
     */
    bool getQuit();


signals:
    /**
     * @brief Signal émis lorsqu'on souhaite reprendre le jeu depuis le menu de pause.
     * @author Esteban Guy
     */
    void resumeGameSignal();
private slots:
    /**
     * @brief Slot pour gérer le clic sur le bouton "Reprendre".
     * @author Esteban Guy
     */
    void resumeClicked();

    /**
     * @brief Slot pour gérer le clic sur le bouton "Sauvegarder".
     * @author Esteban Guy
     */
    void saveClicked();

    /**
     * @brief Slot pour gérer le clic sur le bouton "Options".
     * @author Esteban Guy
     */
    void optionsClicked();

    /**
     * @brief Slot pour gérer le clic sur le bouton "Quitter vers le menu".
     * @author Esteban Guy
     */
    void quitToMenuClicked();

protected:
    /**
     * @brief Gestionnaire d'événements pour les pressions de touche.
     * @author Esteban Guy
     * @param event Événement de touche pressée.
     */
    void keyPressEvent(QKeyEvent *event) override;

private:
    QPushButton *resumeButton;       /**< Bouton pour reprendre le jeu. */
    QPushButton *saveButton;         /**< Bouton pour sauvegarder la partie. */
    QPushButton *optionsButton;      /**< Bouton pour accéder aux options. */
    QPushButton *quitToMenuButton;   /**< Bouton pour quitter vers le menu principal. */
    bool quit = true;                /**< Indicateur pour fermer le menu de pause. */
};

#endif // PAUSE_H

