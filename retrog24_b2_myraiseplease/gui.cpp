#include "gui.h"



GUI::GUI(GAME *aGame, QWidget *parent)
    :QWidget(parent), itsGame(aGame)
{
    // Set the fixed size of the GUI widget
    setFixedSize(300, 400);

    // Create and start the timer for updating the GUI
    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(40); // Update every 40 milliseconds. 25 times per second
}

void GUI::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    drawHero(&painter);
}

void GUI::keyPressEvent(QKeyEvent * event)
{

}

void GUI::keyReleaseEvent(QKeyEvent *event)
{


}

void GUI::drawHero(QPainter *aPainter)
{
    aPainter->setPen(Qt::blue);
    aPainter->setBrush(Qt::SolidPattern);

    QRect heroRect = itsGame->getItsHero()->getItsAvatar();
    aPainter->drawRect(heroRect);

}

void GUI::drawSalle(QPainter *aPainter)
{

}

void GUI::drawEnnemi(QPainter *aPainter)
{

}

void GUI::drawMarchand(QPainter *aPainter)
{

}

void GUI::drawMunition(QPainter *aPainter)
{

}




GUI::~GUI() {}
