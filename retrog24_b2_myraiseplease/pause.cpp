#include "pause.h"
#include <QVBoxLayout>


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
}
