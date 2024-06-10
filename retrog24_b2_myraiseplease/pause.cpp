#include "pause.h"
#include <QVBoxLayout>
#include <QApplication>

Pause::Pause(QWidget *parent): QWidget(parent)
{
    resumeButton = new QPushButton("CONTINUER", this);
    saveButton = new QPushButton("SAUVEGARDER", this);
    optionsButton = new QPushButton("OPTIONS", this);
    quitToMenuButton = new QPushButton("QUITTER", this);

    // Placement des boutons dans une mise en page (layout) appropriée
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(resumeButton);
    layout->addWidget(saveButton);
    layout->addWidget(optionsButton);
    layout->addWidget(quitToMenuButton);

    // Configuration du widget pour afficher le menu de pause
    setLayout(layout);

    connect(resumeButton, &QPushButton::clicked, this, &Pause::resumeClicked);
    connect(saveButton, &QPushButton::clicked, this, &Pause::saveClicked);
    connect(optionsButton, &QPushButton::clicked, this, &Pause::optionsClicked);
    connect(quitToMenuButton, &QPushButton::clicked, this, &Pause::quitToMenuClicked);
}

bool Pause::getQuit()
{

}

void Pause::resumeClicked()
{
    close();
}
void Pause::saveClicked()
{

}
void Pause::optionsClicked()
{

}
void Pause::quitToMenuClicked()
{

}

void Pause::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_P)
    {
        close(); // Ferme la fenêtre de pause
    }
    else
    {
        QWidget::keyPressEvent(event); // Appel de la méthode de base pour gérer d'autres touches
    }
}

//void resumeGameSignal()
