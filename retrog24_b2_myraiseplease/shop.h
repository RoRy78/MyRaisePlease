#ifndef SHOP_H
#define SHOP_H

#include <QWidget>
#include <QPushButton>
#include <QKeyEvent>
#include "gui.h"

class GAME;

class Shop : public QWidget
{
    //Q_OBJECT
public:
    Shop(QWidget *parent = nullptr, GAME * aGame = nullptr);
    bool getQuit();


signals:
    //void resumeGameSignal();
private slots:
    void buyFirstItem();
    void buySecondItem();
    void buyThirdItem();
    void quitToMenuClicked();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    QPushButton *buy1;
    QPushButton *buy2;
    QPushButton *buy3;
    QPushButton *quitToMenuButton;
    bool quit = true;
    GAME *itsGame;
};

#endif // SHOP_H

