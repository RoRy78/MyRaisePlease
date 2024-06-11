#include "etage.h"
#include "QtGui/qevent.h"
#include <QFile>
#include <QDebug>

etage::etage(std::string name, int number)
{
    itsName = name;
    itsNumber = number;
    itsSalles = new std::vector<Salle*>;

    QString filenameDoor(":/docs/Portes.txt");
    QFile fileDoor(filenameDoor);
    if (!fileDoor.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        std::cerr << "Erreur d'ouverture de portes\n";
        return;
    }

    QString filenameCell(":/docs/Cell.txt");
    QFile fileCell(filenameCell);
    if (!fileCell.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        std::cerr << "Erreur d'ouverture de Cell\n";
        return;
    }

    QString filenameCine(":/docs/Cinematique.txt");
    QFile fileCine(filenameCine);
    if (!fileCine.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        std::cerr << "Erreur d'ouverture de Cinematique\n";
        return;
    }

    if (itsNumber == 0)
    {
        QTextStream inDoor(&fileDoor);
        QTextStream inCell(&fileCell);
        QTextStream inCine(&fileCine);

        QString North, East, South, West;
        std::map<string, int> someDoors;
        std::vector<std::vector<CellType>>* someCells = new std::vector<std::vector<CellType>>;
        QChar var;
        cinematique* aCinematique = new cinematique();
        QString trash;
        inCine >> trash;
        for (int room = 0; room < 6; ++room)
        {
            //Doors
            inCell >> trash;
            someCells->clear();
            if (!inDoor.atEnd())
            {
                inDoor >> North >> East >> South >> West;
                someDoors = { {"North", North.toInt()}, {"East", East.toInt()}, {"South", South.toInt()}, {"West", West.toInt()} };
            }
            qDebug() << "Doors ";
            //Obstacles
            for (int i = 0; i < 7; ++i)
            {
                someCells->push_back(std::vector<CellType>());
                for (int j = 0; j < 12; ++j)
                {
                    inCell >> var;
                    if (!inCell.atEnd())
                    {
                        inCell >> var;
                        if (var == 'O')
                            someCells->at(i).push_back(NONE);
                        else if (var == 'B')
                            someCells->at(i).push_back(BOOKSHELF);
                        else if (var == 'P')
                            someCells->at(i).push_back(PLANT);
                        else if (var == 'T')
                            someCells->at(i).push_back(TABLE);
                        else if (var == 'C')
                            someCells->at(i).push_back(CHAIR);
                        else if (var == 'F')
                            someCells->at(i).push_back(FURNITURE);
                        else if (var == 'S')
                            someCells->at(i).push_back(SOFA);
                    }
                }
            }

            for (const auto& row : *someCells)
            {
                for (const auto& cell : row)
                {
                    switch (cell)
                    {
                    case NONE:
                        std::cout << 'O' << ' ';
                        break;
                    case BOOKSHELF:
                        std::cout << 'B' << ' ';
                        break;
                    case PLANT:
                        std::cout << 'P' << ' ';
                        break;
                    case TABLE:
                        std::cout << 'T' << ' ';
                        break;
                    case CHAIR:
                        std::cout << 'C' << ' ';
                        break;
                    case FURNITURE:
                        std::cout << 'F' << ' ';
                        break;
                    case SOFA:
                        std::cout << 'S' << ' ';
                        break;
                    }
                }
                std::cout << std::endl;
            }
            std::cout << "Contenu de someDoors :" << std::endl;
            for (const auto& pair : someDoors) {
                std::cout << pair.first << " : " << pair.second << std::endl;
            }

            qDebug() << "Obstacles ";
            //Cinematique
            QString varStr;
            if (!inCine.atEnd())
            {
                inCine >> varStr;
                if (varStr != "0")
                {
                    aCinematique->setCharacter(varStr.toStdString());
                    while (!inCine.atEnd() && varStr != "Char")
                    {
                        inCine >> varStr;
                        if (varStr != "Char")
                        {
                            aCinematique->addReplica(varStr.toStdString());
                        }
                    }
                }
            }
            qDebug() << "Cinematique ";

            if (someCells->size() != 7 || someCells->at(0).size() != 12) {
                std::cerr << "Erreur: someCells n'a pas les bonnes dimensions\n";
                return;
            }
            if (someDoors.size() != 4) {
                std::cerr << "Erreur: someDoors n'est pas correctement initialisé\n";
                    return;
            }
            //Create room
            itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
            qDebug() << "push_back ";
            if (aCinematique != nullptr)
                itsSalles->at(room)->setItsCinematique(aCinematique);

            qDebug() << "Room ";
        }
    }
}




//            //std::vector<std::vector<CellType>>* someCells = new std::vector<std::vector<CellType>>;
//            for (int i = 0; i < 12; ++i)
//            {
//                someCells->push_back(std::vector<CellType>());
//                for (int j = 0; j < 7; ++j)
//                    someCells->at(i).push_back(NONE);
//            }


//            //cinematique * aCinematique = new cinematique();
//            switch (room)
//            {

//                // IMPORTANT : all the index equals the real room name minus one (ex: room 1 has index 0)
//            case 0:
//                someCells->at(9).at(1) = PLANT;
//                someCells->at(5).at(0) = SOFA;
//                someCells->at(8).at(3) = TABLE;

//                someDoors = {{"North", -1}, {"East", -1}, {"South", -1}, {"West", 1}};
//                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
//                aCinematique->addReplica("HAHA ! Tu penses vraiment que tu mérites une augmentation ?");
//                aCinematique->addReplica("Je vais t'empêcher d'atteindre le patron...");
//                aCinematique->addReplica("Rejoins-moi dans mon bureau, on verra qui est le plus fort !");
//                itsSalles->at(room)->setItsCinematique(aCinematique);
//                break;

//            case 1:
//                someCells->at(6).at(3) = PLANT;
//                someCells->at(5).at(3) = TABLE;
//                someDoors = {{"North", 2}, {"East", 0}, {"South", -1}, {"West", -1}};
//                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
//                break;

//            case 2:
//                someCells->at(2).at(3) = PLANT;
//                someCells->at(3).at(3) = TABLE;
//                someCells->at(7).at(3) = TABLE;
//                someCells->at(8).at(3) = PLANT;


//                someDoors = {{"North", 4}, {"East", 3}, {"South", 1}, {"West", -1}};
//                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
//                break;

//            case 3:
//                someCells->at(2).at(4) = PLANT;
//                someCells->at(3).at(4) = TABLE;
//                someCells->at(5).at(4) = TABLE;
//                someCells->at(7).at(4) = TABLE;
//                someCells->at(8).at(4) = PLANT;
//                someCells->at(3).at(5) = CHAIR;
//                someCells->at(5).at(5) = CHAIR;
//                someCells->at(7).at(5) = CHAIR;


//                someDoors = {{"North", 5}, {"East", -1}, {"South", -1}, {"West", 2}};
//                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
//                break;

//            case 4:
//                someCells->at(3).at(0) = CHAIR;

//                someCells->at(3).at(1) = TABLE;
//                someCells->at(5).at(1) = TABLE;
//                someCells->at(6).at(1) = PLANT;

//                someCells->at(1).at(5) = CHAIR;
//                someCells->at(2).at(5) = TABLE;
//                someCells->at(2).at(6) = PLANT;

//                someCells->at(9).at(0) = FURNITURE;


//                someDoors = {{"North", -1}, {"East", 5}, {"South", 2}, {"West", -1}};
//                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
//                break;

//            case 5:
//                someCells->at(0).at(2) = PLANT;
//                someCells->at(1).at(3) = BOOKSHELF;
//                someCells->at(2).at(3) = PLANT;
//                someCells->at(8).at(3) = PLANT;
//                someCells->at(9).at(3) = BOOKSHELF;
//                someCells->at(10).at(4) = PLANT;
//                someCells->at(11).at(4) = BOOKSHELF;

//                someCells->at(2).at(0) = FURNITURE;
//                someCells->at(4).at(0) = SOFA;
//                someCells->at(9).at(0) = FURNITURE;

//                someCells->at(4).at(1) = TABLE;
//                someCells->at(5).at(1) = TABLE;
//                someCells->at(6).at(1) = TABLE;
//                someCells->at(7).at(1) = TABLE;


//                someDoors = {{"North", -1}, {"East", -1}, {"South", 3}, {"West", 4}};
//                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
//                aCinematique->addReplica("Te voilà enfin, je vais te casser la goule");
//                aCinematique->addReplica("BATS TOI!");
//                itsSalles->at(room)->setItsCinematique(aCinematique);
//                break;


//            default:
//                break;
//            }
//        }


std::vector<Salle *> *etage::getItsSalles()
{
    return itsSalles;
}


