#include "inventaire.h"

Inventaire::Inventaire(GAME *aGame, QWidget *parent): QWidget(parent), itsGame(aGame)
{
    int id1 = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
    QString pixelfont = QFontDatabase::applicationFontFamilies(id1).at(0);
    QFont pixelFont(pixelfont);
    pixelFont.setPointSize(50);

    QTransform TRotate;
    TRotate.rotate(180);

    QSize iconSize(200, 200);
    QSize buttonSize(150, 150);

    QIcon buttonUpIcon;
    QIcon buttonDownIcon;

    QPixmap buttonUpIdle;
    QPixmap buttonUpHover;
    QPixmap buttonUpPressed;

    if(!buttonUpIdle.load(":/images/button-idle.png")) exit(EXIT_FAILURE);
    if(!buttonUpHover.load(":/images/button-hover.png")) exit(EXIT_FAILURE);
    if(!buttonUpPressed.load(":/images/button-pressed.png")) exit(EXIT_FAILURE);

    buttonUpIdle = buttonUpIdle.scaled(buttonSize);
    buttonUpHover = buttonUpHover.scaled(buttonSize);
    buttonUpPressed = buttonUpPressed.scaled(buttonSize);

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

    CacUp->setStyleSheet(
    "QPushButton {"
    "   border-image: url(:/images/button-idle.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:hover {"
    "   border-image: url(:/images/button-hover.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:pressed {"
    "   border-image: url(:/images/button-pressed.png) 0 0 0 0 stretch stretch;"
    "}"
    );

    CacDown->setStyleSheet(
    "QPushButton {"
    "   border-image: url(:/images/normal.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:hover {"
    "   border-image: url(:/images/hover.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:pressed {"
    "   border-image: url(:/images/pressed.png) 0 0 0 0 stretch stretch;"
    "}"
    );

    DistUp->setStyleSheet(
    "QPushButton {"
    "   border-image: url(:/images/button-idle.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:hover {"
    "   border-image: url(:/images/button-hover.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:pressed {"
    "   border-image: url(:/images/button-pressed.png) 0 0 0 0 stretch stretch;"
    "}"
    );

    DistDown->setStyleSheet(
    "QPushButton {"
    "   border-image: url(:/images/normal.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:hover {"
    "   border-image: url(:/images/hover.png) 0 0 0 0 stretch stretch;"
    "}"
    "QPushButton:pressed {"
    "   border-image: url(:/images/pressed.png) 0 0 0 0 stretch stretch;"
    "}"
    );

    CacUp->setFixedSize(buttonSize);
    DistUp->setFixedSize(buttonSize);
    CacDown->setFixedSize(buttonSize);
    DistDown->setFixedSize(buttonSize);

    Titre = new QLabel("Mes Poches", this);
    Titre->setFont(pixelFont);
    if(itsGame->getItsHero()->getItsDistWeapon() != nullptr)
    {
        distArme = new QLabel(this);
        distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel());
    }

    cacArme = new QLabel(this);
    cacArme->setPixmap(itsGame->getItsHero()->getItsCacWeapon()->getItsModel());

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

    // Ajouter les boutons en bas et centrer
    // QHBoxLayout *buttonLayout = new QHBoxLayout();
    // buttonLayout->addWidget(quitToMenuButton);
    // buttonLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
    // mainLayout->addLayout(buttonLayout);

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

void Inventaire::changeCacUp()
{
    if(itsGame->getItsHero()->getItsListOfCaCWeapons().size() > 1)
    {
        auto it = std::find(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), itsGame->getItsHero()->getItsListOfCaCWeapons().end(), itsGame->getItsHero()->getItsCacWeapon());
        if (it != itsGame->getItsHero()->getItsListOfCaCWeapons().end()) {
            // Calcul de l'indice
            int index = std::distance(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), it);

                // Vérification si l'élément suivant existe
                if (index + 1 < itsGame->getItsHero()->getItsListOfCaCWeapons().size()) {
                CaC* newWeapons = itsGame->getItsHero()->getItsListOfCaCWeapons().at(index + 1);
                    itsGame->getItsHero()->setItsCaCWeaponEquipped(newWeapons);

            } else {
                    CaC* newWeapons = itsGame->getItsHero()->getItsListOfCaCWeapons().at(0);
                    itsGame->getItsHero()->setItsCaCWeaponEquipped(newWeapons);
            }

            cacArme->setPixmap(itsGame->getItsHero()->getItsCacWeapon()->getItsModel());
        }

    }
}

void Inventaire::changeCacDown()
{
    if(itsGame->getItsHero()->getItsListOfCaCWeapons().size() > 1)
    {
        auto it = std::find(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), itsGame->getItsHero()->getItsListOfCaCWeapons().end(), itsGame->getItsHero()->getItsCacWeapon());
        if (it != itsGame->getItsHero()->getItsListOfCaCWeapons().end()) {
            // Calcul de l'indice
            int index = std::distance(itsGame->getItsHero()->getItsListOfCaCWeapons().begin(), it);

            // Vérification si l'élément suivant existe
            if (index - 1 >= 0 )
            {
                CaC* newWeapons = itsGame->getItsHero()->getItsListOfCaCWeapons().at(index - 1);
                itsGame->getItsHero()->setItsCaCWeaponEquipped(newWeapons);
            }

            else
            {
                CaC* newWeapons = itsGame->getItsHero()->getItsListOfCaCWeapons().at(itsGame->getItsHero()->getItsListOfCaCWeapons().size()-1);
                itsGame->getItsHero()->setItsCaCWeaponEquipped(newWeapons);
            }

           cacArme->setPixmap(itsGame->getItsHero()->getItsCacWeapon()->getItsModel());
        }

    }
}

void Inventaire::changeDistUp()
{
     if(itsGame->getItsHero()->getItsListOfDistWeapon().empty())
    {
        if(itsGame->getItsHero()->getItsListOfDistWeapon().size() > 1)
        {
            auto it = std::find(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), itsGame->getItsHero()->getItsListOfDistWeapon().end(), itsGame->getItsHero()->getItsDistWeapon());
            if (it != itsGame->getItsHero()->getItsListOfDistWeapon().end()) {
                // Calcul de l'indice
                int index = std::distance(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), it);

                // Vérification si l'élément suivant existe
                if (index + 1 < itsGame->getItsHero()->getItsListOfDistWeapon().size()) {
                    Dist* newWeapons = itsGame->getItsHero()->getItsListOfDistWeapon().at(index + 1);
                    itsGame->getItsHero()->setItsDistWeaponEquipped(newWeapons);

                } else {
                    Dist* newWeapons = itsGame->getItsHero()->getItsListOfDistWeapon().at(0);
                    itsGame->getItsHero()->setItsDistWeaponEquipped(newWeapons);
                }

                distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel());
            }

        }
    }

}

void Inventaire::changeDistDown()
{
    if(itsGame->getItsHero()->getItsListOfDistWeapon().empty())
    {
        if(itsGame->getItsHero()->getItsListOfDistWeapon().size() > 1)
        {
            auto it = std::find(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), itsGame->getItsHero()->getItsListOfDistWeapon().end(), itsGame->getItsHero()->getItsDistWeapon());
            if (it != itsGame->getItsHero()->getItsListOfDistWeapon().end()) {
                // Calcul de l'indice
                int index = std::distance(itsGame->getItsHero()->getItsListOfDistWeapon().begin(), it);

                // Vérification si l'élément suivant existe
                if (index - 1 >= 0) {
                    Dist* newWeapons = itsGame->getItsHero()->getItsListOfDistWeapon().at(index - 1);
                    itsGame->getItsHero()->setItsDistWeaponEquipped(newWeapons);

                } else {
                    Dist* newWeapons = itsGame->getItsHero()->getItsListOfDistWeapon().at(itsGame->getItsHero()->getItsListOfDistWeapon().size() - 1);
                    itsGame->getItsHero()->setItsDistWeaponEquipped(newWeapons);
                }

                distArme->setPixmap(itsGame->getItsHero()->getItsDistWeapon()->getItsModel());

            }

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

