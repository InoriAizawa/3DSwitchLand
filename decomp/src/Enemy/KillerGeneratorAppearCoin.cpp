#include "Enemy/KillerGeneratorAppearCoin.hpp"

#include "Enemy/EnemyStateBlowDown.hpp"
#include "Enemy/KillerGenerator.hpp"
#include "Enemy/TeresaParts.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

bool KillerGenerator::tryAppearCoin(al::LiveActor* killer, EnemyStateBlowDown* blowDownState)
{
    s32 v;
    if (mAppearedCoinNum >= mMaxCoinNum) {
        v = 0;
    } else {
        rp::appearCoinByBlowDown(this, al::getTrans(killer), blowDownState);
        mAppearedCoinNum++;
        v = 1;
    }
    return v;
}

bool KillerGenerator::tryAppearCountUpCoinThree(al::LiveActor* killer)
{
    s32 v;
    if (mAppearedCoinNum >= mMaxCoinNum) {
        v = 0;
    } else {
        rp::appearCountUpCoinThreeAbove(this, al::getTrans(killer));
        mAppearedCoinNum += 3;
        v = 1;
    }
    return v;
}
