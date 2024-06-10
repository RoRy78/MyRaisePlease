#ifndef CINEMATIQUE_H
#define CINEMATIQUE_H
#include <string>
#include <QFontDatabase>

class cinematique
{
private:
    bool itsBool;
    std::vector<std::string> itsReplica;
    std::string itsCharacter;
public:
    cinematique();
    void setCharacter(std::string character);
    void addReplica(std::string replica);
};

#endif // CINEMATIQUE_H
