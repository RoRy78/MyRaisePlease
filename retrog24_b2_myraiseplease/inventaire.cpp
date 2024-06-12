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
        QPixmap pixmap1(":/images/furniture.png");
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
    // connect(buy1, &QPushButton::clicked, this, &Shop::buyFirstItem);
    // connect(buy2, &QPushButton::clicked, this, &Shop::buySecondItem);
    // connect(buy3, &QPushButton::clicked, this, &Shop::buyThirdItem);
    // connect(quitToMenuButton, &QPushButton::clicked, this, &Shop::quitToMenuClicked);

    // Configuration du widget pour afficher le menu de Shop
    setLayout(mainLayout);
}

bool Inventaire::getQuit()
{
    return false;
}

void Inventaire::changeCacUp()
{

}

void Inventaire::changeCacDown()
{

}

void Inventaire::changeDistUp()
{

}

void Inventaire::changeDistDown()
{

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

