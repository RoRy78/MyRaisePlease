#include "shop.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QApplication>

Shop::Shop( GAME * aGame, QWidget *parent): QWidget(parent), itsGame(aGame)
{
    // Initialisation des widgets
    buy1 = new QPushButton("ACHETER", this);
    buy2 = new QPushButton("ACHETER", this);
    buy3 = new QPushButton("ACHETER", this);
    quitToMenuButton = new QPushButton("QUITTER", this);

    price1 = new QLabel("5", this);
    price2 = new QLabel("1", this);
    price3 = new QLabel("2", this);

    firstItem = new QLabel(this);
    secondItem = new QLabel(this);
    thirdItem = new QLabel(this);

    QPixmap pixmap1(":/images/cafe.png");
    QLabel *image1 = new QLabel(this);
    image1->setPixmap(pixmap1);


    coinsLabel = new QLabel(QString::number(itsGame->getItsHero()->getItsHeroBadge()), this);
    bulleDeTexte = new QLabel("J'ai volé ceci dans les tiroirs de l'étage.", this);
    title = new QLabel("Marchand", this);
    characterLabel = new QLabel(this);


    // Import fonts
    int id1 = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
    QString pixelfont = QFontDatabase::applicationFontFamilies(id1).at(0);

    int id2 = QFontDatabase::addApplicationFont(":/images/fonts/Kanit-ExtraBold.ttf");
    QString otherfont = QFontDatabase::applicationFontFamilies(id2).at(0);

    // Create QFonts
    QFont pixelFont(pixelfont);
    QFont otherFont(otherfont);

    pixelFont.setPointSize(50);
    otherFont.setPointSize(40);

    title->setFont(pixelFont);
    coinsLabel->setFont(pixelFont);
    bulleDeTexte->setFont(otherFont);
    price1->setFont(pixelFont);
    price2->setFont(pixelFont);
    price3->setFont(pixelFont);

    // Load character image
    QPixmap characterPixmap(":/images/marchand.png");
    characterLabel->setPixmap(characterPixmap.scaled(400, 400, Qt::KeepAspectRatio));

    // Chargez et affichez les images
    QStringList imagePaths = {":/images/cafe.png", ":/images/agrafe.png", ":/images/batonDeColle.png"};
    QLabel* labels[] = {firstItem, secondItem, thirdItem};
    for (int i = 0; i < imagePaths.size(); ++i) {
        QPixmap pixmap(imagePaths[i]);
        if (!pixmap.isNull()) {
            QPixmap scaledPixmap = pixmap.scaled(pixmap.width() * 5, pixmap.height() * 5, Qt::KeepAspectRatio);
            labels[i]->setPixmap(scaledPixmap);
        }
    }

    // Creating all the used layouts
    mainLayout = new QVBoxLayout(this);

    topLayout = new QVBoxLayout();
    characterLayout = new QHBoxLayout();
    gridLayout = new QGridLayout();
    coinsLayout = new QHBoxLayout();
    bottomLayout = new QHBoxLayout();

    characterLayout->addWidget(characterLabel);
    characterLayout->addWidget(bulleDeTexte);
    characterLayout->addStretch();

    title->setAlignment(Qt::AlignCenter);
    topLayout->addWidget(title);
    topLayout->addLayout(characterLayout);

    // Layout item
    gridLayout->addWidget(firstItem, 0, 0, Qt::AlignCenter);
    gridLayout->addWidget(price1, 1, 0, Qt::AlignCenter);
    gridLayout->addWidget(buy1, 2, 0, Qt::AlignCenter);
    gridLayout->addWidget(secondItem, 0, 1, Qt::AlignCenter);
    gridLayout->addWidget(price2, 1, 1, Qt::AlignCenter);
    gridLayout->addWidget(buy2, 2, 1, Qt::AlignCenter);
    gridLayout->addWidget(thirdItem, 0, 2, Qt::AlignCenter);
    gridLayout->addWidget(price3, 1, 2, Qt::AlignCenter);
    gridLayout->addWidget(buy3, 2, 2, Qt::AlignCenter);

    // Layout pieces
    QLabel *coinsImage = new QLabel(this);
    QPixmap coinsPixmap(":/images/badge.png");
    QSpacerItem *horizontalSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);
    coinsLayout->addItem(horizontalSpacer);
    coinsImage->setPixmap(coinsPixmap.scaled(50, 50, Qt::KeepAspectRatio));
    coinsLayout->addWidget(coinsImage);
    coinsLayout->addWidget(coinsLabel);

    // Layout pour le bas
    bottomLayout->addSpacerItem(new QSpacerItem(20, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
    bottomLayout->addWidget(quitToMenuButton);

    // Ajouter les layouts au layout principal
    mainLayout->addLayout(topLayout);
    mainLayout->addSpacerItem(new QSpacerItem(0, 20, QSizePolicy::Minimum, QSizePolicy::Expanding));
    mainLayout->addLayout(gridLayout);
    mainLayout->addSpacerItem(new QSpacerItem(0, 20, QSizePolicy::Minimum, QSizePolicy::Expanding));
    mainLayout->addLayout(coinsLayout);
    mainLayout->addSpacerItem(new QSpacerItem(0, 20, QSizePolicy::Minimum, QSizePolicy::Expanding));
    mainLayout->addLayout(bottomLayout);

    // Configuration du widget pour afficher le menu de Shop
    setLayout(mainLayout);

    // Connecter les boutons aux slots
    connect(buy1, &QPushButton::clicked, this, &Shop::buyFirstItem);
    connect(buy2, &QPushButton::clicked, this, &Shop::buySecondItem);
    connect(buy3, &QPushButton::clicked, this, &Shop::buyThirdItem);
    connect(quitToMenuButton, &QPushButton::clicked, this, &Shop::quitToMenuClicked);

}

void Shop::update()
{
    coinsLabel->setText(QString::number(itsGame->getItsHero()->getItsHeroBadge()));
}


void Shop::buyFirstItem()
{
    if (itsGame->getItsHero()->getItsHeroBadge() >= 5)
    {
        itsGame->getItsHero()->setItsHeroBadge(-5);
        Items * shopItem = new Items("cafe", QRect(0, 0, 0 ,0), "Consommable", 2, 1, true);
        itsGame->getItsHero()->collect(shopItem);
        coinsLabel->setText(QString::number(itsGame->getItsHero()->getItsHeroBadge()));
    }
}

void Shop::buySecondItem()
{
    if (itsGame->getItsHero()->getItsHeroBadge() >= 1)
    {
        itsGame->getItsHero()->setItsHeroBadge(-1);
        Items * shopItem = new Items("agrafe", QRect(0, 0, 0 ,0), "Munitions", 1, 3, true);
        itsGame->getItsHero()->collect(shopItem);
        coinsLabel->setText(QString::number(itsGame->getItsHero()->getItsHeroBadge()));
    }
}

void Shop::buyThirdItem()
{
    if (itsGame->getItsHero()->getItsHeroBadge() >= 2)
    {
        itsGame->getItsHero()->setItsHeroBadge(-2);
        Items * shopItem = new Items("batonDeColle", QRect(0, 0, 0 ,0), "Munitions", 2, 1, true);
        itsGame->getItsHero()->collect(shopItem);
        coinsLabel->setText(QString::number(itsGame->getItsHero()->getItsHeroBadge()));
    }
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
