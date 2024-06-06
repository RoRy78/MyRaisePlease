#include "etage.h"
#include "salle.h"

etage::etage(std::string name, int number)
{
    itsName = name;
    itsNumber = number;
    itsSalles = new std::vector<Salle*>;

    for (int room = 0; room < 7; ++room)
    {
        std::vector<std::vector<CellType>>* someCells = new std::vector<std::vector<CellType>>;
        for (int i = 0; i < 7; ++i)
        {
            someCells->push_back(std::vector<CellType>());
            for (int j = 0; j < 12; ++j)
                someCells->at(i).push_back(NONE);
        }

        std::map<std::string, int> someDoors;
        switch (room)
        {
        case 0:
            someCells->at(0).at(0) = BOOKSHELF;
            someCells->at(1).at(0) = BOOKSHELF;
            someDoors = { {"North", 3}, {"East", -1}, {"South", -1}, {"West", 1} };
            itsSalles->push_back(new Salle(0, false, *someCells, someDoors));
            break;

        case 1:
            someCells->at(5).at(5) = BOOKSHELF;
            someCells->at(1).at(0) = BOOKSHELF;
            someDoors = { {"North", 2}, {"East", 0}, {"South", -1}, {"West", -1} };
            itsSalles->push_back(new Salle(1, false, *someCells, someDoors));
            break;

            // Ajoutez d'autres cas pour les salles 3 à 6 ici si nécessaire

        default:
            break;
        }
    }
}


std::vector<Salle *> *etage::getItsSalles()
{
    return itsSalles;
}


