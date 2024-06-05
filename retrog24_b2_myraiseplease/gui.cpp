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
    if (event->key() == Qt::Key_D)
    {
        itsGame->getItsHero()->moveRight(true);
        itsGame->getItsHero()->moveUp(false);
        itsGame->getItsHero()->moveDown(false);
        itsGame->getItsHero()->setItsDirection(RIGHT);
    }
    if (event->key() == Qt::Key_Q)
    {
        itsGame->getItsHero()->moveLeft(true);
        itsGame->getItsHero()->moveUp(false);
        itsGame->getItsHero()->moveDown(false);
        itsGame->getItsHero()->setItsDirection(LEFT);
    }
    if (event->key() == Qt::Key_Z)
    {
        itsGame->getItsHero()->moveUp(true);
        itsGame->getItsHero()->moveLeft(false);
        itsGame->getItsHero()->moveRight(false);
        itsGame->getItsHero()->setItsDirection(UP);
    }
    if (event->key() == Qt::Key_S)
    {
        itsGame->getItsHero()->moveDown(true);
        itsGame->getItsHero()->moveLeft(false);
        itsGame->getItsHero()->moveRight(false);
        itsGame->getItsHero()->setItsDirection(DOWN);
    }
}

void GUI::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_D)
    {
        itsGame->getItsHero()->moveRight(false);
    }
    if (event->key() == Qt::Key_Q)
    {
        itsGame->getItsHero()->moveLeft(false);
    }
    if (event->key() == Qt::Key_Z)
    {
        itsGame->getItsHero()->moveUp(false);
    }
    if (event->key() == Qt::Key_S)
    {
        itsGame->getItsHero()->moveDown(false);
    }
}

void GUI::mouseReleaseEvent(QMouseEvent *event)
{
    QPainter paint(this);
    paint.setBrush(Qt::SolidPattern);

    if (event->button() == Qt::LeftButton)
    {
        paint.drawRect(QRect(itsGame->getItsHero()->getItsAvatar().x()+96, itsGame->getItsHero()->getItsAvatar().y(), 96, 96));
        itsGame->getItsHero()->melee_attack(itsGame->getItsEtages()->at(0)->getItsSalles()->front()->getItsEnnemis());
    }
}

void GUI::drawHero(QPainter *aPainter)
{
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
        if(itsGame->getItsHero()->isAttacking())
        {
            QRect attackRect(heroRect.x(), heroRect.y()+96, 96, 96);
            aPainter->setBrush(Qt::SolidPattern);
            aPainter->drawRect(attackRect);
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
        if(itsGame->getItsHero()->isAttacking())
        {
            QRect attackRect(heroRect.x(), heroRect.y()-96, 96, 96);
            aPainter->setBrush(Qt::SolidPattern);
            aPainter->drawRect(attackRect);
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
        if(itsGame->getItsHero()->isAttacking())
        {
            QRect attackRect(heroRect.x()+96, heroRect.y(), 96, 96);
            aPainter->setBrush(Qt::SolidPattern);
            aPainter->drawRect(attackRect);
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
        if(itsGame->getItsHero()->isAttacking())
        {
            QRect attackRect(heroRect.x()-96, heroRect.y(), 96, 96);
            aPainter->setBrush(Qt::SolidPattern);
            aPainter->drawRect(attackRect);
        }
    }
    else
    {
        if(!pixmap.load(":/images/heroFront.png")) exit(EXIT_FAILURE);
        aPainter->drawPixmap(heroRect, pixmap);
        if(itsGame->getItsHero()->isAttacking())
        {
            heroRect.adjust(heroRect.x(), heroRect.y()+96, 96, 96);
            aPainter->setBrush(Qt::SolidPattern);
            aPainter->drawRect(heroRect);
        }
    }
}

void GUI::drawSalle(QPainter *aPainter)
{
    QPixmap pixmap;
    if(!pixmap.load(":/images/salle1_étage1.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(4  *16*6,0,16*16*6,1056  ,pixmap);
}

void GUI::drawEnnemi(QPainter *aPainter, std::list<Ennemi *> *ennemis)
{

    for (Ennemi* ennemi : *ennemis)
    {
        QPixmap pixmap;
        if (!pixmap.load(":/images/ennemi1.png")) exit(EXIT_FAILURE);
        QRect ennemiRect = ennemi->getItsAvatar();
        aPainter->drawPixmap(ennemiRect, pixmap);

        if (ennemi->IsAttacking())
        {
            aPainter->setPen(QPen(Qt::green));
            switch (ennemi->getItsDirection())
            {
            case 0: aPainter->drawRect(ennemiRect.x(), ennemiRect.y() + 90, 50, 50); break;
            case 20: aPainter->drawRect(ennemiRect.x() - 90, ennemiRect.y(), 50, 50); break;
            case 40: aPainter->drawRect(ennemiRect.x(), ennemiRect.y() - 90, 50, 50); break;
            case 60: aPainter->drawRect(ennemiRect.x() + 90, ennemiRect.y(), 50, 50); break;
            default: break;
            }
        }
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
