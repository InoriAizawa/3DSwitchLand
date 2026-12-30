#include "Library/Nerve/al__ActorStateParabolicMoveNrvMove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/ActorStateParabolicMove.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::ActorStateParabolicMoveNrvMove::execute(al::NerveKeeper* a1)
{
    sead::Vector3f diff;
    sead::Vector3f velocity;
    sead::Vector3f nextTrans;
    al::ActorStateParabolicMove* host = (al::ActorStateParabolicMove*)a1->mHost;
    s32 step = al::getNerveStep((al::IUseNerve*)host);
    f32 rate = (f32)step / (f32)host->mMoveTime;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    host->mPath->calcPosition(&nextTrans, rate);
    if (!host->mIsUseVelocity) {
        al::setTrans(host->mActor, nextTrans);
        return;
    }
    diff.setSub(nextTrans, al::getTrans(host->mActor));
    velocity = diff;
    al::setVelocity(host->mActor, velocity);
}
