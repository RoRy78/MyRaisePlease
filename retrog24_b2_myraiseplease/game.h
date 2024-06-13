#ifndef GAME_H
#define GAME_H

#include "include.h"
#include "etage.h"
#include "hero.h"
#include "obstacle.h"

/**
 * @enum GameState
 * @brief Énumération représentant les différents états du jeu.
 */
enum GameState {
    Home,       /**< Écran d'accueil. */
    Playing,    /**< En jeu. */
    Paused,     /**< En pause. */
    Inventory,  /**< Inventaire ouvert. */
    Shopping,   /**< En train de magasiner. */
    gameOver    /**< Game over. */
};

/**
 * @class GAME
 * @brief Classe principale du jeu.
 *
 * Cette classe gère l'état global du jeu, y compris les étages, le héros, les obstacles, etc.
 */
class GAME : public QObject
{
    Q_OBJECT

private:
    int itsWidth;                           /**< Largeur de l'écran de jeu. */
    int itsHeight;                          /**< Hauteur de l'écran de jeu. */
    std::vector<etage*> * itsEtages;        /**< Liste des étages du jeu. */
    Hero * itsHero;                         /**< Pointeur vers le héros du jeu. */
    std::list<Obstacle *>* itsObstacles;    /**< Liste des obstacles dans le jeu. */
    QTimer* itsTimer;                       /**< Timer pour la boucle de jeu. */
    int itsCurrentEtage;                    /**< Indice de l'étage actuel dans la liste. */
    int itsCurrentSalle;                    /**< Indice de la salle actuelle dans l'étage. */
    GameState currentState;                 /**< État actuel du jeu. */
    //MusicManager *musicPlayer;            /**< Gestionnaire de musique pour le jeu. */

public:
    /**
     * @brief Constructeur pour initialiser le jeu.
     *
     * @param anObject Objet parent optionnel.
     */
    GAME(QObject* anObject = nullptr);

    /**
     * @brief Destructeur pour nettoyer les ressources du jeu.
     */
    ~GAME();

    /**
     * @brief Obtient la largeur de l'écran de jeu.
     *
     * @return La largeur de l'écran.
     */
    int getItsWidth() const;

    /**
     * @brief Obtient la hauteur de l'écran de jeu.
     *
     * @return La hauteur de l'écran.
     */
    int getItsHeight() const;

    /**
     * @brief Obtient l'indice de l'étage actuel.
     *
     * @return L'indice de l'étage.
     */
    int getItsCurrentEtage();

    /**
     * @brief Obtient l'indice de la salle actuelle.
     *
     * @return L'indice de la salle.
     */
    int getItsCurrentSalle();

    /**
     * @brief Obtient le pointeur vers le héros du jeu.
     *
     * @return Pointeur vers le héros.
     */
    Hero* getItsHero() const;

    /**
     * @brief Obtient la liste des étages du jeu.
     *
     * @return Pointeur vers la liste des étages.
     */
    std::vector<etage*> * getItsEtages() const;

    /**
     * @brief Obtient le timer utilisé pour la boucle de jeu.
     *
     * @return Pointeur vers le timer.
     */
    QTimer* getItsTimer() const;

    /**
     * @brief Affiche l'inventaire du joueur.
     */
    void showInventory();

    /**
     * @brief Met en pause le jeu.
     * @author Esteban Guy
     */
    void pauseGame();

    /**
     * @brief Reprend le jeu après une pause.
     * @author Esteban Guy
     */
    void resumeGame();

    /**
     * @brief Permet au joueur d'aller faire des achats.
     * @author Jules Lengronne
     */
    void goToShop();

    /**
     * @brief Ramène le joueur à l'écran d'accueil.
     * @author Esteban Guy
     */
    void goToHomePage();

    /**
     * @brief Démarre le jeu.
     * @author Esteban Guy
     */
    void startGame();

    /**
     * @brief Passe entre l'état de pause et l'état de jeu.
     * @author Esteban Guy
     */
    void togglePause();

    /**
     * @brief Obtient l'état actuel du menu du jeu.
     * @author Esteban Guy
     * @return L'état du menu.
     */
    GameState getItsMenu();

    /**
     * @brief Réinitialise le jeu à son état initial.
     * @author Esteban Guy
     */
    void resetGame();

private slots:
    /**
     * @brief Boucle principale de jeu exécutée par le timer.
     */
    void gameLoop();
};

#endif // GAME_H
