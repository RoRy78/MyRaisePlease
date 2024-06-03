#include "gui.h"



GUI::GUI(GAME *aGame, QWidget *parent)
    :QWidget(parent), itsGame(aGame)
{
    // Set the fixed size of the GUI widget
    setFixedSize(itsGame->getItsWidth(), itsGame->getItsHeight());

    // Create and start the timer for updating the GUI
    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(10); // Update every 40 milliseconds. 25 times per second
}

void GUI::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    drawHero(&painter);
}

void GUI::keyPressEvent(QKeyEvent * event)
{
    if (event->key() == Qt::Key_Right && itsGame->getItsHero()->getItsAvatar().x()<=18*16*6-itsGame->getItsHero()->getItsAvatar().width())
    {
        itsGame->getItsHero()->moveRight(true);
        itsGame->getItsHero()->moveUp(false);
        itsGame->getItsHero()->moveDown(false);
    }
    if (event->key() == Qt::Key_Left && itsGame->getItsHero()->getItsAvatar().x()>=6*16*6)
    {
        itsGame->getItsHero()->moveLeft(true);
        itsGame->getItsHero()->moveUp(false);
        itsGame->getItsHero()->moveDown(false);
    }
    if (event->key() == Qt::Key_Up && itsGame->getItsHero()->getItsAvatar().y()>=2*16*6)
    {
        itsGame->getItsHero()->moveUp(true);
        itsGame->getItsHero()->moveLeft(false);
        itsGame->getItsHero()->moveRight(false);
    }
    if (event->key() == Qt::Key_Down && itsGame->getItsHero()->getItsAvatar().y()<=9*16*6-itsGame->getItsHero()->getItsAvatar().height())
    {
        itsGame->getItsHero()->moveDown(true);
        itsGame->getItsHero()->moveLeft(false);
        itsGame->getItsHero()->moveRight(false);
    }
}

void GUI::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Right)
    {
        itsGame->getItsHero()->moveRight(false);
    }
    if (event->key() == Qt::Key_Left)
    {
        itsGame->getItsHero()->moveLeft(false);
    }
    if (event->key() == Qt::Key_Up)
    {
        itsGame->getItsHero()->moveUp(false);
    }
    if (event->key() == Qt::Key_Down)
    {
        itsGame->getItsHero()->moveDown(false);
    }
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
