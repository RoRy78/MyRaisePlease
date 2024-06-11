#include "shop.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QApplication>

Shop::Shop( GAME * aGame, QWidget *parent): QWidget(parent), itsGame(aGame)
{

    buy1 = new QPushButton("ACHETER", this);
    buy2 = new QPushButton("ACHETER", this);
    buy3 = new QPushButton("ACHETER", this);
    quitToMenuButton = new QPushButton("QUITTER", this);

    QLabel *price1 = new QLabel("5", this);
    QLabel *price2 = new QLabel("1", this);
    QLabel *price3 = new QLabel("2", this);

    QPixmap pixmap1(":/images/coffee.png");
    QLabel *image1 = new QLabel(this);
    image1->setPixmap(pixmap1);

    QPixmap pixmap2(":/images/agraphe.png");
    QLabel *image2 = new QLabel(this);
    image2->setPixmap(pixmap2);

    QPixmap pixmap3(":/images/fist.png");
    QLabel *image3 = new QLabel(this);
    image3->setPixmap(pixmap3);

    QGridLayout *gridLayout = new QGridLayout();

    gridLayout->addWidget(image1, 0, 0);
    gridLayout->addWidget(price1, 1, 0);
    gridLayout->addWidget(buy1, 2, 0);

    gridLayout->addWidget(image2, 0, 1);
    gridLayout->addWidget(price2, 1, 1);
    gridLayout->addWidget(buy2, 2, 1);

    gridLayout->addWidget(image3, 0, 2);
    gridLayout->addWidget(price3, 1, 2);
    gridLayout->addWidget(buy3, 2, 2);

    // Centrer les widgets dans la grille
    gridLayout->setColumnStretch(3, 1);
    gridLayout->setRowStretch(3, 1);

    // Créer une disposition verticale pour le layout principal
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(gridLayout);

    // Ajouter un espaceur pour centrer les boutons
    mainLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding));

    // Ajouter les boutons en bas et centrer
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(quitToMenuButton);
    buttonLayout->addItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
    mainLayout->addLayout(buttonLayout);

    // Connecter les boutons aux slots
    connect(buy1, &QPushButton::clicked, this, &Shop::buyFirstItem);
    connect(buy2, &QPushButton::clicked, this, &Shop::buySecondItem);
    connect(buy3, &QPushButton::clicked, this, &Shop::buyThirdItem);
    connect(quitToMenuButton, &QPushButton::clicked, this, &Shop::quitToMenuClicked);

    // Configuration du widget pour afficher le menu de Shop
    setLayout(mainLayout);
}

bool Shop::getQuit()
{

}

void Shop::buyFirstItem()
{
    if (itsGame->getItsHero()->getItsHeroBadge() >= 5)
    {
        itsGame->getItsHero()->setItsHeroBadge(-5);
        Items * shopItem = new Items("cafe", QRect(0, 0, 0 ,0), "Consommable", 2, 1, true);
        itsGame->getItsHero()->collect(shopItem);
    }
}

void Shop::buySecondItem()
{
    if (itsGame->getItsHero()->getItsHeroBadge() >= 1)
    {
        itsGame->getItsHero()->setItsHeroBadge(-1);
        Items * shopItem = new Items("Agraffe", QRect(0, 0, 0 ,0), "Munitions", 2, 3, true);
        itsGame->getItsHero()->collect(shopItem);
    }
}

void Shop::buyThirdItem()
{

}

void Shop::quitToMenuClicked()
{
    close();
}

void Shop::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_M)
    {
        close(); // Ferme la fenêtre de Shop
    }
    else
    {
        QWidget::keyPressEvent(event); // Appel de la méthode de base pour gérer d'autres touches
    }
}

//void resumeGameSignal()
