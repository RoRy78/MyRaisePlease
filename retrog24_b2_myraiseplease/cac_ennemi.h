#ifndef CAC_ENNEMI_H
#define CAC_ENNEMI_H

#include "ennemi.h"
class CaC_Ennemi : public Ennemi
{
private:
    int direction;
public:
    CaC_Ennemi(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth)  ;
    void attack();
    void updatePosition();
    bool heroDetection();
    void dropItems();


};
#endif // CAC_ENNEMI_H
