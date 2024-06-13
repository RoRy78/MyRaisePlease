#include "pause.h"

Pause::Pause(QElapsedTimer * anElapsedTimer, QWidget *parent): QWidget(parent), GUITimer(anElapsedTimer)
{
    resumeButton = new QPushButton("CONTINUER", this);
    optionsButton = new QPushButton("OPTIONS", this);
    quitToMenuButton = new QPushButton("QUITTER", this);

    QHBoxLayout *resumeButtonLayout = new QHBoxLayout();
    resumeButtonLayout->addStretch();
    resumeButtonLayout->addWidget(resumeButton);
    resumeButtonLayout->addStretch();

    QHBoxLayout *optionsButtonLayout = new QHBoxLayout();
    optionsButtonLayout->addStretch();
    optionsButtonLayout->addWidget(optionsButton);
    optionsButtonLayout->addStretch();

    QHBoxLayout *quitToMenuButtonLayout = new QHBoxLayout();
    quitToMenuButtonLayout->addStretch();
    quitToMenuButtonLayout->addWidget(quitToMenuButton);
    quitToMenuButtonLayout->addStretch();

    // Layout principal
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(resumeButtonLayout);
    mainLayout->addLayout(optionsButtonLayout);
    mainLayout->addLayout(quitToMenuButtonLayout);

    // Configuration du widget pour afficher le menu de pause
    setLayout(mainLayout);

    connect(resumeButton, &QPushButton::clicked, this, &Pause::resumeClicked);
    connect(optionsButton, &QPushButton::clicked, this, &Pause::optionsClicked);
    connect(quitToMenuButton, &QPushButton::clicked, this, &Pause::quitToMenuClicked);
}

void Pause::resumeClicked()
{
    close();
}

void Pause::optionsClicked()
{
    QMessageBox::information(this, "Touches du jeu", "Z - Aller vers le haut\n Q - Aller à gauche\n D - Aller à droite\n S - Aller vers le bas\nE - Utiliser l'item\n I - Inventaire\n P - Pause\n M - Ouvrir le marchand (attention : bien se coller au marchand lors de l'appui de la touche)");
}
void Pause::quitToMenuClicked()
{
    exit(EXIT_FAILURE);
}

void Pause::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_P)
    {
        GUITimer->start();
        close(); // Ferme la fenêtre de pause
    }
    else
    {
        QWidget::keyPressEvent(event); // Appel de la méthode de base pour gérer d'autres touches
    }
}

//void resumeGameSignal()
