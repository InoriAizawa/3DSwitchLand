#include "Sequence/CourseSelectStateStartFunction.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

BrosWeaponHolder::BrosWeaponHolder()
{
    mWeaponNum = 0;
    mMaxWeaponNum = 0;
    mWeapons = NULL;
    ((sead::PtrArrayImpl*)this)->setBuffer(2, (void*)mWeaponBuffer);
}
