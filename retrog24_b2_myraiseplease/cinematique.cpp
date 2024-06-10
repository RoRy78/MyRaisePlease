#include "cinematique.h"
#include "QtGui/qpainter.h"

cinematique::cinematique()
{
//    QPixmap pixmap;
//    if(!pixmap.load(":/images/speech.png")) exit(EXIT_FAILURE);
//    aPainter->drawPixmap(7*96,6*96,10*96,2*96,pixmap);

//    if(!pixmap.load(":/images/patrick.png")) exit(EXIT_FAILURE);
//    aPainter->drawPixmap(7.3*96,6.5*96,1*96,1*96,pixmap);

//    QRect rect(8*96,6*96,9*96,2*96);
//    int fontId = QFontDatabase::addApplicationFont(":/images/fonts/Tiny5-Regular.ttf");
//    QString family = QFontDatabase::applicationFontFamilies(fontId).at(0);
//    QFont gameFont(family, 20, QFont::Bold);
//    aPainter->setFont(gameFont);
//    aPainter->setPen(QPen(Qt::white, 2));

//    aPainter->drawText(rect, Qt::AlignCenter, "AH AH AH, tu pense vraiment qu'un petit jeune comme toi devrait avoir une augmentation?");
}

void cinematique::setCharacter(std::string character)
{
    itsCharacter = character;
}

void cinematique::addReplica(std::string replica)
{
    itsReplica.push_back(replica);
}
