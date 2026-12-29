#include "Library/Sound/SeEmitterFind.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeEmitterName.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool al::SeEmitterInfo::isExistOffset()
{
    return al::isNearZero(mOffset, 0.001f) ^ 1;
}

al::SeEmitter* al::tryFindSeEmitter(sead::PtrArrayImpl* emitters, const char* emitterName)
{
    void* ptrs2;
    void* ptrs;
    if (emitterName) {
        s32 i = 0;
        if (emitters->mPtrNum > 0) {
            for (;;) {
                ptrs2 = emitters->mPtrs[i];
                if (al::isEqualString(((al::SeEmitter*)ptrs2)->getName(), emitterName)) break;
                i++;
                if (emitters->mPtrNum <= i) return NULL;
            }
            ptrs = ptrs2;
            return (al::SeEmitter*)ptrs;
        }
        return NULL;
    }
    ptrs = *emitters->mPtrs;
    return (al::SeEmitter*)ptrs;
}
