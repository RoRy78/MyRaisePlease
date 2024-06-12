#ifndef INVENTAIRE_H
#define INVENTAIRE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QKeyEvent>
#include "include.h"
#include "gui.h"

class GAME;

class Inventaire : public QWidget
{
public:
    Inventaire( GAME * aGame, QWidget *parent = nullptr);
    bool getQuit();
    QLabel* getDistArme();
    QLabel* getDegDist();
    QLabel* getDegCac();


signals:
         //void resumeGameSignal();
private slots:
    void changeCacUp();
    void changeCacDown();
    void changeDistUp();
    void changeDistDown();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    QLabel * Titre;
    QLabel * cacArme;
    QLabel * distArme;
    QLabel * degDist;
    QLabel * degCac;
    QPushButton *CacUp;
    QPushButton *CacDown;
    QPushButton *DistUp;
    QPushButton *DistDown;
    bool quit = true;
    GAME *itsGame;

};

#endif // INVENTAIRE_H
