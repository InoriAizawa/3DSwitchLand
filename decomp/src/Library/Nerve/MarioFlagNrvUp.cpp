#include "Library/Nerve/MarioFlagNrvUp.hpp"

#include "Enemy/GororiParts.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/MarioFlag.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void MarioFlagNrvUp::execute(al::NerveKeeper* a1)
{
    sead::Vector3f topTrans;
    MarioFlag* host = (MarioFlag*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Wait");
        al::setVelocityY(host, host->mVelocityY);
    }
    sead::Vector3f* vector3f = &al::getTrans(host);
    if (vector3f->y > host->mPoleTrans.y + host->mMaxHeight) {
        al::setVelocityZero(host);
        f32 baseY = host->mPoleTrans.y;
        f32 baseZ = host->mPoleTrans.z;
        topTrans.x = host->mPoleTrans.x;
        topTrans.y = baseY;
        topTrans.z = baseZ;
        topTrans.y = baseY + host->mMaxHeight;
        al::setTrans(host, topTrans);
    }
}
