#include "etage.h"

etage::etage(std::string name, int number)
{
    itsName = name;
    itsNumber = number;
    itsSalles = new std::vector<Salle*>;
    if (itsNumber==0)
    {
        itsGroundColor.setRgb(245, 228, 156);
        itsWallColor.setRgb(255, 194, 14);
        for (int room = 0; room < 6; ++room)
        {
            std::vector<std::vector<CellType>>* someCells = new std::vector<std::vector<CellType>>;
            for (int i = 0; i < 12; ++i)
            {
                someCells->push_back(std::vector<CellType>());
                for (int j = 0; j < 7; ++j)
                    someCells->at(i).push_back(NONE);
            }

            std::map<std::string, int> someDoors;
            cinematique * aCinematique = new cinematique();
            switch (room)
            {

                // IMPORTANT : all the index equals the real room name minus one (ex: room 1 has index 0)
            case 0:
                someCells->at(9).at(1) = PLANT;
                someCells->at(5).at(0) = SOFA;
                someCells->at(8).at(3) = TABLE;

                someDoors = {{"North", -1}, {"East", -1}, {"South", -1}, {"West", 1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                aCinematique->addReplica("HAHA ! Tu penses vraiment que tu mérites une augmentation ?");
                aCinematique->addReplica("Je vais t'empêcher d'atteindre le patron...");
                aCinematique->addReplica("Rejoins-moi dans mon bureau, on verra qui est le plus fort !");
                itsSalles->at(room)->setItsCinematique(aCinematique);
                break;

            case 1:
                someCells->at(6).at(3) = PLANT;
                someCells->at(5).at(3) = TABLE;
                someDoors = {{"North", 2}, {"East", 0}, {"South", -1}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 2:
                someCells->at(2).at(3) = PLANT;
                someCells->at(3).at(3) = TABLE;
                someCells->at(7).at(3) = TABLE;
                someCells->at(8).at(3) = PLANT;


                someDoors = {{"North", 4}, {"East", 3}, {"South", 1}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 3:
                someCells->at(2).at(4) = PLANT;
                someCells->at(3).at(4) = TABLE;
                someCells->at(5).at(4) = TABLE;
                someCells->at(7).at(4) = TABLE;
                someCells->at(8).at(4) = PLANT;
                someCells->at(3).at(5) = CHAIR;
                someCells->at(5).at(5) = CHAIR;
                someCells->at(7).at(5) = CHAIR;


                someDoors = {{"North", 5}, {"East", -1}, {"South", -1}, {"West", 2}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 4:
                someCells->at(3).at(0) = CHAIR;

                someCells->at(3).at(1) = TABLE;
                someCells->at(5).at(1) = TABLE;
                someCells->at(6).at(1) = PLANT;

                someCells->at(1).at(5) = CHAIR;
                someCells->at(2).at(5) = TABLE;
                someCells->at(2).at(6) = PLANT;

                someCells->at(9).at(0) = FURNITURE;


                someDoors = {{"North", -1}, {"East", 5}, {"South", 2}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 5:
                someCells->at(0).at(2) = PLANT;
                someCells->at(1).at(3) = BOOKSHELF;
                someCells->at(2).at(3) = PLANT;
                someCells->at(8).at(3) = PLANT;
                someCells->at(9).at(3) = BOOKSHELF;
                someCells->at(10).at(4) = PLANT;
                someCells->at(11).at(4) = BOOKSHELF;

                someCells->at(2).at(0) = FURNITURE;
                someCells->at(4).at(0) = SOFA;
                someCells->at(9).at(0) = FURNITURE;

                someCells->at(4).at(1) = TABLE;
                someCells->at(5).at(1) = TABLE;
                someCells->at(6).at(1) = TABLE;
                someCells->at(7).at(1) = TABLE;

                someCells->at(11).at(0) = STAIRS;


                someDoors = {{"North", -1}, {"East", -1}, {"South", 3}, {"West", 4}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                aCinematique->addReplica("Te voilà enfin, je vais te casser la goule");
                aCinematique->addReplica("BATS TOI!");
                itsSalles->at(room)->setItsCinematique(aCinematique);
                break;


            default:
                break;
            }
        }
    }
    else
    {
        itsGroundColor.setRgb(250,250,250);
        itsWallColor.setRgb(120,120,120);
        for (int room = 0; room < 6; ++room)
        {
            std::vector<std::vector<CellType>>* someCells = new std::vector<std::vector<CellType>>;
            for (int i = 0; i < 12; ++i)
            {
                someCells->push_back(std::vector<CellType>());
                for (int j = 0; j < 7; ++j)
                    someCells->at(i).push_back(NONE);
            }

            std::map<std::string, int> someDoors;
            cinematique * aCinematique = new cinematique();
            switch (room)
            {
            // IMPORTANT : all the index equals the real room name minus one (ex: room 1 has index 0)
        case 0:
            someCells->at(9).at(1) = PLANT;
            someCells->at(5).at(0) = SOFA;
            someCells->at(5).at(3) = BOOKSHELF;
            someCells->at(8).at(3) = TABLE;
            someDoors = {{"North", -1}, {"East", -1}, {"South", -1}, {"West", 1}};
            itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
            aCinematique->addReplica("HAHA ! Tu penses vraiment que tu mérites une augmentation ?");
            aCinematique->addReplica("Je vais t'empêcher d'atteindre le patron...");
            aCinematique->addReplica("Rejoins-moi dans mon bureau, on verra qui est le plus fort !");
            itsSalles->at(room)->setItsCinematique(aCinematique);
            break;

            case 1:
                someCells->at(1).at(2) = PLANT;
                someCells->at(5).at(5) = TABLE;
                someDoors = {{"North", 2}, {"East", 0}, {"South", -1}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 2:
                someCells->at(3).at(4) = PLANT;
                someCells->at(6).at(2) = TABLE;
                someCells->at(7).at(1) = TABLE;
                someCells->at(8).at(0) = PLANT;

                someDoors = {{"North", 4}, {"East", 3}, {"South", 1}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 3:
                someCells->at(2).at(2) = PLANT;
                someCells->at(3).at(3) = TABLE;
                someCells->at(5).at(5) = TABLE;
                someCells->at(7).at(2) = TABLE;
                someCells->at(9).at(3) = PLANT;
                someCells->at(8).at(5) = CHAIR;

                someDoors = {{"North", 5}, {"East", -1}, {"South", -1}, {"West", 2}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 4:
                someCells->at(4).at(1) = CHAIR;
                someCells->at(3).at(3) = TABLE;
                someCells->at(6).at(2) = TABLE;
                someCells->at(5).at(4) = PLANT;
                someCells->at(2).at(6) = CHAIR;
                someCells->at(4).at(5) = TABLE;
                someCells->at(3).at(6) = PLANT;
                someCells->at(7).at(0) = FURNITURE;

                someDoors = {{"North", -1}, {"East", 5}, {"South", 2}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                break;

            case 5:
                someCells->at(1).at(1) = PLANT;
                someCells->at(2).at(3) = BOOKSHELF;
                someCells->at(3).at(2) = PLANT;
                someCells->at(4).at(4) = PLANT;
                someCells->at(5).at(3) = BOOKSHELF;
                someCells->at(6).at(4) = PLANT;
                someCells->at(7).at(4) = BOOKSHELF;

                someCells->at(3).at(0) = FURNITURE;
                someCells->at(5).at(2) = SOFA;
                someCells->at(8).at(1) = FURNITURE;

                someCells->at(4).at(2) = TABLE;
                someCells->at(5).at(3) = TABLE;
                someCells->at(6).at(2) = TABLE;
                someCells->at(7).at(3) = TABLE;

                someCells->at(10).at(0) = STAIRS;

                someDoors = {{"North", -1}, {"East", -1}, {"South", 3}, {"West", 4}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                aCinematique->addReplica("Te voilà enfin, je vais te casser la goule");
                    aCinematique->addReplica("BATS TOI!");
                itsSalles->at(room)->setItsCinematique(aCinematique);
                break;

            default:
                break;
            }
        }
    }
}


std::vector<Salle *> *etage::getItsSalles()
{
    return itsSalles;
}

QColor etage::getItsWallColor()
{
    return itsWallColor;
}

QColor etage::getItsGroundColor()
{
    return itsGroundColor;
}


