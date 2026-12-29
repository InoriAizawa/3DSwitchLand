#include "Library/Collision/CollisionPartsFilterOr.hpp"

#include "Enemy/BombHei.hpp"
#include "Library/Collision/CollisionPartsFilterBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::CollisionPartsFilterOr::isInvalidParts(al::CollisionParts* parts)
{
    s32 v2;
    al::CollisionPartsFilterBase* filterA = mFilterA;
    if (vcall<s32>(filterA, 0x0, (s32)parts) == 0) {
        al::CollisionPartsFilterBase* filterB = mFilterB;
        v2 = vcall<s32>(filterB, 0x0, (s32)parts);
        if (v2 == 0) return v2;
    }
    v2 = 1;
    return v2;
}
