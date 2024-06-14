#include <QtTest>
#include "../game_my_raise_please/avatar.h"
#include "../game_my_raise_please/boss.h"
#include "../game_my_raise_please/cac.h"
#include "../game_my_raise_please/cac_ennemi.h"
#include "../game_my_raise_please/cinematique.h"
#include "../game_my_raise_please/consommable.h"
#include "../game_my_raise_please/dist.h"
#include "../game_my_raise_please/dist_ennemi.h"
#include "../game_my_raise_please/ennemi.h"
#include "../game_my_raise_please/musicmanager.h"
#include "../game_my_raise_please/obstacle.h"
#include "../game_my_raise_please/salle.h"

class test_my_raise_please : public QObject
{
    Q_OBJECT

public:
    test_my_raise_please();
    ~test_my_raise_please();

private slots:


};

test_my_raise_please::test_my_raise_please()
{
    // Initialisation des données pour la salle
    std::vector<std::vector<CellType>> cells(12, std::vector<CellType>(7, EMPTY));
    std::map<std::string, int> doors;

    Salle salle(1, false, cells, doors);

    // Vérifiez les valeurs initiales
    QCOMPARE(salle.getItsNumber(), 1);
    QCOMPARE(salle.getItsState(), false);
    QCOMPARE(salle.getItsObstacles()->size(), 0);
    QCOMPARE(salle.getItsItems()->size(), 0);
    QCOMPARE(salle.getItsDoors().size(), 0);
    QCOMPARE(salle.getItsEnnemis()->size(), 0);
    QCOMPARE(salle.getItsCinematique(), nullptr);
    QCOMPARE(salle.getItsMarchand(), nullptr);



    // Initialisation des données pour la salle
    std::vector<std::vector<CellType>> cells(12, std::vector<CellType>(7, EMPTY));
    std::map<std::string, int> doors;
    Salle salle(2, false, cells, doors);

    // Test du setter pour itsCinematique
    cinematique* cinem = new cinematique();
    salle.setItsCinematique(cinem);
    QCOMPARE(salle.getItsCinematique(), cinem);

    // Test du setter pour itsEnnemis
    std::list<Ennemi*> ennemis;
    Ennemi* ennemi = new Ennemi();
    ennemis.push_back(ennemi);
    salle.setItsEnnemis(&ennemis);
    QCOMPARE(salle.getItsEnnemis()->size(), 1);
    QCOMPARE(salle.getItsEnnemis()->front(), ennemi);

    // Test du setter pour itsMarchand
    Marchand* marchand = new Marchand();
    salle.setItsMarchand(marchand);
    QCOMPARE(salle.getItsMarchand(), marchand);

    // Test du setter pour les items
    Items* item = new Items("Consommable", "HealthPotion", QRect(0, 0, 0, 0), 1, 1);
    salle.setAnItem(item);
    QCOMPARE(salle.getItsItems()->size(), 1);
    QCOMPARE(salle.getItsItems()->at(0), item);

    // Initialisation des données pour la salle
    std::vector<std::vector<CellType>> cells(12, std::vector<CellType>(7, EMPTY));
    std::map<std::string, int> doors;
    Salle salle(3, false, cells, doors);

    // Ajout d'ennemis à la salle
    std::list<Ennemi*> ennemis;
    Ennemi* ennemi1 = new Ennemi();
    Ennemi* ennemi2 = new Ennemi();
    ennemi1->setItsHealth(0);  // Ennemi mort
    ennemi2->setItsHealth(10); // Ennemi vivant
    ennemis.push_back(ennemi1);
    ennemis.push_back(ennemi2);
    salle.setItsEnnemis(&ennemis);

    // Mise à jour des ennemis
    salle.updateEnnemies();

    // Vérifiez l'état de la salle après la mise à jour
    QCOMPARE(salle.getItsState(), false);

    // Faire mourir le deuxième ennemi
    ennemi2->setItsHealth(0);
    salle.updateEnnemies();

    // Vérifiez l'état de la salle après la mise à jour
    QCOMPARE(salle.getItsState(), true);
}

test_my_raise_please::~test_my_raise_please()
{
}



QTEST_APPLESS_MAIN(test_my_raise_please)

#include "tst_test_my_raise_please.moc"
