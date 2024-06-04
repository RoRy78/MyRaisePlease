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
    case 0 ... 19 : itsAvatar.translate(0,11); direction++ ; break;
    case 20 ... 39 : itsAvatar.translate(-11,0); direction++ ;break;
    case 40 ... 59 : itsAvatar.translate(0,-11); direction++ ;break;
    case 60 ... 79 : itsAvatar.translate(11,0); direction++; if (direction > 79) direction = 0 ;break;
        }


}

bool CaC_Ennemi::heroDetection()
{
    return true;
}

void CaC_Ennemi::dropItems()
{

}


