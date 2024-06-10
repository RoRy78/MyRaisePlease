#include "cinematique.h"

cinematique::cinematique()
{
    itsBool=true;
}

void cinematique::setCharacter(std::string character)
{
    itsCharacter = character;
}

void cinematique::addReplica(std::string replica)
{
    itsReplica.push_back(replica);
}

bool cinematique::getItsBool()
{
    return itsBool;
}

std::string cinematique::getItsReplica()
{
    return itsReplica.at(itsCurrentReplica);
}

std::string cinematique::getItsCharacter()
{
    return itsCharacter;
}
