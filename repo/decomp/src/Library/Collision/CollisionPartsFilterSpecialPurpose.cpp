#include "Library/Collision/CollisionPartsFilterSpecialPurpose.hpp"

#include "Enemy/BombHei.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

bool al::CollisionPartsFilterSpecialPurpose::isInvalidParts(al::CollisionParts* parts)
{
    s32 v;
    const char* specialPurpose = parts->mSpecialPurpose;
    if (!specialPurpose) {
        v = 0;
    } else {
        v = al::isEqualString(mSpecialPurpose, specialPurpose) ^ 1;
    }
    return v;
}
