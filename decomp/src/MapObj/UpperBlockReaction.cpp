#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveJumpRate.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/UpperBlockNrvWait.hpp"
#include "MapObj/UpperBlock.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void UpperBlock::exeReaction()
{
    sead::Vector3f vector2;
    sead::Vector3f worldUp;
    sead::Vector3f vector;
    sead::Vector3f upDir;
    f32 height;
    f32 y;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "Reaction");
        sead::Vector3f* vector3f = &al::getTrans(this);
        f32 x9 = vector3f->x;
        y = vector3f->y;
        mStartTrans.z = vector3f->z;
        mStartTrans.x = x9;
        mStartTrans.y = y;
    }
    s32 tailAttackTimer = mTailAttackTimer;
    if (tailAttackTimer > 0) mTailAttackTimer = tailAttackTimer - 1;
    al::calcUpDir(&upDir, this);
    worldUp.x = 0.0f;
    worldUp.y = 1.0f;
    worldUp.z = 0.0f;
    if (al::isParallelDirection(upDir, worldUp, 0.01f)) {
        height = 50.0f;
    } else {
        height = 100.0f;
    }
    f32 offset = al::calcNerveJumpRate(this, 5) * height;
    sead::Vector3f* vector3f2 = al::getTransPtr(this);
    vector.setMul(upDir, offset);
    vector2 = vector;
    vector3f2->setAdd(mStartTrans, vector2);
    al::updateShadow(this);
    if (al::isStep(this, 5)) al::setNerve(this, &sUpperBlockNrvWait);
}
