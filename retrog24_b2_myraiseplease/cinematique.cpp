#include "cinematique.h"
#include <QDebug>

cinematique::cinematique()
{
    itsBool=true;
    itsCurrentReplica=0;
}

void cinematique::setCharacter(std::string character)
{
    itsCharacter = character;
}

void cinematique::addReplica(std::string replica)
{
    itsReplicas.push_back(replica);
}

bool cinematique::getItsBool()
{
    return itsBool;
}

std::string cinematique::getItsReplica()
{
    return itsReplicas.at(itsCurrentReplica);
}

std::string cinematique::getItsCharacter()
{
    return itsCharacter;
}

void cinematique::nextReplica()
{
    if (itsReplicas.size()-1 !=  itsCurrentReplica)
    {
        itsCurrentReplica++;
    }
    else
    {
        itsBool = false;
    }
}
