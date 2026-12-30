#include "Enemy/EnemyCounter.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/PackunFire.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Item/ItemAppearCoinByBlowDown.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

extern f32 sPackunFireBlowDownOffsetY;

void PackunFire::exeBlowDown()
{
    if (al::isFirstStep(this)) {
        sead::Vector3f* trans = &al::getTrans(this);
        f32 x5 = trans->x;
        f32 z = trans->z;
        f32 newY = trans->y + sPackunFireBlowDownOffsetY;
        al::setTrans(this, x5, newY, z);
        if (mIsUseTrace) {
            PackunTrace* traceModel = mTraceModel;
            traceModel->appear();
        }
    }
    if (!al::updateNerveState(this)) return;
    EnemyCounter* enemyCounter = mEnemyCounter;
    if (!enemyCounter || !enemyCounter->mIsItemMemberNext) {
        rp::appearCoinByBlowDown(this, mBlowDownState);
    } else {
        sead::Quatf* quat = &al::getQuat(this);
        rp::appearItemFireFlower(this, al::getTrans(this), *quat);
        al::startHitReaction(this, "\203\101\203\103\203\145\203\200\217\157\214\273" /* アイテム出現 */);
    }
    kill();
}
