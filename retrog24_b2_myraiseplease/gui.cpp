#include "gui.h"

GUI::GUI(GAME *aGame, QWidget *parent)
    :QWidget(parent), itsGame(aGame)
{
    // Set the fixed size of the GUI widget
    setFixedSize(itsGame->getItsWidth(), itsGame->getItsHeight());


    // Create and start the timer for updating the GUI
    itsTimer = new QTimer(this);
    animationTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    connect(animationTimer, SIGNAL(timeout()), this, SLOT(animate()));
    itsTimer->start(10); // Update every 40 milliseconds. 25 times per second
    animationTimer->start(200);
}

void GUI::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    for(etage* anEtage : *itsGame->getItsEtages())
    {
        for(Salle* aSalle: *anEtage->getItsSalles())
        {
            for(Ennemi * anEnnemi: *aSalle->getItsEnnemis() )
            {
                drawEnnemi(&painter, aSalle->getItsEnnemis());
            }
        }
    }
    drawSalle(&painter);
    drawHero(&painter);

    for(etage* anEtage : * itsGame->getItsEtages())
    {
        for(Salle* aSalle: *anEtage->getItsSalles())
        {
            drawEnnemi(&painter, aSalle->getItsEnnemis());
        }
    }
}

void GUI::keyPressEvent(QKeyEvent * event)
{
    if (event->key() == Qt::Key_Right)
    {
        itsGame->getItsHero()->moveRight(true);
        itsGame->getItsHero()->moveUp(false);
        itsGame->getItsHero()->moveDown(false);
        itsGame->getItsHero()->setItsDirection(RIGHT);
    }
    if (event->key() == Qt::Key_Left)
    {
        itsGame->getItsHero()->moveLeft(true);
        itsGame->getItsHero()->moveUp(false);
        itsGame->getItsHero()->moveDown(false);
        itsGame->getItsHero()->setItsDirection(LEFT);
    }
    if (event->key() == Qt::Key_Up)
    {
        itsGame->getItsHero()->moveUp(true);
        itsGame->getItsHero()->moveLeft(false);
        itsGame->getItsHero()->moveRight(false);
        itsGame->getItsHero()->setItsDirection(UP);
    }
    if (event->key() == Qt::Key_Down)
    {
        itsGame->getItsHero()->moveDown(true);
        itsGame->getItsHero()->moveLeft(false);
        itsGame->getItsHero()->moveRight(false);
        itsGame->getItsHero()->setItsDirection(DOWN);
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
    //aPainter->setPen(Qt::blue);
    //aPainter->setBrush(Qt::SolidPattern);

    QPixmap pixmap;
    QRect heroRect = itsGame->getItsHero()->getItsAvatar();
    if (itsGame->getItsHero()->getItsDirection()==DOWN)
    {
        if(itsGame->getItsHero()->getItsAnimation()==POS1)
        {
            if(!pixmap.load(":/images/heroFrontVariant1.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==POS2)
        {
            if(!pixmap.load(":/images/heroFrontVariant2.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==IDLE)
        {
            if(!pixmap.load(":/images/heroFront.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
    }
    else if (itsGame->getItsHero()->getItsDirection()==UP)
    {
        if(itsGame->getItsHero()->getItsAnimation()==POS1)
        {
            if(!pixmap.load(":/images/heroBackVariant1.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==POS2)
        {
            if(!pixmap.load(":/images/heroBackVariant2.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==IDLE)
        {
            if(!pixmap.load(":/images/heroBack.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
    }
    else if (itsGame->getItsHero()->getItsDirection()==RIGHT)
    {
        if(itsGame->getItsHero()->getItsAnimation()==POS1)
        {
            if(!pixmap.load(":/images/heroRight.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==POS2)
        {
            if(!pixmap.load(":/images/heroRightVariant.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==IDLE)
        {
            if(!pixmap.load(":/images/heroRight.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
    }
    else if (itsGame->getItsHero()->getItsDirection()==LEFT)
    {
        if(itsGame->getItsHero()->getItsAnimation()==POS1)
        {
            if(!pixmap.load(":/images/heroLeft.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==POS2)
        {
            if(!pixmap.load(":/images/heroLeftVariant.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
        else if(itsGame->getItsHero()->getItsAnimation()==IDLE)
        {
            if(!pixmap.load(":/images/heroLeft.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(heroRect, pixmap);
        }
    }
    else
    {
        if(!pixmap.load(":/images/heroFront.png")) exit(EXIT_FAILURE);
        aPainter->drawPixmap(heroRect, pixmap);
    }
}

void GUI::drawSalle(QPainter *aPainter)
{
    QPixmap pixmap;
    if(!pixmap.load(":/images/salle1_étage1.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(0,0,1900,1056,pixmap);
}

void GUI::drawEnnemi(QPainter *aPainter, std::list<Ennemi *> *ennemis)
{

    for (Ennemi* ennemi : *ennemis)
    {
        aPainter->setPen(Qt::red);
        aPainter->setBrush(Qt::SolidPattern);

        QRect heroRect = ennemi->getItsAvatar();
        aPainter->drawRect(heroRect);

    }
}



void GUI::drawMarchand(QPainter *aPainter)
{

}

void GUI::drawMunition(QPainter *aPainter)
{

}

void GUI::animate()
{
    if (itsGame->getItsHero()->getItsXSpeed()+itsGame->getItsHero()->getItsYSpeed()!=0)
    {
        if (itsGame->getItsHero()->getItsAnimation()==POS2)
            itsGame->getItsHero()->setItsAnimation(POS1);
        else
            itsGame->getItsHero()->setItsAnimation(POS2);
    }
    else
        itsGame->getItsHero()->setItsAnimation(IDLE);
}




GUI::~GUI() {}
