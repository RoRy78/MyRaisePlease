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

class GUI : public QWidget
{
    Q_OBJECT

private :
    GAME* itsGame; /**< Pointer to the game object. */
    QTimer* itsTimer; /**< Pointer to the timer for updating the GUI. */
    QTimer* animationTimer;

    bool keySpacePressed = false;

    Inventaire* inventoryMenu;
    Pause* pauseMenu;
    class Shop* shopMenu;
    Menu* homePage;

    bool accueilActive = true;    /**< Flag indicating whether the space key is pressed. */
public:
    GUI(GAME* aGame, QWidget *parent = nullptr);
    ~GUI();

protected :

    /**
     * @brief Overrides the paint event to draw the GUI components.
     *
     * @param event The paint event.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief Overrides the key press event to handle user input.
     *
     * @param event The key event.
     */
    void keyPressEvent(QKeyEvent * event) override;

    /**
     * @brief Overrides the key release event to handle user input.
     *
     * @param event The key event.
     */
    void keyReleaseEvent(QKeyEvent *event) override;

    /**
     * @brief Overrides the mouse release event to handle user input.
     *
     * @param event The mouse event.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void drawHero(QPainter* aPainter);

    void drawSalle(QPainter* aPainter);

    void drawObstacle(QPainter *aPainter, std::list<Obstacle *> * obstacles );

    void drawEnnemi(QPainter* aPainter, std::list<Ennemi*> *ennemis);
    void drawMarchand(QPainter* aPainter, Marchand * aMarchand);

    void drawMunition(QPainter* aPainter);

    void drawDoor(QPainter* aPainter);
    void drawStats(QPainter* aPainter, std::list<Ennemi*> *ennemis);

    void drawDeath(QPainter* aPainter);
    void drawCinematique(QPainter *aPainter);

    void drawAccueil(QPainter *aPainter);
    void drawFin(QPainter *aPainter);



public slots:
    void animate();

};

#endif // GUI_H
