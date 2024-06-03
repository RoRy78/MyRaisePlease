#include "cac_ennemi.h"



CaC_Ennemi::CaC_Ennemi(int ID,int damage, QRect aAvatar, float aSpeed, int aHealth) : Ennemi(ID,damage, aAvatar, aSpeed, aHealth), direction(0)
{

}

void CaC_Ennemi::attack()
{

}

void CaC_Ennemi::updatePosition()
{

        switch(direction)
        {
    case 0 : itsAvatar.translate(0,1); direction = 1 ; break;
    case 1 : itsAvatar.translate(-1,0); direction = 2 ;break;
    case 2 : itsAvatar.translate(0,-1); direction = 3 ;break;
    case 3 : itsAvatar.translate(1,0); direction = 0 ;break;
        }


}

bool CaC_Ennemi::heroDetection()
{
    return true;
}

void CaC_Ennemi::dropItems()
{

}


