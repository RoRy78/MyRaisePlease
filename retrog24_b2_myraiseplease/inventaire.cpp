#include "inventaire.h"

Inventaire::Inventaire(GAME *aGame, QWidget *parent): QWidget(parent), itsGame(aGame)
{
    int id1 = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
    QString pixelfont = QFontDatabase::applicationFontFamilies(id1).at(0);
    QFont pixelFont(pixelfont);
    pixelFont.setPointSize(50);

    QTransform TRotate;
    TRotate.rotate(180);

    QSize buttonSize(200, 200);

    QIcon buttonUpIcon;
    QIcon buttonDownIcon;

    QPixmap buttonUpIdle;
    QPixmap buttonUpHover;
    QPixmap buttonUpPressed;

    if(!buttonUpIdle.load(":/images/button-idle.png")) exit(EXIT_FAILURE);
    if(!buttonUpHover.load(":/images/button-hover.png")) exit(EXIT_FAILURE);
    if(!buttonUpPressed.load(":/images/button-pressed.png")) exit(EXIT_FAILURE);

    buttonUpIdle = buttonUpIdle.scaled(buttonSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    buttonUpHover = buttonUpHover.scaled(buttonSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    buttonUpPressed = buttonUpPressed.scaled(buttonSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

    QPixmap buttonDownIdle = buttonUpIdle.transformed(TRotate);
    QPixmap buttonDownHover = buttonUpHover.transformed(TRotate);
    QPixmap buttonDownPressed = buttonUpPressed.transformed(TRotate);

    buttonUpIcon.addPixmap(buttonUpIdle, QIcon::Normal, QIcon::Off);
    buttonUpIcon.addPixmap(buttonUpHover, QIcon::Active, QIcon::Off);
    buttonUpIcon.addPixmap(buttonUpPressed, QIcon::Selected, QIcon::Off);

    buttonDownIcon.addPixmap(buttonDownIdle, QIcon::Normal, QIcon::Off);
    buttonDownIcon.addPixmap(buttonDownHover, QIcon::Active, QIcon::Off);
    buttonDownIcon.addPixmap(buttonDownPressed, QIcon::Selected, QIcon::Off);

    CacUp = new QPushButton(this);
    CacDown = new QPushButton(this);
    DistUp = new QPushButton(this);
    DistDown = new QPushButton(this);

    CacUp->setIcon(buttonUpIcon);
    CacDown->setIcon(buttonDownIcon);
    DistUp->setIcon(buttonUpIcon);
    DistDown->setIcon(buttonDownIcon);

    CacUp->setIconSize(buttonSize);
    DistUp->setIconSize(buttonSize);
    CacDown->setIconSize(buttonSize);
    DistDown->setIconSize(buttonSize);

    CacUp->setFixedSize(buttonSize);
    DistUp->setFixedSize(buttonSize);
    CacDown->setFixedSize(buttonSize);
    DistDown->setFixedSize(buttonSize);

    // Appliquer une feuille de style pour gérer l'état de survol
    CacUp->setStyleSheet(
    "QPushButton { border: none; }"     // Supprime les bordures pour ne pas interférer avec les icônes
    "QPushButton:hover { background: transparent; }"
    "QPushButton:pressed { background: transparent; }"
    );

    // Appliquer une feuille de style pour gérer l'état de survol
    DistUp->setStyleSheet(
    "QPushButton { border: none; }"  // Supprime les bordures pour ne pas interférer avec les icônes
    "QPushButton:hover { background: transparent; }"
    "QPushButton:pressed { background: transparent; }"
    );
    // Appliquer une feuille de style pour gérer l'état de survol
    CacDown->setStyleSheet(
    "QPushButton { border: none; }"  // Supprime les bordures pour ne pas interférer avec les icônes
    "QPushButton:hover { background: transparent; }"
    "QPushButton:pressed { background: transparent; }"
    );
    // Appliquer une feuille de style pour gérer l'état de survol
    DistDown->setStyleSheet(
    "QPushButton { border: none; }"  // Supprime les bordures pour ne pas interférer avec les icônes
    "QPushButton:hover { background: transparent; }"
    "QPushButton:pressed { background: transparent; }"
    );

    Titre = new QLabel("Mes Poches", this);
    Titre->setFont(pixelFont);
    if(itsGame->getItsHero()->getItsDistWeapon() != nullptr)
    {
        distArme = new QLabel(this);
        distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel().scaled(200, 200, Qt::KeepAspectRatio));
        degDist->setText(QString::number(itsGame->getItsHero()->getItsDistWeapon()->getItsDamage()));

    }
    // else
    // {
    //     QPixmap pixmap1(":/images/chair.png");
    //     distArme = new QLabel(this);
    //     distArme->setPixmap(pixmap1.scaled(200, 200, Qt::KeepAspectRatio));
    // }

    cacArme = new QLabel(this);
    cacArme->setPixmap(itsGame->getItsHero()->getItsCacWeapon()->getItsModel().scaled(200, 200, Qt::KeepAspectRatio));
    degCac->setText(QString::number(itsGame->getItsHero()->getItsCaCWeapon()->getItsDamage()));
    QGridLayout *gridLayout = new QGridLayout();

    gridLayout->addWidget(Titre, 0, 1);

    gridLayout->addWidget(CacUp, 1, 0);
    gridLayout->addWidget(cacArme, 2, 0);
    gridLayout->addWidget(CacDown, 3, 0);

    gridLayout->addWidget(DistUp,1, 2);
    gridLayout->addWidget(distArme, 2, 2);
    gridLayout->addWidget(DistDown, 3, 2);

    //Centrer les widgets dans la grille
    gridLayout->setColumnStretch(1, 1);

    // Créer une disposition verticale pour le layout principal
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(gridLayout);

    // Ajouter un espaceur pour centrer les boutons
    mainLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding));


    // Connecter les boutons aux slots
    connect(CacUp, &QPushButton::clicked, this, &Inventaire::changeCacUp);
    connect(CacDown, &QPushButton::clicked, this, &Inventaire::changeCacDown);
    connect(DistUp, &QPushButton::clicked, this, &Inventaire::changeDistUp);
    connect(DistDown, &QPushButton::clicked, this, &Inventaire::changeDistDown);

    // Configuration du widget pour afficher le menu de Shop
    setLayout(mainLayout);
}

bool Inventaire::getQuit()
{
    return false;
}

QLabel *Inventaire::getDistArme()
{
    return distArme;
}

QLabel *Inventaire::getDegDist()
{
    return degDist;
}

QLabel *Inventaire::getDegCac()
{
    return degDist;
}

void Inventaire::changeCacUp()
{
    auto currentWeapon = itsGame->getItsHero()->getItsCacWeapon();

    if (itsGame->getItsHero()->getItsListOfCaCWeapons().size() > 1) {
        auto it = std::find(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), itsGame->getItsHero()->getItsListOfCaCWeapons().end(), currentWeapon);
        if (it != itsGame->getItsHero()->getItsListOfCaCWeapons().end()) {
            // Calcul de l'indice
            int index = std::distance(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), it);

            // Passer à l'élément suivant, ou revenir au début si on est à la fin
            index = (index + 1) % itsGame->getItsHero()->getItsListOfCaCWeapons().size();

            // Mettre à jour l'arme équipée
            itsGame->getItsHero()->setItsCaCWeaponEquipped(itsGame->getItsHero()->getItsListOfCaCWeapons().at(index));

            degCac->setText(QString::number(itsGame->getItsHero()->getItsCaCWeapon()->getItsDamage()));
            cacArme->setPixmap(itsGame->getItsHero()->getItsCacWeapon()->getItsModel().scaled(200, 200, Qt::KeepAspectRatio));

        }
    }
}

void Inventaire::changeCacDown()
{
    auto currentWeapon = itsGame->getItsHero()->getItsCacWeapon();

    if (itsGame->getItsHero()->getItsListOfCaCWeapons().size() > 1) {
        auto it = std::find(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), itsGame->getItsHero()->getItsListOfCaCWeapons().end(), currentWeapon);
        if (it != itsGame->getItsHero()->getItsListOfCaCWeapons().end()) {
            // Calcul de l'indice
            int index = std::distance(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), it);

            // Passer à l'élément précédent, ou revenir à la fin si on est au début
            index = (index - 1 + itsGame->getItsHero()->getItsListOfCaCWeapons().size()) % itsGame->getItsHero()->getItsListOfCaCWeapons().size();

            // Mettre à jour l'arme équipée
            itsGame->getItsHero()->setItsCaCWeaponEquipped(itsGame->getItsHero()->getItsListOfCaCWeapons().at(index));

            degCac->setText(QString::number(itsGame->getItsHero()->getItsCaCWeapon()->getItsDamage()));
           cacArme->setPixmap(itsGame->getItsHero()->getItsCacWeapon()->getItsModel().scaled(200, 200, Qt::KeepAspectRatio));
        }
    }
}

void Inventaire::changeDistUp()
{
    auto currentWeapon = itsGame->getItsHero()->getItsDistWeapon();

    if (itsGame->getItsHero()->getItsListOfDistWeapon().size() > 1) {
        auto it = std::find(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), itsGame->getItsHero()->getItsListOfDistWeapon().end(), currentWeapon);
        if (it != itsGame->getItsHero()->getItsListOfDistWeapon().end()) {
            // Calcul de l'indice
            int index = std::distance(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), it);

            // Passer à l'élément suivant, ou revenir au début si on est à la fin
            index = (index + 1) % itsGame->getItsHero()->getItsListOfDistWeapon().size();
                degDist->setText(QString::number(itsGame->getItsHero()->getItsDistWeapon()->getItsDamage()));
                distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel().scaled(200, 200, Qt::KeepAspectRatio));
            }

            // Mettre à jour l'arme équipée
            itsGame->getItsHero()->setItsDistWeaponEquipped(itsGame->getItsHero()->getItsListOfDistWeapon().at(index));
            distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel());
        }
    }
}

void Inventaire::changeDistDown()
{
    auto currentWeapon = itsGame->getItsHero()->getItsDistWeapon();

    if (itsGame->getItsHero()->getItsListOfDistWeapon().size() > 1) {
        auto it = std::find(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), itsGame->getItsHero()->getItsListOfDistWeapon().end(), currentWeapon);
        if (it != itsGame->getItsHero()->getItsListOfDistWeapon().end()) {
            // Calcul de l'indice
            int index = std::distance(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), it);

            // Passer à l'élément précédent, ou revenir à la fin si on est au début
            index = (index - 1 + itsGame->getItsHero()->getItsListOfDistWeapon().size()) % itsGame->getItsHero()->getItsListOfDistWeapon().size();

                degDist->setText(QString::number(itsGame->getItsHero()->getItsDistWeapon()->getItsDamage()));
                distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel().scaled(200, 200, Qt::KeepAspectRatio));

            }


            // Mettre à jour l'arme équipée
            itsGame->getItsHero()->setItsDistWeaponEquipped(itsGame->getItsHero()->getItsListOfDistWeapon().at(index));
            distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel());
        }
    }
}

void Inventaire::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_I)
    {
        close(); // Ferme la fenêtre de pause
    }
    else
    {
        QWidget::keyPressEvent(event); // Appel de la méthode de base pour gérer d'autres touches
    }
}

