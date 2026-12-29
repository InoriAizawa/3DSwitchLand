#include "Boss/KoopaKillFires.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFire.hpp"
#include "Boss/KoopaParts2.hpp"
#include "MapObj/EntranceCameraObj.hpp"
#include "Types.hpp"

void Koopa::killFires()
{
    KoopaFire** firePtr;
    KoopaFire** firePtr2;
    KoopaFires* fires = mParts->mFires;
    for (s32 i = 0; fires->mFireNum > i; i++) {
        if ((u32)fires->mFireNum <= (u32)i) {
            firePtr = fires->mFires;
        } else {
            s32 maxFireNum = fires->mMaxFireNum;
            s32 v = fires->mFirstFireIndex + i;
            if (maxFireNum <= v) v -= maxFireNum;
            firePtr = &fires->mFires[v];
        }
        if (al::isAlive(*firePtr) != 0) {
            if ((u32)fires->mFireNum <= (u32)i) {
                firePtr2 = fires->mFires;
            } else {
                s32 maxFireNum2 = fires->mMaxFireNum;
                s32 v2 = fires->mFirstFireIndex + i;
                if (maxFireNum2 <= v2) v2 -= maxFireNum2;
                firePtr2 = &fires->mFires[v2];
            }
            KoopaFire* fire = *firePtr2;
            fire->kill();
        }
    }
}
