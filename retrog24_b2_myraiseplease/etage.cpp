#include "etage.h"
#include "salle.h"


etage::etage(std::string name, int number)
{
    itsName = name;
    itsNumber = number;
    itsSalles = new std::vector<Salle*>;

    std::vector<vector<CellType>> someCells;

    for(int i=0; i<7; ++i)
    {
        someCells.push_back(vector<CellType>());
        for(int j=0; j<12; ++j)
        {
            //CellType aCell = NONE;
            someCells.at(i).push_back(NONE);
        }
    }
    someCells.at(0).at(0)=BOOKSHELF;
    someCells.at(1).at(0)=BOOKSHELF;
    std::map<std::string, int> aDoors{{"North", 4}, {"East", 0}, {"South", 0}, {"West", 2}};

    itsSalles->push_back(new Salle(1, false,someCells,aDoors));
}

std::vector<Salle *> *etage::getItsSalles()
{
    return itsSalles;
}
