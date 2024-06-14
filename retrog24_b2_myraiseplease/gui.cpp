 #include "gui.h"

const int TILE = 96;

GUI::GUI(GAME *aGame, QWidget *parent)
    :QWidget(parent), itsGame(aGame)
{
    // Set the fixed size of the GUI widget
    setFixedSize(itsGame->getItsWidth(), itsGame->getItsHeight());
    setWindowTitle("My Raise Please !");
    setWindowIcon(QIcon("Logo.png"));

    // Create and start the timer for updating the GUI
    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(10); // Update every 10 milliseconds.

    // Create and start the timer for updating the animation of the hero
    animationTimer = new QTimer(this);
    connect(animationTimer, SIGNAL(timeout()), this, SLOT(animate()));

    animationTimer->start(200); // Update every 200 milliseconds.

    musicPlayer = new MusicManager();
    musicPlayer->addMusicTitle(QUrl("qrc:/playlist/Succession_Theme(8-bit).wav"));
    musicPlayer->addMusicTitle(QUrl("qrc:/playlist/Succession_ Strings 808 Beat Loop.wav"));
    std::vector<QUrl> titles = musicPlayer->getMusicTitles();
    musicPlayer->playBackgroundMusic(titles[1]);

    inventoryMenu = new Inventaire(itsGame);
    qDebug()<<"ratio de l'inventaire";
    pauseMenu = new Pause(itsGameTime);
    qDebug()<<"ratio de menu pause";

    shopMenu = new Shop(itsGame);
    qDebug()<<"ratio de menu shop";

    itsGameTime = new QElapsedTimer;
    qDebug()<<"ratio de timer";

}

GUI::~GUI()
{
    delete itsGameTime;
}

void GUI::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    Salle * aSalle = itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle());
    if (accueilActive) {
        drawAccueil(&painter);
        return;
    }    
    drawSalle(&painter);
    drawMarchand(&painter, aSalle->getItsMarchand());
    drawHero(&painter);

    drawObstacle(&painter, itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle())->getItsObstacles());

    drawEnnemi(&painter, aSalle->getItsEnnemis());
    
    drawStats(&painter, aSalle->getItsEnnemis());
    drawCinematique(&painter);
    // death event
    if(itsGame->getItsHero()->getItsHealth() <= 0)
    {
        if (itsGameState)
        {
            itsTotalGameTime+=itsGameTime->elapsed();
            itsGameTime->invalidate();
            itsGameState = false;
        }
        drawDeath(&painter);
    }

    for(Ennemi* anEnnemi: *aSalle->getItsEnnemis())
    {
        if(anEnnemi->getItsID() == 102 && anEnnemi->getItsHealth() <= 0)
        {
            if (itsGameState)
            {
                itsTotalGameTime+=itsGameTime->elapsed();
                itsGameTime->invalidate();
                itsGameState = false;
            }
            drawFin(&painter);
        }
    }
}

void GUI::keyPressEvent(QKeyEvent * event)
{

    if (accueilActive && event->key() == Qt::Key_Return) {
        std::vector<QUrl> titles = musicPlayer->getMusicTitles();
        musicPlayer->changeMusic(titles[0]);
        accueilActive = false;
        itsGameTime->start();
        update();
        return;
    }

    if (itsGame->getItsHero()->getItsHealth() <= 0  && event->key() == Qt::Key_Return) {
        itsGameState = true;
        itsGameTime->start();
        itsGame->resetGame();
        return;
    }
    else {
        Salle * aSalle = itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle());

        if (event->key() == Qt::Key_P)
        {
            if(itsGame->getItsMenu() == Playing)
            {
                itsTotalGameTime+=itsGameTime->elapsed();
                itsGameTime->invalidate();
                qDebug() << itsGame->getItsHero()->getItsScore() << itsTotalGameTime/1000/60 << itsTotalGameTime;
                itsGame->pauseGame();
                pauseMenu->show();
                itsGame->getItsHero()->moveRight(false);
                itsGame->getItsHero()->moveUp(false);
                itsGame->getItsHero()->moveDown(false);
                itsGame->getItsHero()->moveLeft(false);
            }
            else if(itsGame->getItsMenu() == Paused)
            {
                itsGameTime->start();
                qDebug() << "RATIO";
                pauseMenu->close();
                itsGame->resumeGame();
            }
        }
        if(event->key() == Qt::Key_M)
        {
            if(itsGame->getItsMenu() == Playing and itsGame->getItsHero()->isCloseToMerchant())
            {
                itsGame->pauseGame();
                shopMenu->show();
                itsGame->getItsHero()->moveRight(false);
                itsGame->getItsHero()->moveUp(false);
                itsGame->getItsHero()->moveDown(false);
                itsGame->getItsHero()->moveLeft(false);
            }
            else if(itsGame->getItsMenu() == Shopping)
            {
                shopMenu->close();
                itsGame->resumeGame();
            }
        }
        if(event->key() == Qt::Key_I)
        {
            if(itsGame->getItsMenu() == Playing)
            {
                itsGame->showInventory();
                inventoryMenu->showFullScreen();
                itsGame->pauseGame();
                if(itsGame->getItsHero()->getItsDistWeapon() != nullptr)
                {
                    inventoryMenu->getDegDist()->setText(QString::fromStdString(damage+to_string(itsGame->getItsHero()->getItsDistWeapon()->getItsDamage())));
                    inventoryMenu->getDistArme()->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel().scaled(200, 200, Qt::KeepAspectRatio));
                }
                inventoryMenu->show();
                itsGame->getItsHero()->moveRight(false);
                itsGame->getItsHero()->moveUp(false);
                itsGame->getItsHero()->moveDown(false);
                itsGame->getItsHero()->moveLeft(false);
            }
            else if(itsGame->getItsMenu() == Paused)
            {
                inventoryMenu->close();
                itsGame->resumeGame();
            }
        }
        if ((aSalle->getItsCinematique() != nullptr and !(aSalle->getItsCinematique()->getItsBool())) or aSalle->getItsCinematique() == nullptr)
        {

            if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right)
            {
                itsGame->getItsHero()->moveRight(true);
                itsGame->getItsHero()->moveUp(false);
                itsGame->getItsHero()->moveDown(false);
                itsGame->getItsHero()->setItsDirection(RIGHT);
            }
            if (event->key() == Qt::Key_Q || event->key() == Qt::Key_Left)
            {
                itsGame->getItsHero()->moveLeft(true);
                itsGame->getItsHero()->moveUp(false);
                itsGame->getItsHero()->moveDown(false);
                itsGame->getItsHero()->setItsDirection(LEFT);
            }
            if (event->key() == Qt::Key_Z || event->key() == Qt::Key_Up)
            {
                itsGame->getItsHero()->moveUp(true);
                itsGame->getItsHero()->moveLeft(false);
                itsGame->getItsHero()->moveRight(false);
                itsGame->getItsHero()->setItsDirection(UP);
            }
            if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down)
            {
                itsGame->getItsHero()->moveDown(true);
                itsGame->getItsHero()->moveLeft(false);
                itsGame->getItsHero()->moveRight(false);
                itsGame->getItsHero()->setItsDirection(DOWN);
            }
            if (event->key() == Qt::Key_E)
            {
                itsGame->getItsHero()->useConsommable();
            }
        }
        if (event->key() == Qt::Key_Space)
        {
            if (aSalle->getItsCinematique() != nullptr)
            {
                aSalle->getItsCinematique()->nextReplica();
            }
        }
    }
}

void GUI::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right)
    {
        itsGame->getItsHero()->moveRight(false);
    }
    if (event->key() == Qt::Key_Q || event->key() == Qt::Key_Left)
    {
        itsGame->getItsHero()->moveLeft(false);
    }
    if (event->key() == Qt::Key_Z || event->key() == Qt::Key_Up)
    {
        itsGame->getItsHero()->moveUp(false);
    }
    if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down)
    {
        itsGame->getItsHero()->moveDown(false);
    }
}

void GUI::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        itsGame->getItsHero()->melee_attack(itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle())->getItsEnnemis());
    }

    if (event->button() == Qt::RightButton)
    {
        itsGame->getItsHero()->distance_attack();
    }
}

void GUI::drawHero(QPainter *aPainter)
{
    QPixmap pixmap;
    QTransform TRotate;

    QTransform TMirror;
    TMirror.scale(1, -1);

    QRect heroRect = itsGame->getItsHero()->getItsAvatar();

    const QString images[4][3] = {
        {":/images/heroFront.png", ":/images/heroFrontVariant1.png", ":/images/heroFrontVariant2.png"},
        {":/images/heroBack.png", ":/images/heroBackVariant1.png", ":/images/heroBackVariant2.png"},
        {":/images/heroLeft.png", ":/images/heroLeft.png", ":/images/heroLeftVariant.png"},
        {":/images/heroRight.png", ":/images/heroRight.png", ":/images/heroRightVariant.png"}
    };

    int directionIndex = 0;
    switch (itsGame->getItsHero()->getItsDirection()) {
        case UP: directionIndex = 1; break;
        case LEFT: directionIndex = 2; break;
        case RIGHT: directionIndex = 3; break;
        case DOWN:
        default: directionIndex = 0; break;
    }

    int animationIndex = 0;
    switch (itsGame->getItsHero()->getItsAnimation()) {
        case POS1: animationIndex = 1; break;
        case POS2: animationIndex = 2; break;
        case IDLE:
        default: animationIndex = 0; break;
    }

    if (!pixmap.load(images[directionIndex][animationIndex]))
    {
        exit(EXIT_FAILURE);
        cout << "Erreur de chargement de l'image" << endl;
    }

    if(!(itsGame->getItsHero()->isHurt()==SAFE))
    {
        if(itsGame->getItsHero()->isHurt()==HURTING)
        {
            itsGame->getItsHero()->startItsTimer();
            itsGame->getItsHero()->setItsHurt(HURT);
        }
        else if (itsGame->getItsHero()->isHurt()==HURT)
        {
            if (itsGame->getItsHero()->itsTimeElapsed() > 500)
            {
                itsGame->getItsHero()->setItsHurt(SAFE);
                itsGame->getItsHero()->getItsTimer().invalidate();
            }

            // filtering the image
            QImage image = pixmap.toImage();
            QPainter imagePainter(&image);
            QColor redFilter(255, 0, 0, 75);
            imagePainter.setCompositionMode(QPainter::CompositionMode_SourceAtop);
            imagePainter.fillRect(image.rect(), redFilter);
            imagePainter.end();
            pixmap = QPixmap::fromImage(image);
        }

    }

    if (itsGame->getItsHero()->itsAttackTimeElapsed() > 200 && itsGame->getItsHero()->isAttacking())
    {
        itsGame->getItsHero()->setItsAttacking(false);
    }

   // drawing the image
    aPainter->drawPixmap(heroRect, pixmap);



    if(itsGame->getItsHero()->isAttacking())
    {
        std::vector<QRect> vect;
        vect.push_back(QRect(itsGame->getItsHero()->getItsAvatar().x()+80, itsGame->getItsHero()->getItsAvatar().y()-8, TILE, TILE));
        vect.push_back(QRect(itsGame->getItsHero()->getItsAvatar().x()-8, itsGame->getItsHero()->getItsAvatar().y()+80, TILE, TILE));
        vect.push_back(QRect(itsGame->getItsHero()->getItsAvatar().x()-TILE, itsGame->getItsHero()->getItsAvatar().y()-8, TILE, TILE));
        vect.push_back(QRect(itsGame->getItsHero()->getItsAvatar().x()-8, itsGame->getItsHero()->getItsAvatar().y()-TILE, TILE, TILE));

        QRect attackRect = vect.at(itsGame->getItsHero()->getItsDirection());

        TRotate.rotate(itsGame->getItsHero()->getItsDirection()*90);
        QPixmap rotated = itsGame->getItsHero()->getItsCacWeapon()->getItsModel().transformed(TRotate);
        if (itsGame->getItsHero()->getItsDirection() == LEFT)
            aPainter->drawPixmap(attackRect, rotated.transformed(TMirror));
        else
            aPainter->drawPixmap(attackRect, rotated);
    }

    if (itsGame->getItsHero()->isShooting())
    {
        TRotate.rotate(itsGame->getItsHero()->getItsProjoDir()*90);
        QPixmap rotated = itsGame->getItsHero()->getItsDistWeapon()->getItsAmmo()->getItsModel().transformed(TRotate);
        aPainter->drawPixmap(*itsGame->getItsHero()->getItsProjo(), rotated);
    }
}

void GUI::drawSalle(QPainter *aPainter)
{
    QPixmap pixmap;

    aPainter->setBrush(QBrush(itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsWallColor()));
    aPainter->drawRect(4*TILE,0,16*TILE,11*TILE);

    aPainter->setBrush(QBrush(itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsGroundColor()));
    aPainter->drawRect(6*TILE,2*TILE,12*TILE,7*TILE);
    if(!pixmap.load(":/images/SallePreset.png")) exit(EXIT_FAILURE);
    aPainter->drawPixmap(0,0,20*16*6,1056  ,pixmap);
    for(int i=0; i<12; ++i)
    {
        for(int j=0; j<7; ++j)
        {
            CellType myCell;
            myCell=itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle())->getItsCells().at(i).at(j);

            if (myCell == PLANT)
            {
                if(!pixmap.load(":/images/plant.png")) exit(EXIT_FAILURE);
                aPainter->drawPixmap((6+i)*TILE,(2+j)*TILE, TILE, TILE,pixmap);
            }
            if (myCell == TABLE)
            {
                if(!pixmap.load(":/images/table.png")) exit(EXIT_FAILURE);
                aPainter->drawPixmap((6+i)*TILE,(2+j)*TILE, TILE, TILE,pixmap);
            }
            if (myCell == CHAIR)
            {
                if(!pixmap.load(":/images/chair.png")) exit(EXIT_FAILURE);
                aPainter->drawPixmap((6+i)*TILE,(2+j)*TILE, TILE, TILE,pixmap);
            }
            if (myCell == FURNITURE)
            {
                if(!pixmap.load(":/images/furniture.png")) exit(EXIT_FAILURE);
                aPainter->drawPixmap((6+i)*TILE,(2+j)*TILE, TILE, TILE,pixmap);
            }
            if (myCell == SOFA)
            {
                if(!pixmap.load(":/images/sofa.png")) exit(EXIT_FAILURE);
                aPainter->drawPixmap((6+i)*TILE,(2+j)*TILE, TILE, TILE,pixmap);
            }
            if (myCell == STAIRS)
            {
                if(!pixmap.load(":/images/stairs.png")) exit(EXIT_FAILURE);
                aPainter->drawPixmap((6+i)*TILE,(2+j)*TILE, TILE, TILE,pixmap);
            }
            if (myCell == FOUNTAIN)
            {
                if(!pixmap.load(":/images/fontaine.png")) exit(EXIT_FAILURE);
                aPainter->drawPixmap((6+i)*TILE,(2+j)*TILE, TILE, TILE,pixmap);
            }
        }
    }
    drawDoor(aPainter);
    for (auto item : *itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle())->getItsItems()) {
        if (item->isOnTheFloor())
        {
            aPainter->drawPixmap(item->getItsQRect(), item->getItsModel());
        }
    }
}

void GUI::drawObstacle(QPainter *aPainter, std::list<Obstacle *> * obstacles )
{
    for (Obstacle* obstacle : *obstacles)
    {
        QPixmap pixmap;
        if (obstacle->getItsState()==MOVEABLE)
        {
            if(!pixmap.load(":/images/bookshelf.png")) exit(EXIT_FAILURE);
             aPainter->drawPixmap(obstacle->getRect(), pixmap);
        }
    }
}

void GUI::drawEnnemi(QPainter *aPainter, std::list<Ennemi *> *ennemis)
{
    for (Ennemi* ennemi : *ennemis)
    {
        if(ennemi->getItsEtat() == ALIVE)
        {
            QPixmap pixmap;
            QRect ennemiRect = ennemi->getItsAvatar();

            switch(ennemi->getItsID())
            {
            case 0:
                if (!pixmap.load(":/images/ennemi1.png")) exit(EXIT_FAILURE);
                break;
            case 1:
                if (!pixmap.load(":/images/employe1.png")) exit(EXIT_FAILURE);
                break;
            case 2:
                if (!pixmap.load(":/images/employe1ereclasse.png")) exit(EXIT_FAILURE);
                break;
            case 3:
                if (!pixmap.load(":/images/chefProjet.png")) exit(EXIT_FAILURE);
                break;
            case 100:
                if (!pixmap.load(":/images/patrick.png")) exit(EXIT_FAILURE);
                break;
            case 101:
                if (!pixmap.load(":/images/cyprien.png")) exit(EXIT_FAILURE);
                break;
            case 102:
                if (!pixmap.load(":/images/BOSS.png")) exit(EXIT_FAILURE);
                break;
            default:
                break;
            }

            if(!(ennemi->isHurt() == E_SAFE))
            {
                // ennemi just attacked
                if(ennemi->isHurt() == E_HURTING)
                {
                    ennemi->startItsHurtTimer();
                    ennemi->setItsHurt(E_HURT);
                }
                // ennemi waiting 1 second to stop the animation
                else if (ennemi->isHurt() == E_HURT)
                {
                    if (ennemi->itsTimeHurtElapsed() > 500)
                    {
                        ennemi->setItsHurt(E_SAFE);
                    }

                    // filtering the image
                    QImage image = pixmap.toImage();
                    QPainter imagePainter(&image);
                    QColor redFilter(255, 0, 0, 75);
                    imagePainter.setCompositionMode(QPainter::CompositionMode_SourceAtop);
                    imagePainter.fillRect(image.rect(), redFilter);
                    imagePainter.end();
                    pixmap = QPixmap::fromImage(image);
                }
            }

            aPainter->drawPixmap(ennemiRect, pixmap);

            if (ennemi->isShooting())
            {
                aPainter->setBrush(Qt::SolidPattern);
                aPainter->drawRect(*ennemi->getItsProjo());
            }
        }
    }
}



void GUI::drawMarchand(QPainter *aPainter, Marchand * aMarchand)
{
    if (itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle())->getItsMarchand() != nullptr)
    {
        QPixmap pixmap;
        if (!pixmap.load(":/images/marchand.png")) exit(EXIT_FAILURE);
        QRect marchandQRect = aMarchand->getItsAvatar();
        aPainter->drawPixmap(marchandQRect, pixmap);
    }
}

void GUI::drawDoor(QPainter *aPainter)
{
    QPixmap pixmap;
    std::map<std::string, int> portes = itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle())->getItsDoors();
    bool state = !itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle())->getItsState();
    if (portes["North"]!=-1)
    {
        if (state)
        {
            if(!pixmap.load(":/images/Portes/DoorCloseUp.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(11.5*TILE,1*TILE, TILE, TILE,pixmap);
        }
        else
        {
            if(!pixmap.load(":/images/Portes/DoorOpenUp.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(11.5*TILE,1*TILE, TILE, TILE,pixmap);
        }
    }
    if (portes["East"]!=-1)
    {
        if (state)
        {
            if(!pixmap.load(":/images/Portes/DoorCloseRight.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(18*TILE,5*TILE, TILE, TILE,pixmap);
        }
        else
        {
            if(!pixmap.load(":/images/Portes/DoorOpenRight.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(18*TILE,5*TILE, TILE, TILE,pixmap);
        }
    }
    if (portes["South"]!=-1)
    {
        if (state)
        {
            if(!pixmap.load(":/images/Portes/DoorCloseDown.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(11.5*TILE,9*TILE, TILE, TILE,pixmap);
        }
        else
        {
            if(!pixmap.load(":/images/Portes/DoorOpenDown.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(11.5*TILE,9*TILE, TILE, TILE,pixmap);
        }
    }
    if (portes["West"]!=-1)
    {
        if (state)
        {
            if(!pixmap.load(":/images/Portes/DoorCloseLeft.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(5*TILE,5*TILE, TILE, TILE,pixmap);
        }
        else
        {
            if(!pixmap.load(":/images/Portes/DoorOpenLeft.png")) exit(EXIT_FAILURE);
            aPainter->drawPixmap(5*TILE,5*TILE, TILE, TILE,pixmap);
        }
    }
}

void GUI::drawStats(QPainter *aPainter, std::list<Ennemi *> *ennemis)
{
    QPixmap coeurDroitePX;
    QPixmap coeurGauchePX;
    QPixmap coeurDroiteFiltre;
    QPixmap coeurGaucheFiltre;

    int fontId = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
    if (fontId == -1)
    {
        qDebug() << "Erreur de chargement de la police";
    }
    QString family = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont gameFont(family, 46, QFont::Bold);

    aPainter->setFont(gameFont);

    aPainter->setPen(QPen(Qt::white, 2));

    if (!coeurDroitePX.load(":/images/coeur-droite.png")) exit(EXIT_FAILURE);
    if (!coeurGauchePX.load(":/images/coeur-gauche.png")) exit(EXIT_FAILURE);

    QImage coeurDroite = coeurDroitePX.toImage();
    QImage coeurGauche = coeurGauchePX.toImage();

    QPainter coeurGauchePainter(&coeurDroite);
    QPainter coeurDroitePainter(&coeurGauche);

    QColor grayFilter(Qt::gray);

    coeurGauchePainter.setCompositionMode(QPainter::CompositionMode_SourceAtop);
    coeurDroitePainter.setCompositionMode(QPainter::CompositionMode_SourceAtop);

    coeurGauchePainter.fillRect(coeurGauche.rect(), grayFilter);
    coeurDroitePainter.fillRect(coeurDroite.rect(), grayFilter);

    coeurGauchePainter.end();
    coeurDroitePainter.end();

    coeurDroiteFiltre = QPixmap::fromImage(coeurDroite);
    coeurGaucheFiltre = QPixmap::fromImage(coeurGauche);

    int MaxHealth = itsGame->getItsHero()->getItsMaxHealth();
    for (int i=0; i<MaxHealth; ++i)
    {
        if (!(i%2))
        {
            aPainter->drawPixmap(QRect(((i/2*10+3)%60)*6, ((i/12)*10+3)*6, 8*6, 8*6), coeurGaucheFiltre);
        }

        else
        {
            aPainter->drawPixmap(QRect(((i/2*10+3)%60)*6, ((i/12)*10+3)*6, 8*6, 8*6), coeurDroiteFiltre);
        }
    }

    int Health = itsGame->getItsHero()->getItsHealth();
    for (int i=0; i<Health; ++i)
    {
        if (!(i%2))
        {
            aPainter->drawPixmap(QRect(((i/2*10+3)%60)*6, ((i/12)*10+3)*6, 8*6, 8*6), coeurGauchePX);
        }

        else
        {
            aPainter->drawPixmap(QRect(((i/2*10+3)%60)*6, ((i/12)*10+3)*6, 8*6, 8*6), coeurDroitePX);
        }
    }

    std::string ItsCurrentEtage = to_string(itsGame->getItsCurrentEtage()+1);
    QRect rect4(50, 0, 450, 545);
    aPainter->drawText(rect4, Qt::AlignCenter, tr(ItsCurrentEtage.c_str()));

    std::string ItsCurrentSalle = to_string(itsGame->getItsCurrentSalle()+1);
    QRect rect5(50, 0, 450, 620);
    aPainter->drawText(rect5, Qt::AlignCenter, tr(ItsCurrentSalle.c_str()));

    QRect rect6(50, 0, 300, 1350);
    if (itsGame->getItsHero()->getItsConsoEquipped() != nullptr)
    {
        std::string ItsNumberHeal = to_string(itsGame->getItsHero()->getItsConsoEquipped()->getItsQuantity());
        aPainter->drawText(rect6, Qt::AlignCenter, tr(ItsNumberHeal.c_str()));
    }
    else
    {
        aPainter->drawText(rect6, Qt::AlignCenter, tr("0"));
    }

    std::string itsHeroBadge = to_string(itsGame->getItsHero()->getItsHeroBadge());
    QRect rectBadge(100, 0, 250, 1000);
    aPainter->drawText(rectBadge, Qt::AlignCenter, tr(itsHeroBadge.c_str()));

    QPixmap distPixmap;
    QPixmap CaCPixmap;
    string lienCac;
    string lienDist;
    if(itsGame->getItsHero()->getItsDistWeapon() != nullptr)
    {
        lienDist = ":/images/"+itsGame->getItsHero()->getItsDistWeapon()->getItsName()+".png";
        if(!distPixmap.load(QString::fromStdString(lienDist))) exit(EXIT_FAILURE);
    }
    else
    {
        lienDist = "";
    }
    if(itsGame->getItsHero()->getItsCacWeapon() != nullptr)
    {
        lienCac = ":/images/"+itsGame->getItsHero()->getItsCacWeapon()->getItsName()+".png";
        if(!CaCPixmap.load(QString::fromStdString(lienCac))) exit(EXIT_FAILURE);
    }
    else
    {
        lienCac = ":/images/poing.png";
        if(!CaCPixmap.load(QString::fromStdString(lienCac))) exit(EXIT_FAILURE);
    }

    aPainter->drawPixmap(QRect(50,910,100,100), CaCPixmap);
    aPainter->drawPixmap(QRect(240,910,100,100), distPixmap);

   QRect rect7(50, 0, 550, 1970);
    if(itsGame->getItsHero()->getItsDistWeapon() != nullptr)
   {
       if (itsGame->getItsHero()->getItsDistWeapon()->getItsAmmo() != nullptr)
       {
           aPainter->setPen(QPen(Qt::gray, 2));
           std::string ItsNumberAmmo = to_string(itsGame->getItsHero()->getItsDistWeapon()->getItsAmmo()->getItsQuantity());
           aPainter->drawText(rect7, Qt::AlignCenter, tr(ItsNumberAmmo.c_str()));
       }
       else
       {
           aPainter->drawText(rect7, Qt::AlignCenter, tr("0"));
       }
   }

   shopMenu->update();

}



void GUI::drawDeath(QPainter *aPainter)
{
    aPainter->setPen(QPen(Qt::white));
    aPainter->setBrush(QBrush(Qt::black));
    aPainter->drawRect(-5,-5,2500,2500);

    QRect rect5(50, 0, itsGame->getItsWidth()/2, itsGame->getItsHeight());
    QRect rect4(50, 0, itsGame->getItsWidth()/2 + 200, itsGame->getItsHeight() + 200);
    QRect rect6(50, 0, itsGame->getItsWidth()/2 + 400, itsGame->getItsHeight() + 400);
    aPainter->drawText(rect5, Qt::AlignCenter, tr("Vous êtes mort..."));
    aPainter->drawText(rect4, Qt::AlignCenter, tr("Appuyez sur Entrée pour relancer le jeu"));

    string score = "SCORE : "+to_string(itsGame->getItsHero()->getItsScore()*(300/(itsTotalGameTime/1000)+1));
    aPainter->drawText(rect6, Qt::AlignCenter, QString::fromStdString(score));

}

void GUI::drawCinematique(QPainter *aPainter)
{
    Salle* currentSalle = itsGame->getItsEtages()->at(itsGame->getItsCurrentEtage())->getItsSalles()->at(itsGame->getItsCurrentSalle());
    if (currentSalle->getItsCinematique() != nullptr and currentSalle->getItsCinematique()->getItsBool())
    {
        QPixmap pixmap;
        if(!pixmap.load(":/images/speech.png")) exit(EXIT_FAILURE);
        aPainter->drawPixmap(7*96,6*96,10*96,2*96,pixmap);
        if (currentSalle->getItsCinematique()->getItsCharacter()=="patrick")
        {
            if(!pixmap.load(":/images/patrick.png")) exit(EXIT_FAILURE);
        }
        else if (currentSalle->getItsCinematique()->getItsCharacter()=="cyprien")
        {
            if(!pixmap.load(":/images/cyprien.png")) exit(EXIT_FAILURE);
        }
        else if (currentSalle->getItsCinematique()->getItsCharacter()=="BOSS")
        {
            if(!pixmap.load(":/images/BOSS.png")) exit(EXIT_FAILURE);
        }
        aPainter->drawPixmap(7.3*96,6.5*96,1*96,1*96,pixmap);

        QRect rect(8*96,6*96,9*96,2*96);
        int fontId = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
        QString family = QFontDatabase::applicationFontFamilies(fontId).at(0);
        QFont gameFont(family, 24);
        aPainter->setFont(gameFont);
        aPainter->setPen(QPen(Qt::white, 2));


        aPainter->drawText(rect, Qt::AlignCenter, currentSalle->getItsCinematique()->getItsReplica().c_str());

    }
}

void GUI::drawAccueil(QPainter *aPainter)
{
    QPixmap pixmap;
    if (!pixmap.load(":/images/Logo.png")) {
        exit(EXIT_FAILURE);
    }

    QRect back(0, 0, width(), height());
    aPainter->setPen(QPen(Qt::black));
    aPainter->setBrush(QBrush(Qt::black));

    aPainter->drawRect(back);
    aPainter->drawPixmap(450, 0, height(), height(), pixmap);

    int fontId = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont gameFont(family, 90);
    aPainter->setFont(gameFont);
    aPainter->setPen(Qt::white);


    QRect instructionRect(0, 850, width(), 100);
    aPainter->drawText(instructionRect, Qt::AlignCenter, "Appuyez sur Entrée pour commencer");
}

void GUI::drawFin(QPainter *aPainter)
{
    QRect back(0, 0, width(), height());
    aPainter->setPen(QPen(Qt::black));
    aPainter->setBrush(QBrush(Qt::black));

    aPainter->drawRect(back);

    int fontId = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(fontId).at(0);
    QFont gameFont(family, 50);
    aPainter->setFont(gameFont);
    aPainter->setPen(Qt::white);

    QRect instructionRect(0, 100, width(), 100);
    QRect instructionRect2(0, 250, width(), 100);
    QRect instructionRect3(0, 400, width(), 100);
    QRect instructionRect4(0, 550, width(), 100);
    QRect instructionRect5(0, 700, width(), 100);
    QRect instructionRect6(0, 850, width(), 100);

    string score = "SCORE : "+to_string(itsGame->getItsHero()->getItsScore()*(300/(itsTotalGameTime/1000)+1));

    aPainter->drawText(instructionRect, Qt::AlignCenter, "BRAVO!");
    aPainter->drawText(instructionRect2, Qt::AlignCenter, "VOUS AVEZ BATTU LE BOSS FINAL");
    aPainter->drawText(instructionRect3, Qt::AlignCenter, "GRACE À ÇA, VOUS GAGNEZ : ");
    aPainter->drawText(instructionRect4, Qt::AlignCenter, "UN LICENCIEMENT ET UN PASSAGE EN PRISON ");
    aPainter->drawText(instructionRect5, Qt::AlignCenter, "FIN ");
    aPainter->drawText(instructionRect6, Qt::AlignCenter, QString::fromStdString(score));
}

void GUI::animate()
{
    if(!inventoryMenu->isActiveWindow())
    {
        itsGame->resumeGame();
    }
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
