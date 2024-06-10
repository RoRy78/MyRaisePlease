#ifndef CINEMATIQUE_H
#define CINEMATIQUE_H
#include <string>
#include <QFontDatabase>

class cinematique
{
private:
    bool itsBool;
    std::vector<std::string> itsReplicas;
    std::string itsCharacter;

    int itsCurrentReplica;
public:
    cinematique();
    void setCharacter(std::string character);
    void addReplica(std::string replica);
    bool getItsBool();
    std::string getItsReplica();
    std::string getItsCharacter();

    void nextReplica();
};

#endif // CINEMATIQUE_H
