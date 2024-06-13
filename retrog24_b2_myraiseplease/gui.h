#ifndef GUI_H
#define GUI_H

#include "include.h"
#include "pause.h"
#include "menu.h"
#include "inventaire.h"
#include "game.h"
#include <shop.h>
#include "ennemi.h"

const string damage = "Dégats : ";

/**
 * @class GUI
 * @brief Interface graphique principale du jeu.
 *
 * Cette classe gère l'interface utilisateur et interagit avec la logique de jeu.
 */
class GUI : public QWidget
{
    Q_OBJECT

private:
    GAME* itsGame;               /**< Pointeur vers l'objet de jeu. */
    QTimer* itsTimer;            /**< Pointeur vers le timer pour mettre à jour l'interface graphique. */
    QTimer* animationTimer;      /**< Timer pour l'animation. */
    bool keySpacePressed = false;/**< Indique si la touche espace est enfoncée. */

    Inventaire* inventoryMenu;   /**< Menu de l'inventaire. */
    Pause* pauseMenu;            /**< Menu de pause. */
    class Shop* shopMenu;        /**< Menu du magasin. */
    bool accueilActive = true;   /**< Indicateur pour l'écran d'accueil actif. */
    QElapsedTimer * itsGameTime;   /**< Chronomètre de partie. */
    qint64 itsTotalGameTime = 0;     /**< Contient le temps de jeu, en excluant les pause. */
    bool itsGameState = true;           /**< Si la partie est fini ou non. */

public:
    /**
     * @brief Constructeur pour initialiser l'interface graphique avec un objetchg de jeu.
     *
     * @param aGame Objet GAME gérant la logique du jeu.
     * @param parent Widget parent optionnel.
     */
    GUI(GAME* aGame, QWidget *parent = nullptr);

    /**
     * @brief Destructeur pour nettoyer les ressources de l'interface graphique.
     */
    ~GUI();

protected:
    /**
     * @brief Redéfinition de l'événement de peinture pour dessiner les composants de l'interface.
     *
     * @param event L'événement de peinture.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief Redéfinition de l'événement de pression de touche pour gérer l'entrée utilisateur.
     *
     * @param event L'événement de touche.
     */
    void keyPressEvent(QKeyEvent * event) override;

    /**
     * @brief Redéfinition de l'événement de libération de touche pour gérer l'entrée utilisateur.
     *
     * @param event L'événement de touche.
     */
    void keyReleaseEvent(QKeyEvent *event) override;

    /**
     * @brief Redéfinition de l'événement de libération de souris pour gérer l'entrée utilisateur.
     *
     * @param event L'événement de souris.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    /**
     * @brief Dessine le héros sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawHero(QPainter* aPainter);

    /**
     * @brief Dessine la salle actuelle sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawSalle(QPainter* aPainter);

    /**
     * @brief Dessine les obstacles sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     * @param obstacles Liste des obstacles à dessiner.
     */
    void drawObstacle(QPainter *aPainter, std::list<Obstacle *> * obstacles );

    /**
     * @brief Dessine les ennemis sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     * @param ennemis Liste des ennemis à dessiner.
     */
    void drawEnnemi(QPainter* aPainter, std::list<Ennemi*> *ennemis);

    /**
     * @brief Dessine le marchand sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     * @param aMarchand Le marchand à dessiner.
     */
    void drawMarchand(QPainter* aPainter, Marchand * aMarchand);

    /**
     * @brief Dessine les munitions sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawMunition(QPainter* aPainter);

    /**
     * @brief Dessine les portes sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawDoor(QPainter* aPainter);

    /**
     * @brief Dessine les statistiques sur l'écran.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     * @param ennemis Liste des ennemis à partir desquels extraire les statistiques.
     */
    void drawStats(QPainter* aPainter, std::list<Ennemi*> *ennemis);

    /**
     * @brief Dessine l'écran de fin du jeu.
     *
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawDeath(QPainter* aPainter);

    /**
     * @brief Dessine la cinématique sur l'écran.
     * @author Esteban Guy
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawCinematique(QPainter *aPainter);

    /**
     * @brief Dessine l'écran d'accueil du jeu.
     * @author Esteban Guy
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawAccueil(QPainter *aPainter);

    /**
     * @brief Dessine l'écran de fin de jeu.
     * @author Esteban Guy
     * @param aPainter Le peintre utilisé pour dessiner.
     */
    void drawFin(QPainter *aPainter);

public slots:
    /**
     * @brief Slot pour l'animation de l'interface graphique.
     */
    void animate();
};

#endif // GUI_H
