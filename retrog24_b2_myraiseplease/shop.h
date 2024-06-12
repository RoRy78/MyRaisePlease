#ifndef SHOP_H
#define SHOP_H

#include <QWidget>
#include <QPushButton>
#include <QKeyEvent>
#include <QLabel>
#include <QFontDatabase>
#include "gui.h"

class GAME;

class Shop : public QWidget
{
    Q_OBJECT
public:
    Shop(GAME * aGame, QWidget *parent = nullptr);
    void update();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    GAME *itsGame;

    QPushButton *buy1;
    QPushButton *buy2;
    QPushButton *buy3;
    QPushButton *quitToMenuButton;
    QLabel *coinsLabel;

    QLabel *price1;
    QLabel *price2;
    QLabel *price3;
    QLabel *firstItem;
    QLabel *secondItem;
    QLabel *thirdItem;
    QLabel *bulleDeTexte;
    QLabel *title;
    QLabel *characterLabel;

    QVBoxLayout *mainLayout;
    QVBoxLayout *topLayout;
    QHBoxLayout *characterLayout;
    QGridLayout *gridLayout;
    QHBoxLayout *coinsLayout;
    QHBoxLayout *bottomLayout;

private slots:
    void buyFirstItem();
    void buySecondItem();
    void buyThirdItem();
    void quitToMenuClicked();
};

#endif // SHOP_H
