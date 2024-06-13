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
            std::list<Ennemi*>* someEnnemis = new std::list<Ennemi*>;

            // Déclaration de variables pour les ennemis
            QRect rect;
            CaC_Ennemi* anEnnemiCaC;
            Boss* aBoss;
            Items anItem("cafe", QRect(1000, 600, 10*6, 10*6), "Consommable", 2, 1, true);
            switch (room)
            {
            case 0:
                someCells->at(9).at(1) = PLANT;
                someCells->at(5).at(0) = SOFA;
                someCells->at(8).at(3) = TABLE;
                someDoors = {{"North", -1}, {"East", -1}, {"South", -1}, {"West", 1}};

                // Initialiser les ennemis
                rect = QRect(1445,480,90,90);
                anEnnemiCaC = new CaC_Ennemi(0,0,rect,1.5,10000, 0);
                someEnnemis->push_back(anEnnemiCaC);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);

                aCinematique->addReplica("HAHA ! Tu penses vraiment que tu mérites une augmentation ?");
                aCinematique->addReplica("Je vais t'empêcher d'atteindre le patron...");
                aCinematique->addReplica("Rejoins-moi dans mon bureau, on verra qui est le plus fort !");
                aCinematique->setCharacter("patrick");
                itsSalles->at(room)->setItsCinematique(aCinematique);
                break;

            case 1:
                someCells->at(6).at(3) = PLANT;
                someCells->at(5).at(3) = TABLE;

                someDoors = {{"North", 2}, {"East", 0}, {"South", -1}, {"West", -1}};

                // Initialiser les ennemis
                rect = QRect(960,200,90,90);
                anEnnemiCaC = new CaC_Ennemi(1,1,rect,1.5,3,1);
                someEnnemis->clear();  // Nettoyer les anciens ennemis
                someEnnemis->push_back(anEnnemiCaC);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
                break;

            case 2:
                someCells->at(2).at(3) = PLANT;
                someCells->at(3).at(3) = TABLE;
                someCells->at(7).at(3) = TABLE;
                someCells->at(8).at(3) = PLANT;
                someDoors = {{"North", 4}, {"East", 3}, {"South", 1}, {"West", -1}};

                // Initialiser les ennemis
                rect = QRect(770,200,90,90);
                anEnnemiCaC = new CaC_Ennemi(1,1,rect,1.5,3,1);
                someEnnemis->clear();  // Nettoyer les anciens ennemis
                someEnnemis->push_back(anEnnemiCaC);

                rect = QRect(1250,200,90,90);
                anEnnemiCaC = new CaC_Ennemi(1,1,rect,1.5,3,1);
                someEnnemis->push_back(anEnnemiCaC);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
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

                // Initialiser les ennemis
                rect = QRect(770,295,90,90);
                anEnnemiCaC = new CaC_Ennemi(1,1,rect,1.5,3,1);
                someEnnemis->clear();  // Nettoyer les anciens ennemis
                someEnnemis->push_back(anEnnemiCaC);

                rect = QRect(1150,295,90,90);
                anEnnemiCaC = new CaC_Ennemi(2,1,rect,2,4,2);
                someEnnemis->push_back(anEnnemiCaC);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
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

                // Initialiser les ennemis
                rect = QRect(650,395,90,90);
                anEnnemiCaC = new CaC_Ennemi(2,1,rect,2,4,2);
                someEnnemis->clear();  // Nettoyer les anciens ennemis
                someEnnemis->push_back(anEnnemiCaC);

                rect = QRect(960,395,90,90);
                anEnnemiCaC = new CaC_Ennemi(1,1,rect,1.5,3,1);
                someEnnemis->push_back(anEnnemiCaC);

                rect = QRect(1250,395,90,90);
                anEnnemiCaC = new CaC_Ennemi(2,1,rect,2,4,2);
                someEnnemis->push_back(anEnnemiCaC);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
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

                // Initialiser les ennemis (boss)
                rect = QRect(800,295,180,180);
                aBoss = new Boss(100,2,rect,1,25,0);
                someEnnemis->clear();  // Nettoyer les anciens ennemis
                someEnnemis->push_back(aBoss);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
                break;
            }
        }
    }


    else if(itsNumber==1)
    {
        itsGroundColor.setRgb(250,250,250);
        itsWallColor.setRgb(120,120,120);
        for (int room = 0; room < 7; ++room)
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
            std::list<Ennemi*>* someEnnemis = new std::list<Ennemi*>;

            // Déclaration de variables pour les ennemis
            QRect rect;
            CaC_Ennemi* anEnnemiCaC;
            Dist_Ennemi* anEnnemiDist;
            Boss* aBoss;
            Marchand * aMarchand;

            switch (room)
            {
            case 0:
                someCells->at(3).at(1) = SOFA;
                someCells->at(5).at(1) = SOFA;
                someCells->at(7).at(1) = SOFA;
                someCells->at(2).at(3) = SOFA;
                someCells->at(8).at(3) = SOFA;

                someCells->at(3).at(2) = TABLE;
                someCells->at(4).at(2) = TABLE;
                someCells->at(5).at(2) = TABLE;
                someCells->at(6).at(2) = TABLE;
                someCells->at(7).at(2) = TABLE;
                someCells->at(3).at(3) = TABLE;
                someCells->at(4).at(3) = TABLE;
                someCells->at(5).at(3) = TABLE;
                someCells->at(6).at(3) = TABLE;
                someCells->at(7).at(3) = TABLE;

                someCells->at(0).at(0) = FOUNTAIN;

                someDoors = {{"North", 1}, {"East", -1}, {"South", -1}, {"West", -1}};

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
                break;

            case 1:
                someCells->at(0).at(0) = PLANT;
                someCells->at(11).at(0) = PLANT;
                someCells->at(0).at(6) = PLANT;
                someCells->at(11).at(6) = PLANT;

                someCells->at(2).at(2) = TABLE;
                someCells->at(2).at(3) = TABLE;
                someCells->at(2).at(4) = TABLE;
                someCells->at(3).at(4) = TABLE;
                someCells->at(4).at(4) = TABLE;
                someCells->at(5).at(4) = TABLE;
                someCells->at(6).at(4) = TABLE;
                someCells->at(7).at(4) = TABLE;
                someCells->at(8).at(4) = TABLE;
                someCells->at(9).at(4) = TABLE;
                someCells->at(9).at(3) = TABLE;
                someCells->at(9).at(2) = TABLE;

                someDoors = {{"North", 2}, {"East", -1}, {"South", 0}, {"West", 3}};


                // Placer les ennemis
                rect = QRect(9*96, 4*96, 90, 90);
                anEnnemiDist = new Dist_Ennemi(3,1,rect,2.5,6,3);
                someEnnemis->push_back(anEnnemiDist);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
                break;

            case 2:
                someDoors = {{"North", -1}, {"East", -1}, {"South", 1}, {"West", -1}};
                // Placer les ennemis
                rect = QRect(9*96, 3*96, 90, 90);  // Empilé au centre droit
                anEnnemiDist = new Dist_Ennemi(3,1,rect,2.5,6,3);
                someEnnemis->push_back(anEnnemiDist);

                rect = QRect(7*96, 5*96, 90, 90);
                anEnnemiCaC = new CaC_Ennemi(2,1,rect,2,4,2);
                someEnnemis->push_back(anEnnemiCaC);

                rect = QRect(14*96, 5*96, 90, 90);
                anEnnemiCaC = new CaC_Ennemi(2,1,rect,2,4,2);
                someEnnemis->push_back(anEnnemiCaC);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
                break;

            case 3:
                someCells->at(1).at(0) = CHAIR;
                someCells->at(2).at(0) = CHAIR;
                someCells->at(3).at(0) = CHAIR;

                someCells->at(8).at(0) = CHAIR;
                someCells->at(9).at(0) = CHAIR;
                someCells->at(10).at(0) = CHAIR;

                someCells->at(0).at(5) = FOUNTAIN;
                someCells->at(11).at(5) = FOUNTAIN;

                someDoors = {{"North", 5}, {"East", 1}, {"South", 4}, {"West", -1}};

                // Placer les ennemis
                rect = QRect(6*96, 3*96, 90, 90);
                anEnnemiDist = new Dist_Ennemi(3,1,rect,2.5,6,3);
                someEnnemis->push_back(anEnnemiDist);

                rect = QRect(12*96, 3*96, 90, 90);
                anEnnemiDist = new Dist_Ennemi(3,1,rect,2.5,6,3);
                someEnnemis->push_back(anEnnemiDist);

                rect = QRect(10.5*96, 5*96, 90, 90);
                anEnnemiCaC = new CaC_Ennemi(2,1,rect,2,4,2);
                someEnnemis->push_back(anEnnemiCaC);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
                break;

            case 4:
                someCells->at(2).at(0) = TABLE;
                someCells->at(4).at(0) = PLANT;
                someCells->at(7).at(0) = FURNITURE;
                someCells->at(9).at(0) = TABLE;

                someCells->at(2).at(1) = PLANT;
                someCells->at(10).at(1) = FURNITURE;

                someCells->at(1).at(2) = TABLE;
                someCells->at(4).at(2) = PLANT;
                someCells->at(5).at(2) = FURNITURE;
                someCells->at(7).at(2) = TABLE;
                someCells->at(9).at(2) = PLANT;

                someCells->at(2).at(3) = FURNITURE;
                someCells->at(5).at(3) = TABLE;
                someCells->at(10).at(3) = PLANT;

                someCells->at(5).at(4) = FURNITURE;
                someCells->at(7).at(4) = TABLE;
                someCells->at(9).at(4) = PLANT;

                someCells->at(2).at(5) = TABLE;
                someCells->at(3).at(5) = PLANT;
                someCells->at(5).at(5) = FURNITURE;
                someCells->at(6).at(5) = TABLE;
                someCells->at(7).at(5) = PLANT;
                someCells->at(9).at(5) = FURNITURE;
                someCells->at(10).at(5) = TABLE;

                someCells->at(2).at(6) = PLANT;




                someCells->at(3).at(1) = BOOKSHELF;
                someCells->at(7).at(1) = BOOKSHELF;

                someCells->at(6).at(2) = BOOKSHELF;

                someCells->at(8).at(3) = BOOKSHELF;

                someCells->at(1).at(4) = BOOKSHELF;
                someCells->at(4).at(4) = BOOKSHELF;


                someDoors = {{"North", 3}, {"East", -1}, {"South", -1}, {"West", 6}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));

                //Placer le marchand
                rect = QRect(12*96,8*96,90,90);
                aMarchand = new Marchand(rect, 0, 99999);
                itsSalles->back()->setItsMarchand(aMarchand);
                break;

            case 5:
                someCells->at(7).at(0) = SOFA;
                someCells->at(6).at(1) = TABLE;
                someCells->at(7).at(1) = TABLE;

                someCells->at(0).at(6) = PLANT;
                someCells->at(11).at(6) = PLANT;

                someCells->at(0).at(0) = STAIRS;

                someDoors = {{"North", -1}, {"East", -1}, {"South", 3}, {"West", -1}};

                // Initialiser les ennemis (boss)
                rect = QRect(800,295,180,180);
                aBoss = new Boss(101,2,rect,2.5,40,0);
                someEnnemis->clear();  // Nettoyer les anciens ennemis
                someEnnemis->push_back(aBoss);

                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
                aCinematique->addReplica("Yop tout le monde c'est cyprien !");
                aCinematique->addReplica("Aujourd'hui on se retrouve pour une nouvelle vidéo...");
                aCinematique->addReplica("Mais... T'es qui toi?");
                aCinematique->addReplica("Pourquoi tu me déranges en pleine création de vidéo ?");
                aCinematique->addReplica("Tailles-toi de là, morveux !");
                aCinematique->setCharacter("cyprien");
                itsSalles->at(room)->setItsCinematique(aCinematique);
                break;
            case 6:
                someDoors = {{"North", -1}, {"East", 4}, {"South", -1}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
            }
        }
    }

    else if(itsNumber==2)
    {
        itsGroundColor.setRgb(200,100,100);
        itsWallColor.setRgb(200,50,50);
        for (int room = 0; room < 2; ++room)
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
            std::list<Ennemi*>* someEnnemis = new std::list<Ennemi*>;

            // Déclaration de variables pour les ennemis
            QRect rect;
            CaC_Ennemi* anEnnemiCaC;
            Dist_Ennemi* anEnnemiDist;
            Boss* aBoss;
            Marchand * aMarchand;

            switch (room)
            {
            case 0:
                someCells->at(8).at(0) = SOFA;

                someCells->at(8).at(2) = TABLE;
                someCells->at(9).at(2) = TABLE;

                someCells->at(11).at(0) = PLANT;

                rect = QRect(14.5*96,3*96,90,90);
                aMarchand = new Marchand(rect, 0, 99999);

                someDoors = {{"North", 1}, {"East", -1}, {"South", -1}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));

                itsSalles->back()->setItsMarchand(aMarchand);
                break;
            case 1:

                // Initialiser les ennemis (boss)
                rect = QRect(800,295,180,180);
                aBoss = new Boss(102,2,rect,2.5,40,0);
                someEnnemis->clear();  // Nettoyer les anciens ennemis
                someEnnemis->push_back(aBoss);
                someDoors = {{"North", -1}, {"East", -1}, {"South", 0}, {"West", -1}};
                itsSalles->push_back(new Salle(room, false, *someCells, someDoors));
                itsSalles->back()->setItsEnnemis(someEnnemis);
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


