#ifndef SHOP_H
#define SHOP_H

#include <QWidget>
#include <QPushButton>
#include <QKeyEvent>
#include <QLabel>
#include <QFontDatabase>
#include "gui.h"

class GAME;

/**
 * @brief Classe représentant l'interface graphique de la boutique dans le jeu.
 */
class Shop : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Constructeur de la classe Shop.
     * @author Jules Lengronne
     * @param aGame Pointeur vers l'objet GAME, gérant la logique du jeu.
     * @param parent Widget parent (par défaut nullptr).
     */
    Shop(GAME * aGame, QWidget *parent = nullptr);

    /**
     * @brief Met à jour l'affichage de la boutique.
     * @author Jules Lengronne
     */
    void update();

protected:
    /**
     * @brief Surcharge de la méthode pour gérer les événements de pression des touches.
     * @author Jules Lengronne
     * @param event Événement de pression d'une touche.
     */
    void keyPressEvent(QKeyEvent *event) override;

private:
    GAME *itsGame;          /**< Pointeur vers l'objet GAME, gérant la logique du jeu. */

    QPushButton *buy1;      /**< Bouton pour acheter le premier article. */
    QPushButton *buy2;      /**< Bouton pour acheter le deuxième article. */
    QPushButton *buy3;      /**< Bouton pour acheter le troisième article. */
    QPushButton *quitToMenuButton;  /**< Bouton pour quitter vers le menu principal. */
    QLabel *coinsLabel;     /**< Étiquette pour afficher le nombre de pièces. */

    QLabel *price1;         /**< Étiquette pour afficher le prix du premier article. */
    QLabel *price2;         /**< Étiquette pour afficher le prix du deuxième article. */
    QLabel *price3;         /**< Étiquette pour afficher le prix du troisième article. */
    QLabel *firstItem;      /**< Étiquette pour afficher la description du premier article. */
    QLabel *secondItem;     /**< Étiquette pour afficher la description du deuxième article. */
    QLabel *thirdItem;      /**< Étiquette pour afficher la description du troisième article. */
    QLabel *bulleDeTexte;   /**< Étiquette pour afficher un texte d'information. */
    QLabel *title;          /**< Étiquette pour afficher le titre de la boutique. */
    QLabel *characterLabel; /**< Étiquette pour afficher le personnage associé à la boutique. */

    QVBoxLayout *mainLayout;        /**< Layout principal de la boutique. */
    QVBoxLayout *topLayout;         /**< Layout pour les éléments en haut de la boutique. */
    QHBoxLayout *characterLayout;   /**< Layout pour afficher le personnage. */
    QGridLayout *gridLayout;        /**< Layout pour organiser les articles à acheter. */
    QHBoxLayout *coinsLayout;       /**< Layout pour afficher le nombre de pièces. */
    QHBoxLayout *bottomLayout;      /**< Layout pour les éléments en bas de la boutique. */

private slots:
    /**
     * @brief Slot appelé lors de l'achat du premier article.
     * @author Jules Lengronne
     */
    void buyFirstItem();

    /**
     * @brief Slot appelé lors de l'achat du deuxième article.
     * @author Jules Lengronne
     */
    void buySecondItem();

    /**
     * @brief Slot appelé lors de l'achat du troisième article.
     * @author Jules Lengronne
     */
    void buyThirdItem();

    /**
     * @brief Slot appelé lors du clic sur le bouton pour quitter vers le menu principal.
     * @author Jules Lengronne
     */
    void quitToMenuClicked();
};

#endif // SHOP_H
