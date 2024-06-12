#include "inventaire.h"



Inventaire::Inventaire(GAME *aGame, QWidget *parent): QWidget(parent), itsGame(aGame)
{
    CacUp = new QPushButton("^", this);
    CacDown = new QPushButton("v", this);
    DistUp = new QPushButton("^", this);
    DistDown = new QPushButton("v", this);

    Titre = new QLabel("Mes Poches", this);

    if(itsGame->getItsHero()->getItsDistWeapon()->getItsName() == "Agrafeuse")
    {
            QPixmap pixmap1(":/images/agrafe.png");
        distArme = new QLabel(this);
        distArme->setPixmap(pixmap1);
    }
    else
    {
        QPixmap pixmap1(":/images/sofa.png");
        distArme = new QLabel(this);
        distArme->setPixmap(pixmap1);
    }

    if(itsGame->getItsHero()->getItsCacWeapon()->getItsName() == "poing")
    {
        QPixmap pixmap1(":/images/fist.png");
        cacArme = new QLabel(this);
        cacArme->setPixmap(pixmap1);
    }
    else
    {
        QPixmap pixmap1(":/images/Stylo bic.png");
        cacArme = new QLabel(this);
        cacArme->setPixmap(pixmap1);
    }


    QGridLayout *gridLayout = new QGridLayout();

    gridLayout->addWidget(Titre, 0, 10);
    gridLayout->addWidget(CacUp, 5, 3);
    gridLayout->addWidget(cacArme, 6, 5);
    gridLayout->addWidget(CacDown, 7, 3);

    gridLayout->addWidget(DistUp,5, 17);
    gridLayout->addWidget(distArme, 6, 15);
    gridLayout->addWidget(DistDown, 7, 17);

    // Centrer les widgets dans la grille
    // gridLayout->setColumnStretch(3, 1);
    // gridLayout->setRowStretch(3, 1);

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

            if(itsGame->getItsHero()->getItsCacWeapon()->getItsName() == "poing")
            {
                QPixmap pixmap1(":/images/fist.png");
                cacArme->setPixmap(pixmap1);
            }
            else
            {
                QPixmap pixmap1(":/images/Stylo bic.png");
                cacArme->setPixmap(pixmap1);
            }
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
            if (index - 1 >= 0 ) {
                CaC* newWeapons = itsGame->getItsHero()->getItsListOfCaCWeapons().at(index - 1);
                itsGame->getItsHero()->setItsCaCWeaponEquipped(newWeapons);

            } else {
                CaC* newWeapons = itsGame->getItsHero()->getItsListOfCaCWeapons().at(itsGame->getItsHero()->getItsListOfCaCWeapons().size()-1);
                itsGame->getItsHero()->setItsCaCWeaponEquipped(newWeapons);
            }

            if(itsGame->getItsHero()->getItsCacWeapon()->getItsName() == "poing")
            {
                QPixmap pixmap1(":/images/fist.png");
                cacArme->setPixmap(pixmap1);
            }
            else
            {
                QPixmap pixmap1(":/images/Stylo bic.png");
                cacArme->setPixmap(pixmap1);
            }
        }

    }
}

void Inventaire::changeDistUp()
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

            if(itsGame->getItsHero()->getItsDistWeapon()->getItsName() == "Agrafeuse")
            {
                QPixmap pixmap1(":/images/agrafe.png");
                distArme->setPixmap(pixmap1);
            }
            else
            {
                QPixmap pixmap1(":/images/sofa.png");
                distArme->setPixmap(pixmap1);
            }
        }

    }
}

void Inventaire::changeDistDown()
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

            if(itsGame->getItsHero()->getItsDistWeapon()->getItsName() == "Agrafeuse")
            {
                QPixmap pixmap1(":/images/agrafe.png");
                distArme->setPixmap(pixmap1);
            }
            else
            {
                QPixmap pixmap1(":/images/sofa.png");
                distArme->setPixmap(pixmap1);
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

